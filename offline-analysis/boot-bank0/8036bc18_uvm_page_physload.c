
void uvm_page_physload(uint param_1,uint param_2,uint param_3,uint param_4,uint param_5)

{
  int *piVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  uint *puVar5;
  uint uVar6;
  uint uVar7;
  uint *puVar8;
  int iVar9;
  int iVar10;
  uint *puVar11;

  puVar2 = puRam8036bdec;
  if (*piRam8036bde4 == 0) {
                    /* WARNING: Subroutine does not return */
    panic(uRam8036be0c);
  }
  if (1 < param_5) {
                    /* WARNING: Subroutine does not return */
    panic(uRam8036be08,param_5);
  }
  if (param_2 <= param_1) {
                    /* WARNING: Subroutine does not return */
    panic(uRam8036be04);
  }
  iVar10 = *piRam8036bde8;
  if (iVar10 == 0x20) {
    printf(uRam8036bdf8);
    printf(uRam8036bdfc,0x20,param_1,0,param_2,0);
    printf(uRam8036be00);
    return;
  }
  puVar8 = puRam8036bdec;
  if (iVar10 < 1) {
    if (iVar10 == 0) goto LAB_8036bcf8;
  }
  else if (puRam8036bdec[4] == 0) {
    iVar3 = 0;
    puVar5 = puRam8036bdec;
    do {
      iVar3 = iVar3 + 1;
      if (iVar10 == iVar3) {
        if (iVar10 < 1) goto LAB_8036bcf8;
        if (param_1 < *puRam8036bdec) {
          iVar3 = 0;
          goto LAB_8036bd3c;
        }
        iVar3 = 0;
        puVar5 = puRam8036bdf0;
        goto LAB_8036bce4;
      }
      puVar11 = puVar5 + 0xc;
      puVar5 = puVar5 + 8;
    } while (*puVar11 == 0);
  }
                    /* WARNING: Subroutine does not return */
  panic(uRam8036bdf4);
  while (puVar5 = puVar8 + 8, *puVar8 <= param_1) {
LAB_8036bce4:
    puVar8 = puVar5;
    iVar3 = iVar3 + 1;
    if (iVar10 == iVar3) {
      puVar8 = puRam8036bdec + iVar10 * 8;
      goto LAB_8036bcf8;
    }
  }
LAB_8036bd3c:
  while( true ) {
    iVar9 = iVar10 + -1;
    puVar11 = puVar2 + iVar10 * 8;
    puVar5 = puVar2 + iVar9 * 8;
    uVar4 = puVar5[1];
    uVar6 = puVar5[2];
    uVar7 = puVar5[3];
    *puVar11 = *puVar5;
    puVar11[1] = uVar4;
    puVar11[2] = uVar6;
    puVar11[3] = uVar7;
    uVar4 = puVar5[5];
    uVar6 = puVar5[6];
    uVar7 = puVar5[7];
    puVar11[4] = puVar5[4];
    puVar11[5] = uVar4;
    puVar11[6] = uVar6;
    puVar11[7] = uVar7;
    if (iVar9 <= iVar3) break;
    iVar10 = iVar9;
  }
LAB_8036bcf8:
  puVar8[6] = param_5;
  *puVar8 = param_1;
  puVar8[1] = param_2;
  puVar8[2] = param_3;
  puVar8[4] = 0;
  piVar1 = piRam8036bde8;
  puVar8[3] = param_4;
  *piVar1 = *piVar1 + 1;
  return;
}
