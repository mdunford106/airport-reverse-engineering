
void uvm_page_init(uint *param_1,uint *param_2)

{
  undefined1 uVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int *piVar6;
  int iVar7;
  uint *puVar8;
  int *piVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  int iStack_34;

  iVar4 = iRam8036d19c;
  piRam8036d1a0[8] = iRam8036d19c;
  iVar7 = coproc_movefrom_Privileged_only_Thread_and_Process_ID();
  *(int *)(iVar7 + 0xf8) = iVar4;
  uvmpdpol_init();
  mutex_init(uRam8036d1a4,3,0);
  mutex_init(uRam8036d1a8,3,5);
  iVar4 = iRam8036d1b8;
  piVar9 = piRam8036d1a0;
  iVar7 = *piRam8036d1ac;
  if (iVar7 == 0) {
                    /* WARNING: Subroutine does not return */
    panic(uRam8036d1d0);
  }
  if (iVar7 < 1) {
    uVar11 = 0;
    uVar10 = uVar11;
  }
  else {
    iVar12 = 0;
    iVar3 = 0;
    piVar6 = piRam8036d1b0;
    do {
      iVar3 = iVar3 + 1;
      iVar12 = iVar12 + (*piVar6 - piVar6[-1]);
      piVar6 = piVar6 + 8;
    } while (iVar7 != iVar3);
    uVar10 = (uint)((ulonglong)(uint)((iVar12 + 1) * 0x1000) * (ulonglong)uRam8036d1b4 >> 0x2b);
    uVar11 = uVar10 * 5;
  }
  iVar7 = *(int *)(iRam8036d1b8 + 0x1c);
  if (iVar7 == 0) {
    iVar7 = 1;
    *(undefined4 *)(iRam8036d1b8 + 0x1c) = 1;
  }
  *(int *)(iVar4 + 0x20) = iVar7 + -1;
  iVar4 = uvm_pageboot_alloc((iVar7 * 2 + uVar11) * 0x10);
  uVar11 = iVar4 + iVar7 * 0x20;
  iVar3 = 0;
  do {
    *piVar9 = iVar4 + *(int *)(iRam8036d1b8 + 0x1c) * iVar3 * 8;
    uvm_page_init_buckets(piVar9);
    piVar6 = piRam8036d1a0;
    *(int *)(piRam8036d1a0[8] + iVar3 * 4) =
         iVar4 + iVar7 * 0x10 + *(int *)(iRam8036d1b8 + 0x1c) * iVar3 * 8;
    iVar12 = iVar3 * 4;
    iVar3 = iVar3 + 1;
    uvm_page_init_buckets(iVar12 + piVar6[8]);
    piVar9 = piVar9 + 1;
  } while (iVar3 != 2);
  memset(uVar11,0,uVar10 * 0x50);
  if (0 < *piRam8036d1ac) {
    iStack_34 = 0;
    puVar8 = puRam8036d1bc;
    do {
      puVar8[2] = uVar11;
      iVar4 = puVar8[-1] - puVar8[-2];
      uVar11 = uVar11 + iVar4 * 0x50;
      puVar8[3] = uVar11;
      if (iVar4 != 0) {
        iVar3 = 0;
        uVar10 = puVar8[-2] << 0xc;
        iVar7 = 0;
        while( true ) {
          *(uint *)(puVar8[2] + iVar7 + 0x38) = uVar10;
          *(undefined4 *)(puVar8[2] + iVar7 + 0x3c) = 0;
          *(undefined4 *)(puVar8[2] + iVar7 + 0x40) = 0;
          *(undefined4 *)(puVar8[2] + iVar7 + 0x44) = 0;
          *(undefined4 *)(puVar8[2] + iVar7 + 0x48) = 0;
          *(undefined4 *)(puVar8[2] + iVar7 + 0x4c) = 0;
          if ((*puVar8 <= uVar10 >> 0xc) && (uVar10 >> 0xc < puVar8[1])) {
            uVar5 = puVar8[2];
            *(int *)(iRam8036d1b8 + 0xc) = *(int *)(iRam8036d1b8 + 0xc) + 1;
            uvm_pagefree(iVar7 + uVar5);
          }
          if (iVar4 == iVar3 + 1) break;
          iVar3 = iVar3 + 1;
          iVar7 = iVar7 + 0x50;
          uVar10 = uVar10 + 0x1000;
        }
      }
      iStack_34 = iStack_34 + 1;
      puVar8 = puVar8 + 8;
    } while (iStack_34 < *piRam8036d1ac);
  }
  *param_1 = *piRam8036d1c0 + 0xfffU & 0xfffff000;
  puVar2 = puRam8036d1c8;
  *param_2 = *puRam8036d1c4 & 0xfffff000;
  iVar4 = iRam8036d1b8;
  uVar1 = *puRam8036d1cc;
  iVar7 = piRam8036d1a0[8];
  *(undefined4 *)(iRam8036d1b8 + 0x2c) = *puVar2;
  *(undefined4 *)(iVar4 + 0x28) = 1;
  *(undefined1 *)(iVar7 + 0x10) = uVar1;
  *(undefined1 *)(piRam8036d1a0 + 2) = 1;
  return;
}
