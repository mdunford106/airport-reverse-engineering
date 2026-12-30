
uint armv7_setttb(uint param_1,int param_2)

{
  int iVar1;
  undefined4 in_cr0;

  iVar1 = coproc_movefrom_Identification_registers(5,in_cr0);
  if (iVar1 < 0) {
    param_1 = param_1 | 0x5b;
  }
  else {
    param_1 = param_1 | 0x1b;
  }
  coproc_moveto_Translation_table_base_0(param_1);
  if (param_2 != 0) {
    coproc_moveto_Invalidate_unified_TLB_unlocked(param_1);
  }
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return param_1;
}
