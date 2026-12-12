
void add_pages(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int *piVar6;
  int *piVar7;

  puVar4 = *(undefined4 **)(param_1 + 0x14);
  piVar6 = (int *)(param_1 + 0x14);
  while( true ) {
    if ((puVar4 == (undefined4 *)0x0) || ((uint)param_2[2] < (uint)puVar4[2])) {
      piVar7 = *(int **)(param_1 + 0x10);
      *(int *)(param_1 + 0x10) = *piVar7;
      iVar1 = param_2[1];
      iVar2 = param_2[2];
      iVar3 = param_2[3];
      *piVar7 = *param_2;
      piVar7[1] = iVar1;
      piVar7[2] = iVar2;
      piVar7[3] = iVar3;
      piVar7[4] = param_2[4];
      *piVar7 = *piVar6;
      *piVar6 = (int)piVar7;
      return;
    }
    iVar1 = concat_pvaddr(puVar4,param_2);
    if (iVar1 != 0) break;
    piVar6 = (int *)*piVar6;
    puVar4 = (undefined4 *)*piVar6;
  }
  puVar5 = (undefined4 *)*puVar4;
  if (puVar5 == (undefined4 *)0x0) {
    return;
  }
  iVar1 = concat_pvaddr(puVar4,puVar5);
  if (iVar1 == 0) {
    return;
  }
  *puVar4 = *(undefined4 *)*puVar4;
  *puVar5 = *(undefined4 *)(param_1 + 0x10);
  *(undefined4 **)(param_1 + 0x10) = puVar5;
  return;
}
