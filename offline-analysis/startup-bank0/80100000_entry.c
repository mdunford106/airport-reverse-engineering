
void processEntry entry(undefined4 param_1)

{
  undefined4 *puVar1;
  undefined4 in_r1;
  undefined4 in_r2;
  undefined4 in_r3;
  char in_NG;
  char in_ZR;
  char in_CY;
  char in_OV;
  byte in_Q;

  puVar1 = puRam80100090;
  *puRam80100090 = param_1;
  puVar1[1] = in_r1;
  puVar1[2] = in_r2;
  puVar1[3] = in_r3;
  puVar1 = puRam80100098;
  *puRam80100098 = uRam8010009c;
  func_0x8010021c(puVar1,(uint)(byte)(in_NG << 4 | in_ZR << 3 | in_CY << 2 | in_OV << 1 | in_Q) <<
                         0x1b);
  setSupervisorMode();
  func_0x801000a4(uRam801000a0,&mmu_init_table);
  func_0x801001dc(0x44);
  *puRam80100094 = &a9_mpstart;
  SendEvent();
  func_0x801001dc(0x45);
  func_0x80100120(uRam801000a0);
  func_0x801001dc(0x21);
  func_0x801001dc(10);
  func_0x801001dc(0xd);
  *puRam80100098 = 0;
  start();
  return;
}
