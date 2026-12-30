
void uvm_init(void)

{
  undefined4 uStack_18;
  undefined4 uStack_14;

  if (*piRam80361a88 == 0) {
                    /* WARNING: Subroutine does not return */
    panic(uRam80361a98);
  }
  memset(uRam80361a8c,0,0xa0);
  *(undefined4 *)(iRam80361a90 + 0xc) = 0x800;
  uvm_page_init(&uStack_14,&uStack_18);
  uvm_map_init();
  uao_init();
  uvm_km_bootstrap(uStack_14,uStack_18);
  uvm_map_init_caches();
  uvm_amap_init();
  pmap_init();
  uvm_km_init();
  uvm_pager_init();
  uvm_loan_init();
  uvm_emap_sysinit();
  uao_create(uRam80361a94,2);
  uvmpdpol_reinit();
  uvm_anon_init();
  uvm_uarea_init();
  uvm_ra_init();
  return;
}
