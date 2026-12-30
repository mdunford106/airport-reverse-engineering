# Bank0 boot memory investigation

Static analysis of the existing bank0 kernel; no firmware execution or hardware access.
Evidence: `boot-bank0/` contains 14 decompiled functions, corresponding ARM
instruction listings, and export-completion manifests. Decompiled prototypes
are inferred and can omit arguments; assembly is authoritative.

## Validated behavior

- `initarm` (0x801371c0) prints four saved `uboot_args` words. This naming
  alone does not identify the bootloader or establish its complete contract.
- Instruction 0x80137254 clears the first byte of `bootargs` with `strb`;
  it does not clear a pointer.
- `bcm53xx_memprobe` (0x801313c8) reads controller offsets 0x10004,
  0x10148, 0x10158, and 0x1015c through the bus-space interface.
  It derives capacity from register bit fields. Live values are unavailable.
- `initarm` replaces a probe result with 0x10000000 bytes when
  `(result >> 20) >= 257`. Results below that threshold remain unchanged.
  This is not proof of installed RAM capacity.
- The boot-memory call receives RAM start 0x80000000 and kernel start
  0x80100000, as verified with 32-bit ARM arithmetic.
- `_end` is 0x816b72d8; its page-rounded end is 0x816b8000.
  The initial kernel span is 5560 pages. Before subsequent allocations,
  the below-kernel extent contains 256 pages.
- `initarm_common` passes virtual bounds 0xc0000000 and 0xf3000000
  to `pmap_bootstrap`; these are not physical RAM bounds.

## Allocator and reservations

`valloc_pages` (0x8012b9d0) forwards five arguments to
`valloc_pages_nozero` (0x8012ba0c), then zeros `page_count << 12` bytes
at the returned virtual address. Its three-argument decompiled prototype
is incomplete.

Allocation records use a 20-byte stride, with physical address at +4,
virtual address at +8, byte length at +12, and attribute bytes at +16/+17.
The allocator searches free extents for sufficient contiguous space,
advances their addresses, reduces their lengths, and updates the free-page
count. Exhaustion calls panic.

A one-time allocation reserves four pages for `kernel_l1pt` when the first
free extent is 16 KiB-aligned and its remaining size exceeds 0x3fff.
The `l1pt_found` flag is set before recursively allocating those pages.
This establishes a 16 KiB-aligned, 16 KiB first-level page table.

The VM initializer requests:
- Four exception stacks (abort, FIQ, IRQ, undefined): one 4 KiB page each.
- Idle and kernel stacks: two pages (8 KiB) each.
- Message buffer: four pages (16 KiB), without zeroing.
- System/vector page: one page (4 KiB), mapped at 0xffff0000.
- Additional translation tables, detailed in the early allocation sequence below.

The allocator can change attribute value 2 to 1 when the ordinary and
page-table cache-mode globals match for all three tested descriptor classes.
Numeric attribute meanings require further verification.

## Remaining work

Recover the complete reservation map, early entry/argument capture, and
bootloader handoff contract. Validate inferred helper prototypes and mapping
attributes. Compare this boot path with bank1. Installed RAM and live
controller values cannot be established from these static exports.

No flashable image or device-control code is provided.

## Verified early allocation sequence

The bank0 VM initializer requests 32 pages (128 KiB) in the sequence below.
Addresses assume the first free extent has sufficient space, its initial
address is 0x816b8000, and the one-time L1 allocation flag is initially clear.
They describe this early allocation phase, not all subsequent kernel memory
use or measured installed RAM. End addresses are exclusive.

| Allocation | Start | End | Pages |
| --- | --- | --- | ---: |
| L1 page table | 0x816b8000 | 0x816bc000 | 4 |
| Vector-mapping table | 0x816bc000 | 0x816bd000 | 1 |
| Kernel-mapping tables | 0x816bd000 | 0x816c3000 | 6 |
| Kernel-VM tables | 0x816c3000 | 0x816cb000 | 8 |
| Abort stack | 0x816cb000 | 0x816cc000 | 1 |
| FIQ stack | 0x816cc000 | 0x816cd000 | 1 |
| IRQ stack | 0x816cd000 | 0x816ce000 | 1 |
| Undefined-instruction stack | 0x816ce000 | 0x816cf000 | 1 |
| Idle stack | 0x816cf000 | 0x816d1000 | 2 |
| Kernel stack | 0x816d1000 | 0x816d3000 | 2 |
| Message buffer | 0x816d3000 | 0x816d7000 | 4 |
| Vector page | 0x816d7000 | 0x816d8000 | 1 |

The instruction sequence at 0x8012bc18–0x8012bc50 calculates six
kernel-mapping table pages. The second allocation loop traverses eight
20-byte records. The optional additional mapping-table allocation is skipped
because initarm supplies zero as the third VM-initializer argument.

`add_pages` (0x8012b904) maintains mapping records ordered by virtual address.
It obtains records from the preallocated descriptor pool, merges compatible
neighbors, and returns redundant records to that pool. It does not allocate
additional physical pages.

`concat_pvaddr` (0x8012b8a4) merges two records only when:
- The first physical range ends at the second physical range's start.
- The first virtual range ends at the second virtual range's start.
- Their 16-bit attribute fields at offset +0x10 match.

On success it increases the first record's length and returns 1; otherwise
it returns 0. The decompiler's void return type and UNRECOVERED_JUMPTABLE
warning are artifacts: the assembly saves LR on entry and returns through
`ldr pc,[sp],#4` at 0x8012b8c8, with the result in r0.

The two additional exports bring the preserved boot-function count to 14.
The full startup reservation map, initial flag state, and early bootloader
handoff still require investigation.


## Startup follow-up

The BSS clearing loop now confirms that `l1pt_found` starts at zero. See [STARTUP.md](STARTUP.md) for evidence, temporary mappings, saved arguments, and the unresolved startup instruction. The early allocation map still assumes sufficient free RAM.

## Physical-memory registration and the temporary table

The reviewed initarm path supplies zero as the optional range count to
initarm_common. Its free-extent array begins at bootmem_info + 0x18,
with 20-byte records and a count at +0x314.

At 0x8012b654–0x8012b660, the caller converts each physical start and
length to 4 KiB page units. At 0x8012b6c8–0x8012b6dc, it passes:
`uvm_page_physload(start, end, start, end, 0)`.
Both physical and available bounds therefore cover the entire supplied extent.

uvm_page_physload (0x8036bc18) inserts a 32-byte record into vm_physmem
(0x816b6564), ordered by physical start. On its successful insertion path,
instructions 0x8036bcf8–0x8036bd2c store:
- +0x00: physical start page.
- +0x04: physical end page, exclusive.
- +0x08: available start page.
- +0x0c: available end page, exclusive.
- +0x10: zero.
- +0x18: list ID.
It then increments vm_nphysseg (0x81662bd0).

The routine does not subtract a reservation for the old table. It requires
page-size initialization, a valid list ID (0 or 1), an increasing range,
and an acceptable initialization state. At 32 existing segments it prints
messages and returns without inserting the new segment.

Under the previously documented allocation assumptions, the high free
extent begins at 0x816d8000. If it ends at or above 0x82000000 and
registration succeeds, it includes the entire temporary table range
[0x81ffc000, 0x82000000), or page numbers [0x81ffc, 0x82000).

This establishes conditional inclusion in an available physical-memory
segment, not measured RAM capacity, an explicit reclamation operation,
or proof that the four pages are subsequently allocated. Intervening
startup helpers and later consumers remain relevant to a complete trace.

## Early page consumption and free-list initialization

Reviewed functions:
- uvm_page_physget: 0x8036b55c.
- uvm_pageboot_alloc: 0x8036be10.
- uvm_page_init: 0x8036ce90.
- uvm_pagefree: 0x8036c9f8.

The physical-page getter updates segment bounds as it consumes pages.
The lower-edge path at 0x8036b74c–0x8036b77c returns the available-start
page's physical address and advances both physical and available starts.
The upper-edge path at 0x8036b64c–0x8036b670 returns the page immediately
below the available end and decreases both end bounds.
The fallback at 0x8036b6cc–0x8036b6e8 advances the available start and
sets the physical start to that new value. Exhausted segments can be
removed; exhausting the last segment reaches a panic path.

The pageboot allocator's decompiled flow rounds requests to page size,
obtains physical pages through uvm_page_physget, maps them into kernel
virtual space, and updates the mappings. Exact total consumption before
page initialization completes has not been reconstructed.

uvm_page_init allocates metadata before traversing the resulting segments.
At 0x8036d0bc–0x8036d0d0, unsigned comparisons require:
`available_start <= page_number < available_end`.
Only qualifying pages reach the uvm_pagefree call at 0x8036d0f0.
The descriptor stride is 0x50 bytes.

In uvm_pagefree, assembly at 0x8036cbc0–0x8036cc18 inserts the descriptor
into the selected global free-list bucket and updates counters.
Instructions 0x8036cc1c–0x8036cc6c link it into the current CPU's bucket
and update its count. The operation uses uvm_fpageqlock.

This establishes the conditional path from registered available ranges
to free lists. It does not prove the temporary table's particular pages
remain available after all early allocations, nor that they are later
allocated or overwritten. Installed RAM, intervening consumers, and total
bootstrap allocation demand remain unresolved.

## Virtual reservations versus physical allocation

uvm_init (0x803619e4) calls uvm_page_init at 0x80361a28 before
uvm_map_init, uao_init, uvm_km_bootstrap, pmap_init, and the later
pager/allocator initialization calls. This establishes ordering within
uvm_init, not the absence of earlier allocations elsewhere in startup.

pmap_bootstrap calls pmap_alloc_specials (0x802b38d8) six times.
The helper's assembly confirms that it:
- Reads the current virtual-address cursor.
- Optionally locates a PTE pointer through existing mapping metadata.
- Stores the reserved virtual start through its third argument.
- Advances the cursor by the requested count times 4096.

It does not obtain physical pages, populate new PTEs, or zero the reserved
memory. Its only explicit call is panic on a failed metadata lookup.

The six reservations correspond to:
- csrcp, with an existing PTE pointer returned through csrc_pte.
- cdstp, with an existing PTE pointer returned through cdst_pte.
- memhook.
- msgbufaddr (four virtual pages).
- pmap_kernel_l2ptp_kva.
- pmap_kernel_l2dtable_kva.

The cursor is virtual_avail; the virtual limit is virtual_end.
Some reservation sizes depend on arm_cache_prefer_mask and the remaining
virtual mapping range. These reservations must not be counted as additional
physical-page allocations merely because the helper is named alloc_specials.

Physical backing may be installed or consumed elsewhere. The remaining
bootstrap helpers and pre-uvm_init call path still need review before
claiming a complete physical-allocation total.

## Early CPU sets and post-UVM migration

The reviewed main prefix calls mi_cpu_init at 0x801fe91c.
It subsequently calls uvm_init at 0x801fe930 and kcpuset_sysinit at
0x801fe934; these last two instructions are adjacent unconditional calls.

The raw initialized values of kc_initialised (0x81661fb0) and
kc_last_idx (0x81661fb4) are zero. The 32-byte kc_bits_early and
kc_noted_early arrays lie within the verified startup BSS-clear range.

When kc_initialised is zero, kcpuset_create (0x802f2f90):
- Selects one of eight four-byte slots in kc_bits_early.
- Zeros that slot and records the caller's output-pointer address in
  kc_noted_early.
- Returns the static slot address instead of calling kcpuset_create_raw.

The screening of mi_cpu_init found two calls to kcpuset_create.
This supports static CPU-set storage on the reviewed initial boot path.
It is not proof that every preceding helper or interrupt path is
allocation-free, nor an exhaustive proof of all writes to kc_initialised.

After uvm_init returns, kcpuset_sysinit (0x802f2de0):
- Sets kc_nfields=1 and kc_bitsize=4.
- Creates kc_cache through pool_cache_init.
- Calls kcpuset_create_raw(1) for each recorded early set.
- Copies each early bit word into its replacement object.
- Updates each saved caller pointer to the replacement.
- Sets kc_initialised=1 at 0x802f2ee8, then resets kc_last_idx to zero.

Migration stores are visible at 0x802f2eb4–0x802f2ecc. The flag update
therefore follows replacement creation and pointer migration.

The early slots themselves do not add physical-page allocations to the
pre-UVM total. Cache creation and replacement-object acquisition belong
to the later phase; their exact physical backing cost is not established.

## Repeated console initialization and static event counters

consinit_called (0x8059464c) has raw initial value zero.
initarm calls consinit at 0x8013720c. consinit sets the guard to one at
0x80137100 before the first console attachment. When the guard is
nonzero, instructions 0x801370dc–0x801370ec return immediately.

Consequently, on the reviewed path after successful initial attachment
and without an intervening guard reset, main's later consinit call does
not repeat the attachment. This does not classify allocations made by
the first attachment or exhaustively rule out guard writes elsewhere.

evcnt_attach_static (0x802f0b60) operates on the caller-supplied object.
It stores two string lengths, enters evcnt_lock, and appends the object
to allevents using link fields at object offsets +8 and +12.
Instructions 0x802f0b94–0x802f0bb8 establish the list insertion.
It then exits the lock.

Its direct calls are strlen and mutex operations; there is no direct
allocation call or replacement-object creation in this routine.
This finding does not establish that every synchronization slow path
or every pre-UVM helper is allocation-free.

## Cross-bank screening of ten memory helpers

All ten reviewed helpers have equal symbol sizes across banks but differing
raw bytes. Word-level screening classifies differences as candidate branches
to matching symbol names, candidate symbol-address relocations, or candidate
string pointers. These classifications are heuristic.

All 17 remaining candidate string-pointer pairs reference identical,
NUL-terminated ASCII strings in their respective dumps. The saved reports
are memory-bank-comparison.txt, memory-word-differences.txt, and
memory-string-differences.txt under boot-bank0/.

This supports similarity across banks. Instruction/data boundaries and
referenced implementations have not been exhaustively compared, so this
is not a claim of whole-function behavioral equivalence.

## Validated cross-bank reference differences

The ten reviewed memory/startup helpers have matching symbol sizes.
Across their symbol-bounded byte ranges, the 70 differing four-byte words
are accounted for as follows:

| Difference category | Count | Verified evidence |
| --- | ---: | --- |
| Direct branches | 50 | Bank0 instruction listings confirm branches; bank1 retains branch type and condition and resolves to matching target symbol names |
| String pointers | 17 | Corresponding PC-relative word loads reference identical bounded, NUL-terminated ASCII strings |
| Other symbol pointers | 3 | Corresponding PC-relative word loads reference matching named symbols |

The three other symbol references are:
- uvm_pageboot_alloc +0x160: kernel_pmap_ptr.
- uvm_pagefree +0x3c8: uvm_vnodeops.
- uvm_pagefree +0x3cc: aobj_pager.

Machine-readable evidence:
- reports/memory-branch-reference-check.json
- reports/memory-string-reference-check.json
- reports/memory-symbol-reference-check.json

These checks explain the observed differing words as corresponding
references. They do not prove whole-function behavioral equivalence:
callee implementations, pointed-to objects, unchanged address words,
runtime state, and reachability may still matter.

This completes the bounded comparison of these ten helpers. The complete
boot-memory lifecycle and actual reuse of temporary-table pages remain open.

## Page-metadata sizing: segment spans and allocation request

For the positive-segment path, `uvm_page_init` sums physical segment
spans: `P = sum(end - start)`. The loop uses the start/end fields of
32-byte `vm_physmem` records, rather than their available-page bounds.

It computes `N` using the multiplier described in
`reports/page-metadata-arithmetic-check.json`. Over the tested domain,
this equals `floor(((P + 1) * 4096) / 4176)`.

The value `C` comes from `uvmexp+0x1c`; zero is replaced with one.
The request to `uvm_pageboot_alloc` is `80*N + 32*C` bytes, subject to
32-bit arithmetic. The subsequent code prepares `allocation_base + 32*C`.

A zero segment count branches to `0x8036d194` before the multiplier.
The subsequent signed-LE bypass applies to a negative count, since zero
has already branched away. This finding does not establish C's runtime value, allocator
rounding, actual physical-page consumption, or temporary-table page reuse.

Evidence and the allocation-helper listing are saved in
`reports/page-metadata-dataflow-review.json`.

## Bootstrap allocation rounding and mapping-page count

`uvm_pageboot_alloc` aligns its initial virtual-space bounds, then rounds
a byte request B upward with `(B + 4095) & ~4095`. These are 32-bit
operations; the mathematical rounding interpretation requires no overflow.

For an aligned cursor and successful execution, its mapping loop obtains
one physical page per 4096 bytes of rounded request. Thus the metadata
request conditionally accounts for `ceil((80*N + 32*C)/4096)` mapping
pages. The helper advances the cursor by the rounded request.

This does not count possible allocations inside `pmap_growkernel`, which
is called when the requested end exceeds `uvm_maxkaddr`. It also does not
establish which physical pages are selected or whether temporary-table
pages are reused.

Evidence: `reports/pageboot-rounding-review.json`.
