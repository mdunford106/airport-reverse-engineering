
void concat_pvaddr(int param_1,int param_2)

{
  int iVar1;
  code *UNRECOVERED_JUMPTABLE;
  undefined4 uVar2;

  iVar1 = *(int *)(param_1 + 0xc);
  if (((iVar1 + *(int *)(param_1 + 4) == *(int *)(param_2 + 4)) &&
      (iVar1 + *(int *)(param_1 + 8) == *(int *)(param_2 + 8))) &&
     (uVar2 = 1, *(short *)(param_1 + 0x10) == *(short *)(param_2 + 0x10))) {
    *(int *)(param_1 + 0xc) = iVar1 + *(int *)(param_2 + 0xc);
  }
  else {
    uVar2 = 0;
  }
                    /* WARNING: Could not recover jumptable at 0x8012b8c8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(uVar2);
  return;
}
