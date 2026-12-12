# Early startup and bootloader handoff

Static evidence from the extracted kernels. No firmware was executed and no
hardware was accessed. Companion exports are in `startup-bank0/`.

## Entry and saved arguments

At 0x80100000, the entry code loads 0x80594634 and stores incoming r0–r3
there. This is the 16-byte `uboot_args` object. Its name alone does not
identify the bootloader or establish what each argument means.

The entry sequence calls `a9_start`, constructs a temporary translation
table at 0x81ffc000, calls `a9_cpuinit`, and branches to `start` at
0x80100320. The meaning of the undecoded word in a9_start remains open.

## BSS clearing and transition to main

The inline table at 0x80100378 supplies:
- Clear start: 0x8169a740.
- Clear end, exclusive: 0x816b72d8.
- CPU pointer: 0x80593f70 (`cpu_info_store`).
- Initial stack pointer: 0x8169af40, or `svcstk + 0x800`.

The loop clears 117656 bytes before calling initarm. This includes the
one-byte `l1pt_found` at 0x8169aff4, establishing its initial zero state.
Saved `uboot_args` lie outside this range and survive the clearing.

After initarm returns, start loads SP from r0 and calls main at 0x801fe8f0.
If main returns, the code calls panic with the inline text `main() returned`.

The initial stack pointer also equals the address of `a9tmr_sc`; this address
coincidence does not establish that the timer object is used as a stack.

## Temporary translation table

`arm_boot_l1pt_init` clears 16 KiB at the supplied table address. It reads
four-word records: virtual start, physical start, count of 1 MiB sections,
and descriptor flags. A zero count terminates the table.

| Virtual start | Physical start | Size | Raw flags |
| --- | --- | --- | --- |
| 0x80000000 | 0x80000000 | 128 MiB | 0x40e |
| 0x00000000 | 0x00000000 | 16 MiB | 0x40e |
| 0xff000000 | 0x18000000 | 2 MiB | 0x402 |
| 0x18000000 | 0x18000000 | 2 MiB | 0x402 |
| 0xff200000 | 0x19000000 | 1 MiB | 0x402 |

These mappings do not establish installed RAM capacity. Descriptor attributes
still require an architecture-reference check.

`a9_cpuinit` writes the supplied table address through CP15 c2,c0,0 at
0x80100150. Its later control-register update uses a clear mask of zero
and a set mask of 0x1507, preserving other preexisting bits.

## a9_start decoding limitation and bank comparison

Both Ghidra's current ARM configuration and Capstone 5.0.6 stop at
0x80100220, raw word 0xf10c00d3. Ghidra reports decompilation completion
despite exporting only the first instruction. Its saved C and assembly
for this routine are incomplete and must not be treated as full coverage.

Independent word-by-word decoding covers the remaining words, but does not
establish executable control flow through the undecoded instruction.
No patched firmware or guessed replacement instruction was used.

Both banks place a9_start at 0x8010021c with size 152 bytes and contain the
same undecoded word. Only two words differ, both direct calls:

| Call site | Bank0 target | Bank1 target | Symbol |
| --- | --- | --- | --- |
| 0x8010022c | 0x80168ab4 | 0x80168754 | armv7_icache_inv_all |
| 0x80100264 | 0x80168be8 | 0x80168888 | armv7_dcache_wbinv_all |

This establishes matching target names, not equivalent helper implementations.

Kernel SHA-256:
- Bank0: 88204bdeaef30658c7e50d32d9dfc70e88c434940a56afdcdbace8e998f558bd
- Bank1: daf950b241576ae06ce625ba852489b070f40c3ebbf71dc074d767ebd81dd4ba

a9_start SHA-256:
- Bank0: 28bcb4239773b957d8efd1afb7f3360fb8b6a7bc42c54b08161e02f2689131f0
- Bank1: 0ef79b819ad81d7e4cc36805dd6928d94ed74ce4a181b9ad95945df4fa2a4e47

## Remaining questions

Resolve the rejected instruction using authoritative encoding documentation;
verify processor-control and mapping attributes; trace secondary-CPU startup
and the lifetime of the temporary table; determine the boot argument contract.
Several startup inspection boundaries were inferred from neighboring symbols
rather than recorded function sizes.

## Encoding anomaly and secondary-entry loop

Both banks contain raw word 0xf10c00d3 at 0x80100220. Comparing its
fields against the ARMv7 CPS A1 layout gives:
- imod [19:18] = 0b11.
- Mode-change M [17] = 0.
- A/I/F [9:7] = 0/0/1.
- Bit 6 = 1, whereas the CPS A1 layout requires zero.
- Mode [4:0] = 0x13 despite M being zero.

These checks do not establish a valid CPS decode. The nonzero mode with
M=0 also conflicts with the documented CPS constraints. Neither actual
processor behavior nor the reason this encoding appears is established.
Do not substitute a guessed instruction or patch the firmware.

Architecture reference:
https://support.arm.com/documentation/ddi0406/cb/System-Level-Architecture/System-Instructions/Alphabetical-list-of-instructions/CPS--ARM-

Bank0's a9_mpstart inspection range contains:
- 0x801002b4: 0xf10c00d3 — undecoded.
- 0x801002b8: 0xe1500000 — cmp r0, r0.
- 0x801002bc: 0x0afffffe — beq 0x801002bc.

If execution reaches the comparison, it sets equality and reaches a
self-loop that does not change the flags. This supports interpreting
the tail as a secondary-CPU parking loop, not a normal secondary-kernel
startup sequence. Behavior through the preceding word remains unresolved.

Earlier primary-entry code stores the address 0x801002b4 at 0xffff0400
and issues SEV. This connects the published address to the observed
parking stub; it does not prove the complete hardware handoff protocol.

## Verified handoff to the allocated kernel table

The CPU selector checks `(cpu_id & 0xff0ff000) == 0x410fc000`.
On the accepted path, instructions 0x8016837c–0x8016838c copy 0x84
bytes from cortex_cpufuncs (0x80594aec) to cpufuncs (0x816ad4c8).
This establishes the table selection in this firmware, not a measured CPU ID.

The selected entries used at the end of arm32_kernel_vm_init are:
- +0x0c: cpufunc_domains, 0x80168734.
- +0x58: armv7_idcache_wbinv_all, 0x80168aa8.
- +0x10: armv7_setttb, 0x8016892c.
- +0x1c: arm11_tlb_flushID, 0x801687cc.

The VM initializer reads the physical address from kernel_l1pt + 4 and
saves it at stack offset -0x80 (0x8012bf00–0x8012bf10). It reloads that
address into r0 at 0x8012c210, supplies r1=1, and calls cpufuncs + 0x10
at 0x8012c21c.

armv7_setttb performs a signed comparison of its CP15 c0,c0,5 read:
it ORs r0 with 0x5b for a negative value, otherwise 0x1b. It writes the
result to CP15 c2,c0,0 at 0x8016893c. With r1 nonzero it also performs
the CP15 c8,c7,0 invalidation operation, followed by DSB and ISB.
The attribute masks are preserved here as raw values.

Under the documented sufficient-memory allocation assumptions, the new
table base is 0x816b8000, replacing the initial table base 0x81ffc000.
This establishes the primary startup table handoff. It does not establish
reservation, reclamation, or later reuse of the temporary table's memory,
nor the state of other CPUs.
