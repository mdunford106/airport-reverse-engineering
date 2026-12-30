
void kcpuset_sysinit(void)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  byte in_Q;
  undefined4 auStack_40 [8];

  puVar1 = puRam802f2f70;
  *puRam802f2f6c = 1;
  uVar3 = uRam802f2f78;
  uVar5 = *puVar1;
  *puRam802f2f74 = 4;
  uVar3 = pool_cache_init(0xc,uVar5,0,0,uVar3,0,0,0,0,0);
  piVar2 = piRam802f2f7c;
  iVar7 = *piRam802f2f7c;
  *puRam802f2f80 = uVar3;
  if (0 < iVar7) {
    iVar7 = 0;
    do {
      uVar3 = kcpuset_create_raw(1);
      iVar8 = *piVar2;
      auStack_40[iVar7] = uVar3;
      iVar7 = iVar7 + 1;
    } while (iVar7 < iVar8);
  }
  iVar7 = coproc_movefrom_Privileged_only_Thread_and_Process_ID();
  uVar10 = *(uint *)(iVar7 + 0x158);
  if ((int)uVar10 < 7) {
    pic_set_priority(iVar7,7);
  }
  iVar8 = iRam802f2f88;
  iVar7 = iRam802f2f84;
  if (0 < *piVar2) {
    iVar11 = 0;
    iVar4 = 0;
    do {
      puVar6 = *(undefined4 **)((int)auStack_40 + iVar4);
      iVar11 = iVar11 + 1;
      *puVar6 = *(undefined4 *)(iVar4 + iVar7);
      puVar1 = (undefined4 *)(iVar4 + iVar8);
      iVar4 = iVar4 + 4;
      *(undefined4 **)*puVar1 = puVar6;
    } while (iVar11 < *piVar2);
  }
  *puRam802f2f8c = 1;
  *piVar2 = 0;
  iVar7 = coproc_movefrom_Privileged_only_Thread_and_Process_ID();
  uVar9 = *(uint *)(iVar7 + 0x158);
  if (uVar10 != uVar9) {
    disableIRQinterrupts();
    *(int *)(iVar7 + 0x164) = *(int *)(iVar7 + 0x164) + 1;
    pic_do_pending_ints((uint)(byte)(((int)(uVar10 - uVar9) < 0) << 4 | (uVar9 <= uVar10) << 2 |
                                     SBORROW4(uVar10,uVar9) << 1 | in_Q) << 0x1b,uVar10,0);
    *(int *)(iVar7 + 0x164) = *(int *)(iVar7 + 0x164) + -1;
    enableIRQinterrupts();
    iVar7 = coproc_movefrom_Privileged_only_Thread_and_Process_ID();
    if ((*(int *)(iVar7 + 0x164) == 0) &&
       (*(uint *)(iVar7 + 0x17c) >> (*(uint *)(iVar7 + 0x158) & 0xff) != 0)) {
      dosoftints();
    }
  }
  return;
}
