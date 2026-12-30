
void start(void)

{
  bool bVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;

  iVar2 = iRam80100380;
  coproc_moveto_Privileged_only_Thread_and_Process_ID(iRam80100380);
  puVar3 = puRam80100378;
  iVar4 = iRam8010037c - (int)puRam80100378;
  do {
    *puVar3 = 0;
    iVar5 = iVar4 + -4;
    bVar1 = 3 < iVar4;
    puVar3 = puVar3 + 1;
    iVar4 = iVar5;
  } while (iVar5 != 0 && bVar1);
  uVar6 = coproc_movefrom_Main_ID();
  *(undefined4 *)(iVar2 + 0x148) = uVar6;
  iVar2 = initarm();
  *(undefined4 *)(iVar2 + -4) = 0x8010036c;
  *(undefined4 *)(iVar2 + -8) = 0x80100358;
  *(int *)(iVar2 + -0xc) = iVar2;
  *(undefined4 *)(iVar2 + -0x10) = 0;
  main();
                    /* WARNING: Subroutine does not return */
  panic(0x80100388);
}
