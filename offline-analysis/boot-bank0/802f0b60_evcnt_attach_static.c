
void evcnt_attach_static(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined1 uVar3;

  uVar3 = strlen(*(undefined4 *)(param_1 + 0x18));
  *(undefined1 *)(param_1 + 0x11) = uVar3;
  uVar3 = strlen(*(undefined4 *)(param_1 + 0x1c));
  uVar1 = uRam802f0bc4;
  *(undefined1 *)(param_1 + 0x12) = uVar3;
  mutex_enter(uVar1);
  iVar2 = iRam802f0bc8;
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(iVar2 + 4);
  **(int **)(iVar2 + 4) = param_1;
  *(int *)(iVar2 + 4) = param_1 + 8;
  mutex_exit(uVar1);
  return;
}
