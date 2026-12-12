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
