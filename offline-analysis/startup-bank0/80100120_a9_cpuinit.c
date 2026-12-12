
void a9_cpuinit(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 extraout_r1;
  uint uVar2;
  code *UNRECOVERED_JUMPTABLE;

  uVar2 = coproc_movefrom_Control();
  coproc_moveto_Control(uVar2 & 0xffffeffb);
  func_0x801001dc(0x46,param_2,uVar2 & 0xffffeffb);
  coproc_moveto_Data_Synchronization(0);
  func_0x801001dc(0x47,0);
  coproc_moveto_Translation_table_base_0(param_1);
  func_0x801001dc(0x48);
  coproc_moveto_Invalidate_unified_TLB_unlocked(0);
  func_0x801001dc(0x49,0);
  coproc_moveto_Domain_Access_Control(1);
  func_0x801001dc(0x4a,1);
  coproc_moveto_Coprocessor_Access_Control(0);
  func_0x801001dc(0x4b);
  uVar2 = coproc_movefrom_Control();
  DataSynchronizationBarrier(0xf);
  coproc_moveto_Control(uVar2 & ~uRam801001d4 | uRam801001d8);
  uVar1 = coproc_movefrom_Main_ID();
                    /* WARNING: Could not recover jumptable at 0x801001d0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar1,extraout_r1,uRam801001d4,uRam801001d8);
  return;
}
