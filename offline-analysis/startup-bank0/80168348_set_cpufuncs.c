
undefined4 set_cpufuncs(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int *piVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint *puVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  undefined4 in_cr0;
  undefined4 in_cr9;
  undefined4 in_cr12;

  puVar8 = puRam80168660;
  uVar6 = *puRam80168660;
  if (uVar6 == 0) {
    uVar6 = cpufunc_id();
    uVar6 = uVar6 & 0xfffffff0;
    *puVar8 = uVar6;
  }
  puVar2 = puRam8016866c;
  if ((uVar6 & uRam80168664) != uRam80168668) {
                    /* WARNING: Subroutine does not return */
    panic(uRam801686a0);
  }
  memcpy(puRam8016866c,pvRam80168670,0x84);
  *puRam80168674 = 1;
  uVar6 = coproc_movefrom_Cache_Type();
  uVar4 = (*(code *)*puVar2)();
  piVar3 = piRam8016867c;
  if (uVar6 == uVar4) {
    puVar8 = puRam80168678;
  }
  else if (uVar6 >> 0x1d == 4) {
    uVar6 = coprocessor_movefromRt(0xf,1,1,in_cr0,in_cr0);
    *puRam80168690 = 0x1000;
    piVar3[8] = 0xe;
    get_cacheinfo_clidr(piVar3,0,uVar6 & 7);
    puVar8 = puRam80168678;
    *puRam80168678 = piVar3[5];
    iVar10 = iRam8016869c;
    if ((uVar6 >> 3 & 7) != 0) {
      get_cacheinfo_clidr(iRam8016869c,1);
      if (*(uint *)(iVar10 + 0x14) < *puVar8) {
        *puVar8 = *(uint *)(iVar10 + 0x14);
      }
    }
  }
  else {
    if ((uVar6 & 0x1000000) == 0) {
      *(undefined1 *)(piRam8016867c + 9) = 1;
      piVar3[8] = uVar6 >> 0x19 & 0xf;
    }
    else {
      piVar1 = piRam8016867c + 9;
      piRam8016867c[8] = uVar6 >> 0x19 & 0xf;
      if ((char)*piVar1 == '\0') {
        uVar4 = uVar6 & 0xfff;
        if ((uVar6 & 4) == 0) {
          iVar10 = 2;
        }
        else {
          iVar10 = 3;
        }
        uVar9 = uVar4 >> 3 & 7;
        piVar3[1] = 1 << (uVar6 & 3) + 3;
        if (uVar9 == 0) {
          if ((uVar6 & 4) == 0) {
            uVar4 = uVar4 >> 6 & 7;
            piVar3[2] = 1;
          }
          else {
            uVar4 = uVar4 >> 6 & 7;
            piVar3[1] = 0;
          }
        }
        else {
          piVar3[2] = iVar10 << (uVar9 - 1 & 0xff);
          if ((uVar6 & 0x800) == 0) {
            uVar4 = uVar4 >> 6 & 7;
          }
          else {
            uVar4 = uVar4 >> 6 & 7;
            uVar9 = (uVar4 - uVar9) + 9;
            if (uVar9 < 0x40) {
              uVar11 = 1 << (uVar9 & 0xff);
            }
            else {
              uVar11 = uRam80168698;
            }
            if (uVar9 < 0x40) {
              uVar11 = uVar11 - 0x1000;
            }
            *puRam80168690 = uVar11 | *puRam80168690;
          }
        }
        *piVar3 = iVar10 << uVar4 + 8;
      }
    }
    uVar6 = uVar6 >> 0xc;
    iVar10 = (uVar6 & 3) + 3;
    uVar4 = uVar6 & 0xfff;
    if ((uVar6 & 4) == 0) {
      iVar7 = 2;
    }
    else {
      iVar7 = 3;
    }
    uVar9 = uVar4 >> 3 & 7;
    piVar3[5] = 1 << iVar10;
    if (uVar9 == 0) {
      if ((uVar6 & 4) == 0) {
        uVar11 = uVar4 >> 6 & 7;
        piRam8016867c[6] = 1;
        uVar4 = uVar11;
      }
      else {
        uVar11 = uVar4 >> 6 & 7;
        piRam8016867c[5] = 0;
        uVar4 = uVar11;
      }
    }
    else {
      piRam8016867c[6] = iVar7 << (uVar9 - 1 & 0xff);
      if ((uVar6 & 0x800) == 0) {
        uVar11 = uVar4 >> 6 & 7;
        uVar4 = uVar11 - uVar9;
      }
      else {
        uVar11 = uVar4 >> 6 & 7;
        uVar4 = uVar11 - uVar9;
        uVar12 = uVar4 + 9;
        if (uVar12 < 0x40) {
          uVar5 = 1 << (uVar12 & 0xff);
        }
        else {
          uVar5 = uRam80168698;
        }
        if (uVar12 < 0x40) {
          uVar5 = uVar5 - 0x1000;
        }
        *puRam80168690 = uVar5 | *puRam80168690;
      }
    }
    puVar8 = puRam80168678;
    uVar12 = piVar3[5];
    *piRam80168680 = iVar7 + uVar9 + -2;
    piVar1 = piRam80168688;
    *piRam80168684 = iVar10;
    *piVar1 = (uVar4 - (uVar6 & 3)) + 6;
    piVar3[4] = iVar7 << uVar11 + 8;
    *puVar8 = uVar12;
  }
  *piRam8016868c = *puVar8 - 1;
  pmap_pte_init_armv7();
  if (*puRam80168690 != 0) {
    *(uint *)(iRam80168694 + 0x1c) = (*puRam80168690 >> 0xc) + 1;
  }
  coprocessor_moveto(0xf,0,0,7,in_cr9,in_cr12);
  coprocessor_moveto(0xf,0,1,0x80000000,in_cr9,in_cr12);
  return 0;
}
