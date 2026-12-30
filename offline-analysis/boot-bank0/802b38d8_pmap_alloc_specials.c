
void pmap_alloc_specials(uint *param_1,int param_2,uint *param_3,int *param_4)

{
  uint uVar1;
  int iVar2;

  uVar1 = *param_1;
  if (param_4 != (int *)0x0) {
    iVar2 = *(int *)((uVar1 >> 0x18) * 4 + iRam802b3960 + 0x44);
    if ((iVar2 == 0) || (iVar2 = *(int *)((uVar1 >> 0x14 & 0xf) * 0xc + iVar2 + 4), iVar2 == 0)) {
                    /* WARNING: Subroutine does not return */
      panic(uRam802b3964);
    }
    *param_4 = iVar2 + ((uVar1 & 0xff000) >> 10);
  }
  *param_3 = uVar1;
  *param_1 = uVar1 + param_2 * 0x1000;
  return;
}
