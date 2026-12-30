
undefined4 uvm_page_physget(int *param_1)

{
  uint *puVar1;
  int *piVar2;
  int *piVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  int iVar9;
  int *piVar10;

  piVar8 = piRam8036b7e8;
  piVar3 = piRam8036b7e4;
  iVar6 = 0;
  iVar7 = 0;
  do {
    iVar9 = *piRam8036b7e4;
    if (iVar9 <= iVar6) {
      do {
        if (0 < iVar9) {
          uVar4 = piRam8036b7e8[2];
          if (uVar4 < (uint)piRam8036b7e8[3]) {
            iVar6 = 0;
            piVar10 = piRam8036b7e8;
LAB_8036b6cc:
            *param_1 = uVar4 << 0xc;
            iVar7 = piVar10[2] + 1;
            piVar10[2] = iVar7;
            *piVar10 = iVar7;
            if (iVar7 != piVar10[1]) {
              return 1;
            }
            if (*piVar3 != 1) {
              iVar7 = *piVar3 + -1;
              *piRam8036b7e4 = iVar7;
              if (iVar7 <= iVar6) {
                return 1;
              }
              piVar8 = piVar8 + iVar6 * 8 + 8;
              do {
                iVar6 = iVar6 + 1;
                memcpy(piVar8 + -8,piVar8,0x20);
                piVar8 = piVar8 + 8;
              } while (iVar6 < iVar7);
              return 1;
            }
            goto LAB_8036b7dc;
          }
          iVar6 = 0;
          piVar2 = piRam8036b7e8;
          while( true ) {
            iVar6 = iVar6 + 1;
            if (iVar9 == iVar6) break;
            uVar4 = piVar2[10];
            puVar1 = (uint *)(piVar2 + 0xb);
            piVar10 = piVar2 + 8;
            piVar2 = piVar2 + 8;
            if (uVar4 < *puVar1) goto LAB_8036b6cc;
          }
        }
        iVar7 = iVar7 + 1;
        if (1 < iVar7) {
          return 0;
        }
        iVar9 = *piRam8036b7e4;
        iVar6 = 0;
      } while (iVar9 < 1);
    }
    if (*(char *)(iRam8036b7ec + 8) != '\0') {
                    /* WARNING: Subroutine does not return */
      panic(uRam8036b7f0);
    }
    piVar10 = piRam8036b7e8 + iVar6 * 8;
    if (piVar10[6] == iVar7) {
      uVar4 = piVar10[2];
      if (uVar4 == piRam8036b7e8[iVar6 * 8]) {
        uVar5 = piVar10[3];
        if (uVar4 < uVar5) {
          *param_1 = uVar4 << 0xc;
          iVar9 = piVar10[2];
          iVar7 = piVar10[1];
          piVar8[iVar6 * 8] = piVar8[iVar6 * 8] + 1;
          piVar10[2] = iVar9 + 1;
          if (iVar9 + 1 != iVar7) {
            return 1;
          }
          if (*piVar3 != 1) {
            iVar7 = *piVar3 + -1;
            *piVar3 = iVar7;
            if (iVar7 <= iVar6) {
              return 1;
            }
            piVar8 = piVar8 + iVar6 * 8 + 8;
            do {
              iVar6 = iVar6 + 1;
              memcpy(piVar8 + -8,piVar8,0x20);
              piVar8 = piVar8 + 8;
            } while (iVar6 < iVar7);
            return 1;
          }
          goto LAB_8036b7dc;
        }
      }
      else {
        uVar5 = piVar10[3];
      }
      if ((uVar5 == piVar10[1]) && (uVar4 < uVar5)) {
        *param_1 = (uVar5 - 1) * 0x1000;
        iVar7 = piVar10[3];
        piVar10[1] = piVar10[1] + -1;
        piVar10[3] = iVar7 + -1;
        if (iVar7 + -1 == *piVar10) {
          if (*piVar3 == 1) {
LAB_8036b7dc:
                    /* WARNING: Subroutine does not return */
            panic(uRam8036b7f4);
          }
          iVar7 = *piVar3 + -1;
          *piRam8036b7e4 = iVar7;
          if (iVar6 < iVar7) {
            piVar8 = piVar8 + iVar6 * 8 + 8;
            do {
              iVar6 = iVar6 + 1;
              memcpy(piVar8 + -8,piVar8,0x20);
              piVar8 = piVar8 + 8;
            } while (iVar6 < iVar7);
          }
        }
        return 1;
      }
    }
    iVar6 = iVar6 + 1;
  } while( true );
}
