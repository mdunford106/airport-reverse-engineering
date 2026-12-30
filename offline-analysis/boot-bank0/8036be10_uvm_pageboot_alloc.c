
uint uvm_pageboot_alloc(int param_1)

{
  char *pcVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  undefined4 auStack_2c [2];

  puVar3 = puRam8036bf68;
  puVar2 = puRam8036bf64;
  pcVar1 = pcRam8036bf60;
  if (*pcRam8036bf60 == '\0') {
    pmap_virtual_space(puRam8036bf64,puRam8036bf68);
    uVar8 = *puVar2;
    uVar9 = *puVar3;
    *pcVar1 = '\x01';
    *puVar2 = uVar8 + 0xfff & 0xfffff000;
    *puVar3 = uVar9 & 0xfffff000;
  }
  puVar4 = puRam8036bf6c;
  uVar9 = *puVar2;
  if ((uVar9 == *puVar3) || (uVar8 = param_1 + 0xfffU & 0xfffff000, *puVar3 - uVar9 < uVar8)) {
                    /* WARNING: Subroutine does not return */
    panic(uRam8036bf74);
  }
  uVar7 = uVar8 + uVar9;
  if (*puRam8036bf6c < uVar7) {
    uVar6 = pmap_growkernel(uVar7);
    *puVar4 = uVar6;
    if (uVar6 < uVar7) {
                    /* WARNING: Subroutine does not return */
      panic(uRam8036bf78);
    }
  }
  uVar6 = uVar9 + 0xfff & 0xfffff000;
  *puVar2 = uVar8 + *puVar2;
  if (uVar6 < uVar7) {
    do {
      iVar5 = uvm_page_physget(auStack_2c);
      if (iVar5 == 0) {
                    /* WARNING: Subroutine does not return */
        panic(uRam8036bf7c);
      }
      uVar8 = uVar6 + 0x1000;
      pmap_kenter_pa(uVar6,auStack_2c[0],3,0);
      uVar6 = uVar8;
    } while (uVar8 < uVar7);
  }
  pmap_update(*puRam8036bf70);
  return uVar9;
}
