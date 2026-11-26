// #### module: daemon   (9 functions) ####

// ===== sub_18F60  CacheDaemon__FailedEventObjectHandler  size=103 =====

void CacheDaemon__FailedEventObjectHandler(longlong *param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = (**(code **)(*param_1 + 0x20))();
  if ((iVar1 != 3) && (iVar1 != 5)) {
    uVar2 = (**(code **)(*param_1 + 0x20))(param_1);
    FUN_7ff674131d20(1,L"CacheDaemon.cpp",0x9c,
                     L"[%s], %s; unknown event object id, id:%d, object:0x%p",L"cached",
                     L"CacheDaemon::FailedEventObjectHandler",uVar2,param_1);
  }
  return;
}



// ===== sub_19150  CacheDaemon__initialize  size=3231 =====

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Removing unreachable block (ram,0x7ff674099301) */
/* WARNING: Removing unreachable block (ram,0x7ff674099311) */

undefined8 CacheDaemon__initialize(longlong param_1)

{
  longlong lVar1;
  char *pcVar2;
  char cVar3;
  undefined8 uVar4;
  ulonglong uVar5;
  undefined1 *puVar6;
  int iVar7;
  char *pcVar8;
  undefined8 uVar9;
  wchar_t *pwVar10;
  undefined1 auStack_1088 [32];
  wchar_t *local_1068;
  undefined8 local_1060;
  undefined *local_1058;
  undefined *local_1050;
  undefined1 local_1048 [8];
  undefined *local_1040;
  undefined *local_1038;
  undefined8 local_1030;
  undefined1 local_1028;
  undefined1 local_1027 [1023];
  undefined1 local_c28 [1008];
  undefined2 local_838;
  undefined1 local_836 [2044];
  undefined2 local_3a;
  ulonglong local_38;
  undefined8 local_30;
  
  local_30 = 0x7ff67409916b;
  local_1030 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_1088;
  uVar9 = 0;
  local_838 = 0;
  FUN_7ff67415857c(local_836,0,0x7fe);
  local_1028 = 0;
  FUN_7ff67415857c(local_1027,0,0x3ff);
  local_1038 = (undefined *)CONCAT44(local_1038._4_4_,0x400);
  local_1048[0] = 0;
  lVar1 = *(longlong *)(*(longlong *)(param_1 + 0x728) + 0x10);
  (*(code *)0x7612aba4)();
  local_1040 = (undefined *)0x0;
  if (lVar1 == 0) {
    iVar7 = 2;
LAB_7ff67409928e:
    lVar1 = *(longlong *)(param_1 + 0x728);
    pcVar2 = *(char **)(lVar1 + 0x10);
    uVar5 = 0xffffffffffffffff;
    pcVar8 = pcVar2;
    do {
      if (uVar5 == 0) break;
      uVar5 = uVar5 - 1;
      cVar3 = *pcVar8;
      pcVar8 = pcVar8 + 1;
    } while (cVar3 != '\0');
    puVar6 = (undefined1 *)0x0;
    FUN_7ff67415857c(pcVar2,0,~uVar5 - 1);
    *(undefined8 *)(lVar1 + 0x10) = 0;
    if (iVar7 != 0) {
      local_1058 = (undefined *)CONCAT44(local_1058._4_4_,iVar7);
      pwVar10 = L"[%s], %s; cannot execute, error:%d";
      uVar9 = 0xe1;
      goto LAB_7ff6740992ce;
    }
    FUN_7ff674142470(*(undefined8 *)(param_1 + 0x728));
  }
  else {
    iVar7 = (*(code *)0x7611e680)(&local_1040,lVar1,&DAT_7ff6741f6f50);
    if (((iVar7 != 0) || (local_1040 == (undefined *)0x0)) ||
       (iVar7 = (*(code *)0x7611ebe8)(local_c28,1,1000), iVar7 < 1)) {
      iVar7 = 3;
      goto LAB_7ff67409928e;
    }
    (*(code *)0x7611e110)(local_1040);
    local_1060._4_4_ = (undefined4)((ulonglong)local_1048 >> 0x20);
    puVar6 = local_c28;
  }
  local_3a = 0;
  local_1060 = (wchar_t *)CONCAT44(local_1060._4_4_,0x3ff);
  local_1068 = &local_838;
  (*(code *)0x7ffddb812070)(0,0,(ulonglong)puVar6 & 0xffffffff,0xffffffff);
  FUN_7ff67415857c(&local_1028,0,0x400);
  cVar3 = FUN_7ff674135030(&local_838);
  if (cVar3 != '\0') {
    cVar3 = CacheDaemon__checkPublisher(param_1);
    if (cVar3 == '\0') {
      return 0;
    }
    cVar3 = CacheDaemon_cpp(param_1);
    if (cVar3 == '\0') {
      return 0;
    }
    FUN_7ff674120d30();
    FUN_7ff6741216f0();
    FUN_7ff674120c00();
    FUN_7ff6741211f0();
    FUN_7ff6741210c0();
    FUN_7ff674120820();
    FUN_7ff6741214a0();
    FUN_7ff674120f90();
    FUN_7ff6741215c0();
    FUN_7ff674121320();
    FUN_7ff674120e60();
    FUN_7ff674120950();
    FUN_7ff674120ad0();
    FUN_7ff6740950e0();
    FUN_7ff67408c820();
    FUN_7ff6740880a0();
    FUN_7ff6740943a0();
    FUN_7ff6740826e0();
    FUN_7ff674082810();
    FUN_7ff674083530();
    FUN_7ff674084250();
    FUN_7ff674084f80();
    FUN_7ff674092a90();
    FUN_7ff674091260();
    FUN_7ff674091d10();
    if (DAT_7ff6742206a0 == 0) {
      local_1050 = &DAT_7ff6742206a8;
      local_1058 = &DAT_7ff67422069c;
      local_1060 = (wchar_t *)&DAT_7ff6742206a0;
      local_1068 = (wchar_t *)&DAT_7ff674220698;
      FUN_7ff674137e90(0x157,&DAT_7ff674166750,4,&DAT_7ff674166740);
    }
    if (DAT_7ff674220880 == 0) {
      local_1050 = &DAT_7ff674220888;
      local_1058 = &DAT_7ff67422087c;
      local_1060 = (wchar_t *)&DAT_7ff674220880;
      local_1068 = (wchar_t *)&DAT_7ff674220878;
      FUN_7ff674137e90(0x15,&DAT_7ff6741642c0,1,&DAT_7ff67415d90c);
    }
    if (DAT_7ff674220660 == 0) {
      local_1050 = &DAT_7ff674220670;
      local_1058 = &DAT_7ff674220668;
      local_1060 = (wchar_t *)&DAT_7ff674220660;
      local_1068 = (wchar_t *)&DAT_7ff67422064c;
      FUN_7ff674137e90(0xc,&DAT_7ff67416c210,1,&DAT_7ff6741666a4);
    }
    if (DAT_7ff674220790 == 0) {
      local_1050 = &DAT_7ff674220798;
      local_1058 = &DAT_7ff67422078c;
      local_1060 = (wchar_t *)&DAT_7ff674220790;
      local_1068 = (wchar_t *)&DAT_7ff674220788;
      FUN_7ff674137e90(7,&DAT_7ff674165ad0,1,&DAT_7ff674165ac0);
    }
    if (DAT_7ff674220750 == 0) {
      local_1050 = &DAT_7ff674220760;
      local_1058 = &DAT_7ff674220758;
      local_1060 = (wchar_t *)&DAT_7ff674220750;
      local_1068 = (wchar_t *)&DAT_7ff67422073c;
      FUN_7ff674137e90(0x10,&DAT_7ff674165dd0,1,&DAT_7ff674165ac4);
    }
    if (DAT_7ff6742205b0 == 0) {
      local_1050 = &DAT_7ff6742205b8;
      local_1058 = &DAT_7ff6742205ac;
      local_1060 = (wchar_t *)&DAT_7ff6742205b0;
      local_1068 = (wchar_t *)&DAT_7ff6742205a8;
      FUN_7ff674137e90(0xc,&DAT_7ff67416c880,1,&DAT_7ff67416c7e4);
    }
    if (DAT_7ff674220808 == 0) {
      local_1050 = &DAT_7ff674220810;
      local_1058 = &DAT_7ff674220804;
      local_1060 = (wchar_t *)&DAT_7ff674220808;
      local_1068 = (wchar_t *)&DAT_7ff674220800;
      FUN_7ff674137e90(0x23,&DAT_7ff674164bf0,1,&DAT_7ff674164264);
    }
    if (DAT_7ff674220718 == 0) {
      local_1050 = &DAT_7ff674220720;
      local_1058 = &DAT_7ff674220714;
      local_1060 = (wchar_t *)&DAT_7ff674220718;
      local_1068 = (wchar_t *)&DAT_7ff674220710;
      FUN_7ff674137e90(6,&DAT_7ff674166430,1,&DAT_7ff674165ac8);
    }
    if (DAT_7ff674220840 == 0) {
      local_1050 = &DAT_7ff674220850;
      local_1058 = &DAT_7ff674220848;
      local_1060 = (wchar_t *)&DAT_7ff674220840;
      local_1068 = (wchar_t *)&DAT_7ff67422082c;
      FUN_7ff674137e90(2,&DAT_7ff674164b00,1,&DAT_7ff6741640c4);
    }
    if (DAT_7ff6742207c8 == 0) {
      local_1050 = &DAT_7ff6742207d8;
      local_1058 = &DAT_7ff6742207d0;
      local_1060 = (wchar_t *)&DAT_7ff6742207c8;
      local_1068 = (wchar_t *)&DAT_7ff6742207b4;
      FUN_7ff674137e90(3,&DAT_7ff674165970,1,&DAT_7ff6741642b8);
    }
    if (DAT_7ff6742206d8 == 0) {
      local_1050 = &DAT_7ff6742206e8;
      local_1058 = &DAT_7ff6742206e0;
      local_1060 = (wchar_t *)&DAT_7ff6742206d8;
      local_1068 = (wchar_t *)&DAT_7ff6742206c4;
      FUN_7ff674137e90(1,&DAT_7ff6741666a8,1,&DAT_7ff6741666a0);
    }
    if (DAT_7ff6742205e8 == 0) {
      local_1050 = &DAT_7ff6742205f8;
      local_1058 = &DAT_7ff6742205f0;
      local_1060 = (wchar_t *)&DAT_7ff6742205e8;
      local_1068 = (wchar_t *)&DAT_7ff6742205d4;
      FUN_7ff674137e90(1,&DAT_7ff67416c7e8,1,&DAT_7ff67416c7e0);
    }
    if (DAT_7ff674220628 == 0) {
      local_1050 = &DAT_7ff674220630;
      local_1058 = &DAT_7ff674220624;
      local_1060 = (wchar_t *)&DAT_7ff674220628;
      local_1068 = (wchar_t *)&DAT_7ff674220620;
      FUN_7ff674137e90(2,&DAT_7ff67416c6f0,1,&DAT_7ff6741666d8);
    }
    if (DAT_7ff674220568 == 0) {
      local_1050 = &DAT_7ff674220578;
      local_1058 = &DAT_7ff674220570;
      local_1060 = (wchar_t *)&DAT_7ff674220568;
      local_1068 = (wchar_t *)&DAT_7ff674220554;
      FUN_7ff674137e90(10,&DAT_7ff67416cee0,2,&DAT_7ff67416ced0);
    }
    if (DAT_7ff6742203f0 == 0) {
      local_1050 = &DAT_7ff6742203f8;
      local_1058 = &DAT_7ff6742203ec;
      local_1060 = (wchar_t *)&DAT_7ff6742203f0;
      local_1068 = (wchar_t *)&DAT_7ff6742203e8;
      FUN_7ff674137e90(9,&DAT_7ff67416f510,1,&DAT_7ff67416f264);
    }
    if (DAT_7ff6742203b0 == 0) {
      local_1050 = &DAT_7ff6742203c0;
      local_1058 = &DAT_7ff6742203b8;
      local_1060 = (wchar_t *)&DAT_7ff6742203b0;
      local_1068 = (wchar_t *)&DAT_7ff67422039c;
      FUN_7ff674137e90(3,&DAT_7ff67416f8a0,1,&DAT_7ff67416f268);
    }
    if (DAT_7ff674220530 == 0) {
      local_1050 = &DAT_7ff674220538;
      local_1058 = &DAT_7ff67422052c;
      local_1060 = (wchar_t *)&DAT_7ff674220530;
      local_1068 = (wchar_t *)&DAT_7ff674220528;
      FUN_7ff674137e90(0x13,&DAT_7ff67416d2d0,1,&DAT_7ff67416ceb4);
    }
    if (DAT_7ff674220288 == 0) {
      local_1050 = &DAT_7ff674220290;
      local_1058 = &DAT_7ff674220284;
      local_1060 = (wchar_t *)&DAT_7ff674220288;
      local_1068 = (wchar_t *)&DAT_7ff674220280;
      FUN_7ff674137e90(1,&DAT_7ff67416fd10,1,&DAT_7ff67416fc44);
    }
    if (DAT_7ff6742202c0 == 0) {
      local_1050 = &DAT_7ff6742202d0;
      local_1058 = &DAT_7ff6742202c8;
      local_1060 = (wchar_t *)&DAT_7ff6742202c0;
      local_1068 = (wchar_t *)&DAT_7ff6742202ac;
      FUN_7ff674137e90(1,&DAT_7ff67416fc48,1,&DAT_7ff67416fc40);
    }
    if (DAT_7ff674220300 == 0) {
      local_1050 = &DAT_7ff674220308;
      local_1058 = &DAT_7ff6742202fc;
      local_1060 = (wchar_t *)&DAT_7ff674220300;
      local_1068 = (wchar_t *)&DAT_7ff6742202f8;
      FUN_7ff674137e90(1,&DAT_7ff67416fb80,1,&DAT_7ff67416fa28);
    }
    if (DAT_7ff674220338 == 0) {
      local_1050 = &DAT_7ff674220348;
      local_1058 = &DAT_7ff674220340;
      local_1060 = (wchar_t *)&DAT_7ff674220338;
      local_1068 = (wchar_t *)&DAT_7ff674220324;
      FUN_7ff674137e90(1,&DAT_7ff67416fac0,1,&DAT_7ff67416f9f4);
    }
    if (DAT_7ff674220378 == 0) {
      local_1050 = &DAT_7ff674220380;
      local_1058 = &DAT_7ff674220374;
      local_1060 = (wchar_t *)&DAT_7ff674220378;
      local_1068 = (wchar_t *)&DAT_7ff674220370;
      FUN_7ff674137e90(1,&DAT_7ff67416f9f8,1,&DAT_7ff67416f9f0);
    }
    if (DAT_7ff6742204d8 == 0) {
      local_1050 = &DAT_7ff6742204e8;
      local_1058 = &DAT_7ff6742204e0;
      local_1060 = (wchar_t *)&DAT_7ff6742204d8;
      local_1068 = (wchar_t *)&DAT_7ff6742204c4;
      FUN_7ff674137e90(0x37,&DAT_7ff67416db80,1,&DAT_7ff67416db70);
    }
    if (DAT_7ff674220460 == 0) {
      local_1050 = &DAT_7ff674220470;
      local_1058 = &DAT_7ff674220468;
      local_1060 = (wchar_t *)&DAT_7ff674220460;
      local_1068 = (wchar_t *)&DAT_7ff67422044c;
      FUN_7ff674137e90(1,&DAT_7ff67416f1d0,1,&DAT_7ff67416db78);
    }
    if (DAT_7ff6742204a0 == 0) {
      local_1050 = &DAT_7ff6742204a8;
      local_1058 = &DAT_7ff67422049c;
      local_1060 = (wchar_t *)&DAT_7ff6742204a0;
      local_1068 = (wchar_t *)&DAT_7ff674220498;
      FUN_7ff674137e90(3,&DAT_7ff67416f080,1,&DAT_7ff67416db74);
    }
    local_1040 = (undefined *)
                 (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x128,L"CacheDaemon.cpp");
    if (local_1040 == (undefined *)0x0) {
      uVar4 = 0;
    }
    else {
      uVar4 = PcCache_cpp(local_1040);
    }
    local_1040 = (undefined *)
                 (**(code **)(*DAT_7ff67421fd50 + 0x18))
                           (DAT_7ff67421fd50,0x20,L"CacheDaemon.cpp",0x140);
    local_1038 = local_1040;
    if (local_1040 != (undefined *)0x0) {
      uVar9 = FUN_7ff6741218f0(local_1040,uVar4);
    }
    *(undefined8 *)(param_1 + 0x8a0) = uVar9;
    FUN_7ff674081210(uVar4,L"CacheDaemon.cpp",0x141);
    local_1040 = &DAT_7ff67417bc88;
    cVar3 = FUN_7ff67412fda0(&local_1040,local_1048);
    if ((cVar3 == '\0') ||
       (cVar3 = (**(code **)(local_1040 + 0x10))(&local_1040,local_1048), cVar3 == '\0')) {
      local_1060 = L"CacheDaemon::initialize";
      local_1068 = L"cached";
      FUN_7ff674131d20(0,L"CacheDaemon.cpp",0x148,L"[%s], %s; failed to repair property transaction"
                      );
    }
    local_1060 = L"CacheDaemon::initialize";
    local_1068 = L"cached";
    FUN_7ff674131d20(3,L"CacheDaemon.cpp",0x14c,L"[%s], %s; daemon initialization success");
    return 1;
  }
  local_1058 = (undefined *)CONCAT44(local_1058._4_4_,1);
  pwVar10 = L"[%s], %s; failed to initialize db, dbId:%d";
  uVar9 = 0xf1;
LAB_7ff6740992ce:
  local_1060 = L"CacheDaemon::initialize";
  local_1068 = L"cached";
  FUN_7ff674131d20(0,L"CacheDaemon.cpp",uVar9,pwVar10);
  return 0;
}



// ===== sub_19E00  CacheDaemon__checkPublisher  size=187 =====

undefined8 CacheDaemon__checkPublisher(longlong param_1)

{
  undefined8 uVar1;
  int iVar2;
  
  iVar2 = Publisher__GetPublisherCode(*(undefined8 *)(*(longlong *)(param_1 + 0x728) + 0x20));
  *(int *)(param_1 + 0x730) = iVar2;
  uVar1 = *(undefined8 *)(*(longlong *)(param_1 + 0x728) + 0x20);
  if (iVar2 == -1) {
    FUN_7ff674131d20(0,L"CacheDaemon.cpp",0x155,
                     L"[%s], %s; invalid publisher, publisher:%s, publisherCode:%d",L"cached",
                     L"CacheDaemon::checkPublisher",uVar1,0xffffffff);
    return 0;
  }
  FUN_7ff674131d20(1,L"CacheDaemon.cpp",0x158,
                   L"[%s], %s; succeeded to check publisher, publisher:%s, publisherCode:%d",
                   L"cached",L"CacheDaemon::checkPublisher",uVar1,iVar2);
  return 1;
}



// ===== sub_19F90  CacheDaemon__loadWorldConfig  size=335 =====

undefined8 CacheDaemon__loadWorldConfig(longlong param_1)

{
  char cVar1;
  undefined4 local_res8 [2];
  
  local_res8[0] = 0;
  cVar1 = FUN_7ff67409a960(local_res8,*(undefined8 *)(param_1 + 0x800));
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"CacheDaemon.cpp",0x182,
                     L"[%s], %s; failed to load world cluster, dbRetValue:%d",L"cached",
                     L"CacheDaemon::loadWorldConfig",local_res8[0]);
    return 0;
  }
  FUN_7ff674131d20(1,L"CacheDaemon.cpp",0x185,
                   L"[%s], %s; succeeded to load world cluster, worldClusterId:%d",L"cached",
                   L"CacheDaemon::loadWorldConfig",(int)**(short **)(param_1 + 0x800));
  local_res8[0] = 0;
  cVar1 = FUN_7ff67409ad40(local_res8,*(undefined8 *)(param_1 + 0x800));
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"CacheDaemon.cpp",0x189,
                     L"[%s], %s; failed to load world list, dbRetValue:%d",L"cached",
                     L"CacheDaemon::loadWorldConfig",local_res8[0]);
    return 0;
  }
  FUN_7ff674131d20(1,L"CacheDaemon.cpp",0x18c,
                   L"[%s], %s; succeeded to load world list, worldCount:%d",L"cached",
                   L"CacheDaemon::loadWorldConfig",
                   *(undefined4 *)(*(longlong *)(param_1 + 0x800) + 0x28));
  return 1;
}



// ===== sub_1A0E0  CacheDaemon__initNetwork  size=729 =====

undefined8 CacheDaemon__initNetwork(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  undefined8 *puVar3;
  uint uVar4;
  undefined *local_res8;
  wchar_t *pwVar5;
  wchar_t *pwVar6;
  undefined4 uVar7;
  
  cVar2 = CreateIoCompletionPort(*(undefined4 *)(*(longlong *)(param_1 + 0x728) + 0x18));
  if (cVar2 == '\0') {
    FUN_7ff674131d20(0,L"CacheDaemon.cpp",0x194,L"[%s], %s; failed to initialize network.",L"cached"
                     ,L"CacheDaemon::initNetwork");
  }
  else {
    cVar2 = CacheDaemon__initChannelManager(param_1,*DAT_7ff674220a28);
    if (cVar2 != '\0') {
      FUN_7ff674130de0(*(undefined8 *)(*(longlong *)(param_1 + 0x728) + 0x30),
                       (int)**(short **)(param_1 + 0x800));
      local_res8 = &DAT_7ff67417bc00;
      uVar4 = *DAT_7ff674220a28 * 2 + 1;
      if (uVar4 < 0x10) {
        uVar4 = 0x10;
      }
      lVar1 = param_1 + 0x808;
      cVar2 = FUN_7ff67413f740(lVar1,uVar4);
      if (cVar2 == '\0') {
        FUN_7ff674131d20(0,L"CacheDaemon.cpp",0x1a5,L"[%s], %s; failed to initialize gamed channel",
                         L"cached",L"CacheDaemon::initNetwork");
        return 0;
      }
      *(longlong *)(param_1 + 0x740) = lVar1;
      cVar2 = Network_OpenPort(1,*(undefined2 *)(*(longlong *)(param_1 + 0x728) + 0x28),lVar1,
                               &local_res8,1,1);
      uVar4 = (uint)*(ushort *)(*(longlong *)(param_1 + 0x728) + 0x28);
      uVar7 = 1;
      pwVar6 = L"CacheDaemon::initNetwork";
      pwVar5 = L"cached";
      if (cVar2 == '\0') {
        FUN_7ff674131d20(0,L"CacheDaemon.cpp",0x1ac,
                         L"[%s], %s; failed to open gamed communication port, portId:%u, portNumber:%u"
                         ,L"cached",L"CacheDaemon::initNetwork",1,uVar4);
        return 0;
      }
      FUN_7ff674131d20(3,L"CacheDaemon.cpp",0x1b0,
                       L"[%s], %s; opened gamed port successfully, portId:%u, portNumber:%u",
                       L"cached",L"CacheDaemon::initNetwork",1,uVar4);
      puVar3 = (undefined8 *)
               (**(code **)(*DAT_7ff67421fd48 + 0x18))(DAT_7ff67421fd48,8,L"CacheDaemon.cpp",0x1b5);
      if (puVar3 == (undefined8 *)0x0) {
        puVar3 = (undefined8 *)0x0;
      }
      else {
        *puVar3 = &DAT_7ff67417bca0;
      }
      *(undefined8 **)(param_1 + 0x748) = puVar3;
      cVar2 = Network_OpenPort(2,*(undefined2 *)(*(longlong *)(param_1 + 0x728) + 0x2c),puVar3,
                               &local_res8,(ulonglong)pwVar5 & 0xffffffffffffff00,
                               (ulonglong)pwVar6 & 0xffffffffffffff00);
      if (cVar2 == '\0') {
        FUN_7ff674131d20(0,L"CacheDaemon.cpp",0x1b8,
                         L"[%s], %s; failed to open economy listen port, portId:%u, postNumber:%u",
                         L"cached",L"CacheDaemon::initNetwork",2,
                         *(undefined2 *)(*(longlong *)(param_1 + 0x728) + 0x2c));
        return 0;
      }
      FUN_7ff674131d20(3,L"CacheDaemon.cpp",0x1bd,L"[%s], %s; network initialization success",
                       L"cached",L"CacheDaemon::initNetwork",uVar7,uVar4);
      return 1;
    }
  }
  return 0;
}



// ===== sub_1A410  CacheDaemon__initChannelManager  size=295 =====

undefined8 CacheDaemon__initChannelManager(longlong param_1,int param_2)

{
  char cVar1;
  int *piVar2;
  undefined4 uVar3;
  
  if (param_2 < 1) {
    uVar3 = 0x7ff6;
    FUN_7ff674131d20(0,L"CacheDaemon.cpp",0x1c5,
                     L"== CRASH == [%s], %s; invalid parameter, bucketCount:%d",L"cached",
                     L"CacheDaemon::initChannelManager",param_2);
    FUN_7ff674131110(L"CacheDaemon.cpp",0x1c5,
                     L"== CRASH == [%s], %s; invalid parameter, bucketCount:%d",L"cached",
                     L"CacheDaemon::initChannelManager",CONCAT44(uVar3,param_2));
    return 0;
  }
  piVar2 = (int *)(**(code **)(*DAT_7ff67421fd50 + 0x18))
                            (DAT_7ff67421fd50,0x20,L"CacheDaemon.cpp",0x1c9);
  if (piVar2 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    *piVar2 = param_2;
    piVar2[2] = 0;
    piVar2[3] = 0;
    piVar2[4] = 0;
    piVar2[5] = 0;
    piVar2[6] = 0;
  }
  *(int **)(param_1 + 0x898) = piVar2;
  cVar1 = EconomyChannelManager__initChannelManager(piVar2);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"CacheDaemon.cpp",0x1cb,
                     L"[%s], %s; failed to initialize economy channel manager",L"cached",
                     L"CacheDaemon::initChannelManager");
    return 0;
  }
  return 1;
}



// ===== sub_1A540  CacheDaemon__onStart  size=100 =====

undefined1 CacheDaemon__onStart(longlong param_1)

{
  char cVar1;
  
  cVar1 = CacheDaemon__openListenPort();
  if (cVar1 == '\0') {
    return 0;
  }
  if (*(longlong *)(param_1 + 0x10) != 0) {
    FUN_7ff674148950();
  }
  FUN_7ff674131d20(3,L"CacheDaemon.cpp",0x1d8,L"[%s], %s; service ready",L"cached",
                   L"CacheDaemon::onStart");
  return 1;
}



// ===== sub_1A5B0  CacheDaemon__openListenPort  size=136 =====

undefined8 CacheDaemon__openListenPort(longlong param_1)

{
  undefined2 uVar1;
  char cVar2;
  
  cVar2 = Network_ReopenPort(2);
  uVar1 = *(undefined2 *)(*(longlong *)(param_1 + 0x728) + 0x2c);
  if (cVar2 == '\0') {
    FUN_7ff674131d20(0,L"CacheDaemon.cpp",0x1df,
                     L"[%s], %s; failed to open economy port, portId:%u, portNumber:%u",L"cached",
                     L"CacheDaemon::openListenPort",2,uVar1);
    return 0;
  }
  FUN_7ff674131d20(3,L"CacheDaemon.cpp",0x1e2,
                   L"[%s], %s; opened economy port successfully, portId:%u, portNumber:%u",L"cached"
                   ,L"CacheDaemon::openListenPort",2,uVar1);
  return 1;
}



// ===== sub_1A640  CacheDaemon__shutdown  size=125 =====

void CacheDaemon__shutdown(longlong param_1)

{
  FUN_7ff674131d20(3,L"CacheDaemon.cpp",0x1e9,L"[%s], %s; service shutdown",L"cached",
                   L"CacheDaemon::shutdown");
  FUN_7ff6741407d0(1);
  FUN_7ff674140740(1);
  FUN_7ff6741407d0(2);
  FUN_7ff674140740(2);
  FUN_7ff674140100();
  FUN_7ff674121a00(*(undefined8 *)(param_1 + 0x8a0));
  return;
}


