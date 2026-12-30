
void arm_boot_l1pt_init(undefined4 *param_1,uint *param_2)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  bool bVar6;
  uint *puVar8;
  uint *puVar7;

  iVar3 = 0x4000;
  puVar1 = param_1;
  do {
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
    puVar1[3] = 0;
    puVar1[4] = 0;
    puVar1[5] = 0;
    puVar1[6] = 0;
    puVar1[7] = 0;
    puVar1[8] = 0;
    puVar1[9] = 0;
    puVar1[10] = 0;
    puVar1[0xb] = 0;
    puVar1[0xc] = 0;
    puVar1[0xd] = 0;
    puVar1[0xe] = 0;
    puVar1[0xf] = 0;
    puVar1[0x10] = 0;
    puVar1[0x11] = 0;
    puVar1[0x12] = 0;
    puVar1[0x13] = 0;
    puVar1[0x14] = 0;
    puVar1[0x15] = 0;
    puVar1[0x16] = 0;
    puVar1[0x17] = 0;
    puVar1[0x18] = 0;
    puVar1[0x19] = 0;
    puVar1[0x1a] = 0;
    puVar1[0x1b] = 0;
    puVar1[0x1c] = 0;
    puVar1[0x1d] = 0;
    puVar1[0x1e] = 0;
    puVar1[0x1f] = 0;
    puVar1 = puVar1 + 0x20;
    iVar3 = iVar3 + -0x80;
  } while (iVar3 != 0);
  while( true ) {
    uVar2 = *param_2;
    puVar7 = param_2 + 1;
    uVar5 = param_2[2];
    puVar8 = param_2 + 3;
    param_2 = param_2 + 4;
    uVar2 = uVar2 >> 0x14;
    uVar4 = *puVar7 & 0xfff00000 | *puVar8;
    if (uVar5 == 0) break;
    do {
      param_1[uVar2] = uVar4;
      uVar2 = uVar2 + 1;
      uVar4 = uVar4 + 0x100000;
      bVar6 = uVar5 != 0;
      uVar5 = uVar5 - 1;
    } while (bVar6 && uVar5 != 0);
  }
  return;
}
