
void kcpuset_create(int *param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  byte in_Q;

  if (*pcRam802f308c != '\0') {
    iVar1 = kcpuset_create_raw(param_2);
    *param_1 = iVar1;
    return;
  }
  iVar1 = coproc_movefrom_Privileged_only_Thread_and_Process_ID();
  uVar5 = *(uint *)(iVar1 + 0x158);
  if ((int)uVar5 < 7) {
    pic_set_priority(iVar1,7);
  }
  iVar1 = iRam802f3094;
  iVar2 = *piRam802f3090;
  if (7 < iVar2) {
                    /* WARNING: Subroutine does not return */
    panic(uRam802f309c);
  }
  *piRam802f3090 = iVar2 + 1;
  iVar4 = iRam802f3098;
  *(undefined4 *)(iVar2 * 4 + iVar1) = 0;
  *(int **)(iVar4 + iVar2 * 4) = param_1;
  iVar4 = coproc_movefrom_Privileged_only_Thread_and_Process_ID();
  uVar3 = *(uint *)(iVar4 + 0x158);
  if (uVar5 != uVar3) {
    disableIRQinterrupts();
    *(int *)(iVar4 + 0x164) = *(int *)(iVar4 + 0x164) + 1;
    pic_do_pending_ints((uint)(byte)(((int)(uVar5 - uVar3) < 0) << 4 | (uVar3 <= uVar5) << 2 |
                                     SBORROW4(uVar5,uVar3) << 1 | in_Q) << 0x1b,uVar5,0);
    *(int *)(iVar4 + 0x164) = *(int *)(iVar4 + 0x164) + -1;
    enableIRQinterrupts();
    iVar4 = coproc_movefrom_Privileged_only_Thread_and_Process_ID();
    if ((*(int *)(iVar4 + 0x164) == 0) &&
       (*(uint *)(iVar4 + 0x17c) >> (*(uint *)(iVar4 + 0x158) & 0xff) != 0)) {
      dosoftints();
    }
  }
  *param_1 = iVar2 * 4 + iVar1;
  return;
}
