
void uvm_pagefree(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  ushort uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint uVar11;

  uVar1 = uRam8036cde4;
  if (*(short *)(param_1 + 0x32) == 0) goto LAB_8036cae0;
  iVar10 = *(int *)(param_1 + 0x20);
  if (iVar10 == 0) {
    iVar10 = *(int *)(param_1 + 0x1c);
    if (iVar10 == 0) goto LAB_8036caa4;
    if ((*(ushort *)(param_1 + 0x36) & 2) == 0) {
      *(short *)(param_1 + 0x32) = *(short *)(param_1 + 0x32) + -1;
    }
    else {
      *(ushort *)(param_1 + 0x36) = *(ushort *)(param_1 + 0x36) & (ushort)uRam8036cdf0;
      atomic_dec_ptr(uVar1);
      iVar10 = *(int *)(param_1 + 0x1c);
    }
    *(undefined4 *)(iVar10 + 8) = 0;
    uVar5 = *(ushort *)(param_1 + 0x30);
    *(undefined4 *)(param_1 + 0x1c) = 0;
  }
  else {
    rb_tree_remove_node(iVar10 + 0x18,param_1);
    iVar8 = *(int *)(iVar10 + 4);
    if (iVar8 == iRam8036cdc0) {
      iVar7 = iVar8;
      if (*(int *)(iVar10 + 0x10) == 1) {
        holdrelel(iVar10);
        iVar7 = *(int *)(iVar10 + 4);
      }
      if ((iVar7 == iVar8) && (iVar8 = uvn_text_p(iVar10), iVar8 != 0)) {
        atomic_dec_ptr(uRam8036cdec);
      }
      else {
        atomic_dec_ptr(uRam8036cde8);
      }
    }
    else if (iVar8 == iRam8036cdc4) {
      atomic_dec_ptr(uRam8036cde4);
    }
    uVar1 = uRam8036cdc8;
    *(int *)(iVar10 + 0x10) = *(int *)(iVar10 + 0x10) + -1;
    uVar2 = uRam8036cdcc;
    iVar8 = *(int *)(param_1 + 0x14);
    if (iVar8 == 0) {
      *(undefined4 *)(iVar10 + 0xc) = *(undefined4 *)(param_1 + 0x18);
      iVar8 = *(int *)(param_1 + 0x14);
    }
    else {
      *(undefined4 *)(iVar8 + 0x18) = *(undefined4 *)(param_1 + 0x18);
    }
    **(int **)(param_1 + 0x18) = iVar8;
    *(undefined4 *)(param_1 + 0x20) = 0;
    *(ushort *)(param_1 + 0x30) = *(ushort *)(param_1 + 0x30) & (ushort)uVar1 & (ushort)uVar2;
LAB_8036caa4:
    uVar5 = *(ushort *)(param_1 + 0x30);
  }
  if ((uVar5 & 2) != 0) {
    wakeup(param_1);
    uVar5 = *(ushort *)(param_1 + 0x30);
  }
  *(ushort *)(param_1 + 0x30) = uVar5 & (ushort)uRam8036cdd0;
  if (*(short *)(param_1 + 0x32) != 0) {
    if (*(int *)(param_1 + 0x1c) == 0) {
      uvm_pagedequeue(param_1);
      return;
    }
    return;
  }
LAB_8036cae0:
  iVar10 = *(int *)(param_1 + 0x20);
  if (iVar10 == 0) {
    if (*(int *)(param_1 + 0x1c) != 0) {
      *(undefined4 *)(*(int *)(param_1 + 0x1c) + 8) = 0;
      atomic_dec_ptr(uRam8036cde4);
    }
  }
  else {
    rb_tree_remove_node(iVar10 + 0x18,param_1);
    iVar8 = *(int *)(iVar10 + 4);
    if (iVar8 == iRam8036cdc0) {
      iVar7 = iVar8;
      if (*(int *)(iVar10 + 0x10) == 1) {
        holdrelel(iVar10);
        iVar7 = *(int *)(iVar10 + 4);
      }
      if ((iVar7 == iVar8) && (iVar8 = uvn_text_p(iVar10), iVar8 != 0)) {
        atomic_dec_ptr(uRam8036cdec);
      }
      else {
        atomic_dec_ptr(uRam8036cde8);
      }
    }
    else if (iVar8 == iRam8036cdc4) {
      atomic_dec_ptr(uRam8036cde4);
    }
    *(int *)(iVar10 + 0x10) = *(int *)(iVar10 + 0x10) + -1;
    iVar8 = *(int *)(param_1 + 0x14);
    if (iVar8 == 0) {
      *(undefined4 *)(iVar10 + 0xc) = *(undefined4 *)(param_1 + 0x18);
      iVar8 = *(int *)(param_1 + 0x14);
    }
    else {
      *(undefined4 *)(iVar8 + 0x18) = *(undefined4 *)(param_1 + 0x18);
    }
    uVar1 = uRam8036cdc8;
    **(int **)(param_1 + 0x18) = iVar8;
    *(ushort *)(param_1 + 0x30) = *(ushort *)(param_1 + 0x30) & (ushort)uVar1;
    *(undefined4 *)(param_1 + 0x20) = 0;
  }
  uvm_pagedequeue(param_1);
  iVar10 = iRam8036cdd4;
  if (*(short *)(param_1 + 0x34) != 0) {
    *(undefined2 *)(param_1 + 0x34) = 0;
    *(int *)(iVar10 + 0x18) = *(int *)(iVar10 + 0x18) + -1;
  }
  iVar7 = iRam8036cdd4;
  uVar5 = *(ushort *)(param_1 + 0x30) >> 8;
  iVar3 = uvm_page_lookup_freelist(param_1);
  uVar4 = uvm_vm_page_to_phys(param_1);
  uVar11 = *(uint *)(iVar10 + 0x20);
  mutex_spin_enter(uRam8036cdd8);
  *(undefined2 *)(param_1 + 0x36) = 1;
  iVar10 = (uVar11 & uVar4 >> 0xc) * 8;
  iVar8 = (uVar5 & 1) * 4;
  iVar6 = iVar10 + *(int *)(iRam8036cddc + iVar3 * 4);
  iVar9 = *(int *)(iVar6 + iVar8);
  *(int *)(param_1 + 0xc) = iVar9;
  if (iVar9 != 0) {
    *(int *)(*(int *)(iVar6 + iVar8) + 0x10) = param_1 + 0xc;
  }
  *(int *)(iVar6 + iVar8) = param_1;
  *(int *)(param_1 + 0x10) = iVar6 + iVar8;
  *(int *)(iVar7 + 0x10) = *(int *)(iVar7 + 0x10) + 1;
  if ((uVar5 & 1) != 0) {
    *(int *)(iVar7 + 0x24) = *(int *)(iVar7 + 0x24) + 1;
  }
  iVar7 = coproc_movefrom_Privileged_only_Thread_and_Process_ID();
  iVar6 = *(int *)(iVar7 + 0xf8);
  *(int *)(param_1 + 0x28) = iVar6;
  *(undefined4 *)(param_1 + 0x2c) = 0;
  iVar10 = iVar10 + *(int *)(iVar6 + iVar3 * 4);
  iVar7 = *(int *)(iVar10 + iVar8);
  *(int *)(param_1 + 0x14) = iVar7;
  if (iVar7 != 0) {
    *(int *)(*(int *)(iVar10 + iVar8) + 0x18) = param_1 + 0x14;
  }
  *(int *)(iVar10 + iVar8) = param_1;
  *(int *)(param_1 + 0x18) = iVar10 + iVar8;
  uVar1 = uRam8036cdd8;
  *(int *)(iVar8 + iVar6 + 0x14) = *(int *)(iVar8 + iVar6 + 0x14) + 1;
  if (*(int *)(iVar6 + 0x18) < *(int *)(iVar6 + 0x14)) {
    *(undefined1 *)(iVar6 + 0x10) = *puRam8036cde0;
  }
  mutex_spin_exit(uVar1);
  return;
}
