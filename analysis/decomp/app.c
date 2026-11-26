// #### module: app   (31 functions) ####

// ===== sub_18AF0  main  size=116 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 main(undefined4 param_1,undefined8 param_2)

{
  undefined1 auStack_8f8 [32];
  undefined8 local_8d8;
  undefined1 local_8c8 [2224];
  ulonglong local_18;
  
  local_8d8 = 0xfffffffffffffffe;
  local_18 = DAT_7ff674217020 ^ (ulonglong)auStack_8f8;
  FUN_7ff674098b70(local_8c8);
  Daemon_Main(param_1,param_2);
  FUN_7ff674098c80(local_8c8);
  return 0;
}



// ===== sub_18FD0  CacheDaemon_initLog  size=384 =====

undefined8 CacheDaemon_initLog(longlong param_1)

{
  int iVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  longlong lVar4;
  undefined4 uVar5;
  
  uVar2 = (**(code **)(*DAT_7ff674220a18 + 0x10))();
  puVar3 = (undefined8 *)Config_LoadXml(uVar2);
  *(undefined8 **)(param_1 + 0x728) = puVar3;
  if (puVar3 != (undefined8 *)0x0) {
    (*(code *)0x7ffddb823bb0)(*puVar3);
    lVar4 = DAT_7ff674220a10;
    uVar5 = 0x105;
    iVar1 = *(int *)(*(longlong *)(param_1 + 0x728) + 0x1c);
    if (-1 < iVar1) {
      if (1 < iVar1) {
        if (iVar1 != 2) {
          return 0;
        }
        uVar5 = 0x147;
      }
      *(undefined4 *)(DAT_7ff674220a10 + 0x218) = 7;
      *(undefined4 *)(lVar4 + 0x21c) = uVar5;
      FUN_7ff67413be40(*(undefined8 *)(*(longlong *)(param_1 + 0x728) + 8));
      lVar4 = (**(code **)(*DAT_7ff67421fd50 + 0x18))
                        (DAT_7ff67421fd50,0x508,L"CacheDaemon.cpp",0xc0);
      if (lVar4 == 0) {
        lVar4 = 0;
      }
      else {
        lVar4 = FUN_7ff674140ea0(lVar4,*(undefined8 *)(*(longlong *)(param_1 + 0x728) + 8));
      }
      *(undefined1 *)(lVar4 + 0x72) = 0;
      FUN_7ff674131a60(*(undefined8 *)(param_1 + 8));
      FUN_7ff674131a60(lVar4);
      lVar4 = *(longlong *)(param_1 + 0x728);
      if ((((-1 < *(int *)(lVar4 + 0x18)) && (-1 < *(int *)(lVar4 + 0x38))) &&
          ((*(char *)(lVar4 + 0x3c) == '\0' ||
           ((((0 < *(int *)(lVar4 + 0x40) && (0 < *(int *)(lVar4 + 0x44))) &&
             (0 < *(int *)(lVar4 + 0x48))) && (0 < *(int *)(lVar4 + 0x4c))))))) &&
         ((*(char *)(lVar4 + 0x51) == '\0' || (0 < *(int *)(lVar4 + 0x54))))) {
        return 1;
      }
      FUN_7ff674131d20(0,L"CacheDaemon.cpp",0xca,L"[%s], %s; invalid configuration",L"cached",
                       L"CacheDaemon::initLog");
    }
  }
  return 0;
}



// ===== sub_19EC0  CacheDaemon_cpp  size=196 =====

bool CacheDaemon_cpp(longlong param_1)

{
  char cVar1;
  undefined2 *puVar2;
  undefined8 uVar3;
  
  puVar2 = (undefined2 *)
           (**(code **)(*DAT_7ff67421fd50 + 0x18))
                     (DAT_7ff67421fd50,0x30,L"CacheDaemon.cpp",0x15f,0xfffffffffffffffe);
  if (puVar2 == (undefined2 *)0x0) {
    puVar2 = (undefined2 *)0x0;
  }
  else {
    *puVar2 = 0;
    *(undefined8 *)(puVar2 + 0xc) = 0;
    uVar3 = (**(code **)(*DAT_7ff67421fd50 + 0x18))
                      (DAT_7ff67421fd50,0x20,
                       L"e:\\dailybuild01\\cachedaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
                       ,0x3c);
    *(undefined8 *)(puVar2 + 8) = uVar3;
    *(undefined8 *)uVar3 = uVar3;
    *(longlong *)(*(longlong *)(puVar2 + 8) + 8) = *(longlong *)(puVar2 + 8);
    *(longlong *)(*(longlong *)(puVar2 + 8) + 0x10) = *(longlong *)(puVar2 + 8);
    *(undefined1 *)(*(longlong *)(puVar2 + 8) + 0x1a) = 1;
    *(undefined1 *)(*(longlong *)(puVar2 + 8) + 0x1b) = 1;
    *(undefined4 *)(puVar2 + 0x14) = 0;
  }
  *(undefined2 **)(param_1 + 0x800) = puVar2;
  cVar1 = CacheDaemon__loadWorldConfig(param_1);
  return cVar1 != '\0';
}



// ===== sub_1A8A0  CacheDaemon_cpp  size=156 =====

ulonglong CacheDaemon_cpp(longlong param_1)

{
  undefined8 *puVar1;
  ulonglong uVar2;
  
  FUN_7ff674140740(1);
  FUN_7ff674121ed0(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0));
  puVar1 = (undefined8 *)
           (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x40,L"CacheDaemon.cpp",0x22c);
  if (puVar1 == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *(undefined4 *)(puVar1 + 1) = 10;
    puVar1[2] = 0;
    *(undefined4 *)(puVar1 + 3) = 0;
    *(undefined1 *)((longlong)puVar1 + 0x34) = 0;
    *puVar1 = &DAT_7ff67417bce0;
    puVar1[5] = 0;
    puVar1[4] = 0;
    *(undefined4 *)(puVar1 + 6) = 0xffffffff;
    *(undefined4 *)(puVar1 + 7) = 0;
  }
  uVar2 = FUN_7ff674149c80(*(undefined8 *)(param_1 + 0x718),puVar1);
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_A9640  PcCache_cpp  size=313 =====

undefined8 * PcCache_cpp(undefined8 *param_1)

{
  void *pvVar1;
  
  *(undefined4 *)((longlong)param_1 + 0xc) = 1;
  *(undefined4 *)(param_1 + 1) = 10;
  param_1[2] = 0;
  *(undefined1 *)(param_1 + 3) = 1;
  *(undefined4 *)((longlong)param_1 + 0x1c) = 0;
  param_1[4] = 0;
  *param_1 = &DAT_7ff6741ea9e0;
  (*(code *)0x7ffddd1f9ee0)(param_1 + 5);
  param_1[10] = 0;
  *(undefined4 *)(param_1 + 0xb) = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  *param_1 = &DAT_7ff6741ee980;
  param_1[0x11] = 0;
  param_1[0x12] = 0;
  param_1[0x13] = 0;
  param_1[0x14] = 0;
  param_1[0x15] = 0;
  param_1[0x10] = &DAT_7ff6741e5d70;
  FUN_7ff674135f20(param_1 + 0x10,0xa0);
  param_1[0x24] = 0;
  pvVar1 = (void *)(**(code **)(*DAT_7ff67421fd50 + 0x18))
                             (DAT_7ff67421fd50,0x90,L"PcCache.cpp",0x12d);
  if (pvVar1 == (void *)0x0) {
    pvVar1 = (void *)0x0;
  }
  else {
    _eh_vector_constructor_iterator_(pvVar1,0x28,2,FUN_7ff6740ea450,FUN_7ff6740ea470);
    _eh_vector_constructor_iterator_
              ((void *)((longlong)pvVar1 + 0x50),0x20,2,(_func_void_void_ptr *)&LAB_7ff67410cac0,
               FUN_7ff67410a950);
  }
  param_1[0x24] = pvVar1;
  return param_1;
}



// ===== sub_A97A0  PcCache_cpp  size=119 =====

void PcCache_cpp(undefined8 *param_1)

{
  *param_1 = &DAT_7ff6741ee980;
  if (param_1[0x24] != 0) {
    FUN_7ff67410c1d0();
    (**(code **)(*DAT_7ff67421fd50 + 0x38))(DAT_7ff67421fd50,param_1[0x24],L"PcCache.cpp",0x133);
  }
  param_1[0x10] = &DAT_7ff6741e5d70;
  FUN_7ff674135e40();
  FUN_7ff674123aa0(param_1);
  return;
}



// ===== sub_A9820  PcCache_cpp  size=71 =====

undefined8 PcCache_cpp(void)

{
  longlong lVar1;
  undefined8 uVar2;
  
  lVar1 = (**(code **)(*DAT_7ff67421fd50 + 0x18))
                    (DAT_7ff67421fd50,0x128,L"PcCache.cpp",0x139,0xfffffffffffffffe);
  if (lVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = PcCache_cpp(lVar1);
  }
  return uVar2;
}



// ===== sub_A9870  PcCache_cpp  size=5905 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined2
PcCache_cpp(undefined8 param_1,undefined8 param_2,undefined8 param_3,longlong param_4,
           longlong param_5)

{
  short *psVar1;
  undefined1 *puVar2;
  char cVar3;
  short sVar4;
  undefined2 uVar5;
  int iVar6;
  undefined8 uVar7;
  wchar_t *pwVar8;
  int iVar9;
  undefined1 auStackY_578 [32];
  undefined1 local_4c8 [8];
  undefined8 local_4c0;
  short *local_4b8;
  undefined8 local_4b0;
  int local_4a8;
  int local_4a4;
  undefined4 local_4a0 [2];
  undefined8 local_498;
  int local_490;
  longlong local_488;
  undefined *local_478;
  undefined8 local_470;
  undefined8 local_468;
  undefined8 local_460;
  undefined8 local_458;
  undefined8 local_450;
  undefined *local_428;
  undefined8 local_420;
  undefined8 local_418;
  undefined8 local_410;
  undefined8 local_408;
  undefined8 local_400;
  undefined *local_3d8;
  undefined8 local_3d0;
  undefined8 local_3c8;
  undefined8 local_3c0;
  undefined8 local_3b8;
  undefined8 local_3b0;
  undefined *local_388;
  undefined8 local_380;
  undefined8 local_378;
  undefined8 local_370;
  undefined8 local_368;
  undefined8 local_360;
  undefined *local_338;
  undefined8 local_330;
  undefined8 local_328;
  undefined8 local_320;
  undefined8 local_318;
  undefined8 local_310;
  undefined8 local_2e8;
  undefined *local_2d8;
  undefined8 local_2d0;
  undefined8 local_2c8;
  undefined8 local_2c0;
  undefined8 local_2b8;
  undefined8 local_2b0;
  undefined1 local_2a6 [110];
  undefined1 local_238 [160];
  undefined1 local_198 [160];
  undefined1 local_f8 [160];
  ulonglong local_58;
  
  local_2e8 = 0xfffffffffffffffe;
  local_58 = DAT_7ff674217020 ^ (ulonglong)auStackY_578;
  local_4c0 = param_1;
  local_488 = param_4;
  if ((param_4 == 0) || (param_5 == 0)) {
    FUN_7ff674131d20(0,L"PcCache.cpp",0x13f,
                     L"== CRASH == [%s], %s; invalid parameter, characterName:0x%p, fpc:0x%p");
    FUN_7ff674131110(L"PcCache.cpp",0x13f,
                     L"== CRASH == [%s], %s; invalid parameter, characterName:0x%p, fpc:0x%p",
                     L"pc cache");
    uVar5 = 2;
  }
  else {
    local_2d0 = 0;
    local_2c8 = 0;
    local_2c0 = 0;
    local_2b8 = 0;
    local_2b0 = 0;
    local_2d8 = &DAT_7ff6741e5d70;
    FUN_7ff674135f20(&local_2d8,0xa0);
    local_420 = 0;
    local_418 = 0;
    local_410 = 0;
    local_408 = 0;
    local_400 = 0;
    local_428 = &DAT_7ff6741df910;
    FUN_7ff674135f20(&local_428,0x48);
    _eh_vector_constructor_iterator_(local_f8,0x50,2,FUN_7ff674120a80,FUN_7ff6741209d0);
    local_330 = 0;
    local_328 = 0;
    local_320 = 0;
    local_318 = 0;
    local_310 = 0;
    local_338 = &DAT_7ff6741e5e00;
    FUN_7ff674135f20(&local_338,0x48);
    local_3d0 = 0;
    local_3c8 = 0;
    local_3c0 = 0;
    local_3b8 = 0;
    local_3b0 = 0;
    local_3d8 = &DAT_7ff6741e6370;
    FUN_7ff674135f20(&local_3d8,0x48);
    _eh_vector_constructor_iterator_(local_198,0x50,2,FUN_7ff674092a40,FUN_7ff674092990);
    local_380 = 0;
    local_378 = 0;
    local_370 = 0;
    local_368 = 0;
    local_360 = 0;
    local_388 = &DAT_7ff6741776b0;
    FUN_7ff674135f20(&local_388,0x48);
    _eh_vector_constructor_iterator_(local_238,0x50,2,FUN_7ff674121450,FUN_7ff6741213a0);
    local_470 = 0;
    local_468 = 0;
    local_460 = 0;
    local_458 = 0;
    local_450 = 0;
    local_478 = &DAT_7ff6741dfa60;
    FUN_7ff674135f20(&local_478,0x48);
    local_4a4 = 0;
    local_4b8 = (short *)0x0;
    local_4b0 = 0;
    sVar4 = FUN_7ff67413aec0(param_5,&local_4b8);
    if (sVar4 == 0) {
      FUN_7ff674131d20(0,L"PcCache.cpp",0x156,
                       L"[%s], %s; failed to decompose packet, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                      );
      uVar5 = 2;
    }
    else {
      cVar3 = FUN_7ff6741360b0(&local_2d8,0x158,param_2,1);
      if (((cVar3 == '\0') || (cVar3 = FUN_7ff674136270(&local_2d8,0x159,param_3,1), cVar3 == '\0'))
         || (cVar3 = FUN_7ff6741368a0(&local_2d8,local_4b0,(longlong)*local_4b8), cVar3 == '\0')) {
        pwVar8 = 
        L"[%s], %s; failed to initialize creature property data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
        ;
        uVar7 = 0x15e;
LAB_7ff67412adda:
        FUN_7ff674131d20(0,L"PcCache.cpp",uVar7,pwVar8);
LAB_7ff67412ae00:
        uVar5 = 0xc;
      }
      else {
        (*(code *)0x76126cb8)(param_4,local_2a6,0x21);
        sVar4 = FUN_7ff67413a9a0(param_5 + 0x28,
                                 (ulonglong)*(uint *)(param_5 + 0x40) + *(longlong *)(param_5 + 8),
                                 *(int *)(param_5 + 0x10) - *(uint *)(param_5 + 0x40));
        local_490 = (int)sVar4;
        local_4a8 = 0;
        if (0 < local_490) {
          do {
            local_4c8[0] = 0;
            cVar3 = FUN_7ff67413acb0(param_5,1,local_4c8);
            if (cVar3 == '\0') {
              FUN_7ff674131d20(0,L"PcCache.cpp",0x16b,
                               L"[%s], %s; failed to decompose packet, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                              );
              uVar5 = 2;
              goto LAB_7ff67412ae0a;
            }
            sVar4 = FUN_7ff67413a9a0(param_5 + 0x28,
                                     (ulonglong)*(uint *)(param_5 + 0x40) +
                                     *(longlong *)(param_5 + 8),
                                     *(int *)(param_5 + 0x10) - *(uint *)(param_5 + 0x40));
            iVar9 = (int)sVar4;
            switch(local_4c8[0]) {
            case 4:
            case 8:
            case 0xc:
            case 0xd:
            case 0x1a:
              if (iVar9 != 1) {
                FUN_7ff674131d20(0,L"PcCache.cpp",0x179,
                                 L"[%s], %s; invalid property data count, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, type:%d, propertyDataCount:%d"
                                );
                goto LAB_7ff67412ae00;
              }
              break;
            default:
              FUN_7ff674131d20(0,L"PcCache.cpp",0x195,
                               L"[%s], %s; invalid property type id, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, type:%d"
                              );
              goto LAB_7ff67412ae00;
            case 7:
              local_4a4 = iVar9;
              if (1 < iVar9 - 1U) {
                FUN_7ff674131d20(0,L"PcCache.cpp",0x181,
                                 L"[%s], %s; invalid init quest count, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, type:%d, initQuestCount:%d"
                                );
                uVar5 = 0xd;
                goto LAB_7ff67412ae0a;
              }
              break;
            case 0xe:
              if (iVar9 != 2) {
                FUN_7ff674131d20(0,L"PcCache.cpp",0x188,
                                 L"[%s], %s; invalid client option count, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, type:%d, clientOptionCount:%d"
                                );
                goto LAB_7ff67412ae00;
              }
              break;
            case 0x1b:
              if (iVar9 != 2) {
                FUN_7ff674131d20(0,L"PcCache.cpp",399,
                                 L"[%s], %s; invalid random store count, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, type:%d, randomStoreCount:%d"
                                );
                goto LAB_7ff67412ae00;
              }
            }
            iVar6 = 0;
            if (0 < iVar9) {
              do {
                local_498 = 0;
                local_4b8 = (short *)0x0;
                local_4b0 = 0;
                cVar3 = FUN_7ff67413acb0(param_5,1,&local_498);
                if (cVar3 == '\0') {
                  FUN_7ff674131d20(0,L"PcCache.cpp",0x19f,
                                   L"[%s], %s; failed to decompose packet, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                                  );
                  uVar5 = 2;
                  goto LAB_7ff67412ae0a;
                }
                sVar4 = FUN_7ff67413aec0(param_5,&local_4b8);
                if (sVar4 == 0) {
                  FUN_7ff674131d20(0,L"PcCache.cpp",0x1a4,
                                   L"[%s], %s; failed to decompose packet, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                                  );
                  uVar5 = 2;
                  goto LAB_7ff67412ae0a;
                }
                switch(local_4c8[0]) {
                case 4:
                  cVar3 = FUN_7ff6741360b0(&local_478,0xe,param_2,1);
                  if ((cVar3 == '\0') ||
                     (cVar3 = FUN_7ff6741368a0(&local_478,local_4b0,(longlong)*local_4b8),
                     cVar3 == '\0')) {
                    pwVar8 = 
                    L"[%s], %s; failed to initialize costume property data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    ;
                    uVar7 = 0x1e4;
                    goto LAB_7ff67412adda;
                  }
                  break;
                case 7:
                  puVar2 = local_238 + (longlong)iVar6 * 0x50;
                  cVar3 = FUN_7ff6741360b0(puVar2,0x24,param_2,1);
                  if (((cVar3 == '\0') ||
                      (cVar3 = FUN_7ff6741360b0(puVar2,0x25,local_498,1), cVar3 == '\0')) ||
                     (cVar3 = FUN_7ff6741368a0(puVar2,local_4b0,(longlong)*local_4b8), cVar3 == '\0'
                     )) {
                    pwVar8 = 
                    L"[%s], %s; failed to initialize quest property data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    ;
                    uVar7 = 0x1dc;
                    goto LAB_7ff67412adda;
                  }
                  break;
                case 8:
                  cVar3 = FUN_7ff6741368a0(&local_3d8,local_4b0,(longlong)*local_4b8);
                  if (cVar3 == '\0') {
                    pwVar8 = 
                    L"[%s], %s; failed to initialize quest list data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    ;
                    uVar7 = 0x1c3;
                    goto LAB_7ff67412adda;
                  }
                  break;
                case 0xc:
                  cVar3 = FUN_7ff6741368a0(&local_338,local_4b0,(longlong)*local_4b8);
                  if (cVar3 == '\0') {
                    pwVar8 = 
                    L"[%s], %s; failed to initialize discovery area data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    ;
                    uVar7 = 0x1bc;
                    goto LAB_7ff67412adda;
                  }
                  break;
                case 0xd:
                  cVar3 = FUN_7ff6741368a0(&local_428,local_4b0,(longlong)*local_4b8);
                  if (cVar3 == '\0') {
                    pwVar8 = 
                    L"[%s], %s; failed to initialize activated teleport data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    ;
                    uVar7 = 0x1ac;
                    goto LAB_7ff67412adda;
                  }
                  break;
                case 0xe:
                  puVar2 = local_f8 + (longlong)iVar6 * 0x50;
                  cVar3 = FUN_7ff6741360b0(puVar2,3,param_2,1);
                  if (((cVar3 == '\0') ||
                      (cVar3 = FUN_7ff6741360b0(puVar2,4,local_498,1), cVar3 == '\0')) ||
                     (cVar3 = FUN_7ff6741368a0(puVar2,local_4b0,(longlong)*local_4b8), cVar3 == '\0'
                     )) {
                    pwVar8 = 
                    L"[%s], %s; failed to initialize client option data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    ;
                    uVar7 = 0x1b5;
                    goto LAB_7ff67412adda;
                  }
                  break;
                case 0x1a:
                  cVar3 = FUN_7ff6741368a0(&local_388,local_4b0,(longlong)*local_4b8);
                  if (cVar3 == '\0') {
                    pwVar8 = 
                    L"[%s], %s; failed to initialize skill page data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    ;
                    uVar7 = 0x1d3;
                    goto LAB_7ff67412adda;
                  }
                  break;
                case 0x1b:
                  puVar2 = local_198 + (longlong)iVar6 * 0x50;
                  cVar3 = FUN_7ff6741360b0(puVar2,0x38,param_2,1);
                  if (((cVar3 == '\0') ||
                      (cVar3 = FUN_7ff6741360b0(puVar2,0x39,local_498,1), cVar3 == '\0')) ||
                     (cVar3 = FUN_7ff6741368a0(puVar2,local_4b0,(longlong)*local_4b8), cVar3 == '\0'
                     )) {
                    pwVar8 = 
                    L"[%s], %s; failed to initialize random store data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    ;
                    uVar7 = 0x1cc;
                    goto LAB_7ff67412adda;
                  }
                }
                *(int *)(param_5 + 0x3c) =
                     *(int *)(param_5 + 0x50 + (longlong)*(int *)(param_5 + 0x5c) * 4) + 1;
                psVar1 = (short *)(param_5 + 0x48 + (longlong)*(int *)(param_5 + 0x5c) * 2);
                *psVar1 = *psVar1 + -1;
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar9);
            }
            FUN_7ff67413a910(param_5 + 0x28);
            *(int *)(param_5 + 0x3c) =
                 *(int *)(param_5 + 0x50 + (longlong)*(int *)(param_5 + 0x5c) * 4) + 1;
            psVar1 = (short *)(param_5 + 0x48 + (longlong)*(int *)(param_5 + 0x5c) * 2);
            *psVar1 = *psVar1 + -1;
            local_4a8 = local_4a8 + 1;
          } while (local_4a8 < local_490);
        }
        FUN_7ff67413a910(param_5 + 0x28);
        local_4a0[0] = 0;
        cVar3 = CacheDB__CreateCharacter(local_4a0,param_2,&local_2d8,&local_428);
        if (cVar3 != '\0') {
          local_478 = &DAT_7ff6741dfa60;
          FUN_7ff674135e40(&local_478);
          _eh_vector_destructor_iterator_(local_238,0x50,2,FUN_7ff6741213a0);
          local_388 = &DAT_7ff6741776b0;
          FUN_7ff674135e40(&local_388);
          _eh_vector_destructor_iterator_(local_198,0x50,2,FUN_7ff674092990);
          local_3d8 = &DAT_7ff6741e6370;
          FUN_7ff674135e40(&local_3d8);
          local_338 = &DAT_7ff6741e5e00;
          FUN_7ff674135e40(&local_338);
          _eh_vector_destructor_iterator_(local_f8,0x50,2,FUN_7ff6741209d0);
          local_428 = &DAT_7ff6741df910;
          FUN_7ff674135e40(&local_428);
          local_2d8 = &DAT_7ff6741e5d70;
          FUN_7ff674135e40(&local_2d8);
          return 0;
        }
        FUN_7ff674131d20(0,L"PcCache.cpp",0x1f6,
                         L"[%s], %s; failed to create character, dbRetValue:%d, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, characterName:%s"
                        );
        uVar5 = 3;
      }
    }
LAB_7ff67412ae0a:
    local_478 = &DAT_7ff6741dfa60;
    FUN_7ff674135e40(&local_478);
    _eh_vector_destructor_iterator_(local_238,0x50,2,FUN_7ff6741213a0);
    local_388 = &DAT_7ff6741776b0;
    FUN_7ff674135e40(&local_388);
    _eh_vector_destructor_iterator_(local_198,0x50,2,FUN_7ff674092990);
    local_3d8 = &DAT_7ff6741e6370;
    FUN_7ff674135e40(&local_3d8);
    local_338 = &DAT_7ff6741e5e00;
    FUN_7ff674135e40(&local_338);
    _eh_vector_destructor_iterator_(local_f8,0x50,2,FUN_7ff6741209d0);
    local_428 = &DAT_7ff6741df910;
    FUN_7ff674135e40(&local_428);
    local_2d8 = &DAT_7ff6741e5d70;
    FUN_7ff674135e40(&local_2d8);
  }
  return uVar5;
}



// ===== sub_AB010  PcCache_cpp  size=6225 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined2
PcCache_cpp(undefined8 param_1,undefined8 param_2,undefined8 param_3,longlong param_4,
           longlong param_5)

{
  short *psVar1;
  undefined1 *puVar2;
  char cVar3;
  short sVar4;
  undefined2 uVar5;
  int iVar6;
  undefined8 uVar7;
  wchar_t *pwVar8;
  int iVar9;
  undefined1 auStackY_5c8 [32];
  undefined1 local_518 [8];
  undefined8 local_510;
  short *local_508;
  undefined8 local_500;
  int local_4f8;
  int local_4f4;
  undefined4 local_4f0 [2];
  undefined8 local_4e8;
  int local_4e0;
  longlong local_4d8;
  undefined *local_4c8;
  undefined8 local_4c0;
  undefined8 local_4b8;
  undefined8 local_4b0;
  undefined8 local_4a8;
  undefined8 local_4a0;
  undefined *local_478;
  undefined8 local_470;
  undefined8 local_468;
  undefined8 local_460;
  undefined8 local_458;
  undefined8 local_450;
  undefined *local_428;
  undefined8 local_420;
  undefined8 local_418;
  undefined8 local_410;
  undefined8 local_408;
  undefined8 local_400;
  undefined *local_3d8;
  undefined8 local_3d0;
  undefined8 local_3c8;
  undefined8 local_3c0;
  undefined8 local_3b8;
  undefined8 local_3b0;
  undefined *local_388;
  undefined8 local_380;
  undefined8 local_378;
  undefined8 local_370;
  undefined8 local_368;
  undefined8 local_360;
  undefined *local_338;
  undefined8 local_330;
  undefined8 local_328;
  undefined8 local_320;
  undefined8 local_318;
  undefined8 local_310;
  undefined8 local_2e8;
  undefined *local_2d8;
  undefined8 local_2d0;
  undefined8 local_2c8;
  undefined8 local_2c0;
  undefined8 local_2b8;
  undefined8 local_2b0;
  undefined1 local_2a6 [110];
  undefined1 local_238 [160];
  undefined1 local_198 [160];
  undefined1 local_f8 [160];
  ulonglong local_58;
  
  local_2e8 = 0xfffffffffffffffe;
  local_58 = DAT_7ff674217020 ^ (ulonglong)auStackY_5c8;
  local_510 = param_1;
  local_4d8 = param_4;
  if ((param_4 == 0) || (param_5 == 0)) {
    FUN_7ff674131d20(0,L"PcCache.cpp",0x206,
                     L"== CRASH == [%s], %s; invalid parameter, characterName:0x%p, fpc:0x%p");
    FUN_7ff674131110(L"PcCache.cpp",0x206,
                     L"== CRASH == [%s], %s; invalid parameter, characterName:0x%p, fpc:0x%p",
                     L"pc cache");
    uVar5 = 2;
  }
  else {
    local_2d0 = 0;
    local_2c8 = 0;
    local_2c0 = 0;
    local_2b8 = 0;
    local_2b0 = 0;
    local_2d8 = &DAT_7ff6741e5d70;
    FUN_7ff674135f20(&local_2d8,0xa0);
    local_420 = 0;
    local_418 = 0;
    local_410 = 0;
    local_408 = 0;
    local_400 = 0;
    local_428 = &DAT_7ff6741df910;
    FUN_7ff674135f20(&local_428,0x48);
    _eh_vector_constructor_iterator_(local_f8,0x50,2,FUN_7ff674120a80,FUN_7ff6741209d0);
    local_330 = 0;
    local_328 = 0;
    local_320 = 0;
    local_318 = 0;
    local_310 = 0;
    local_338 = &DAT_7ff6741e5e00;
    FUN_7ff674135f20(&local_338,0x48);
    local_3d0 = 0;
    local_3c8 = 0;
    local_3c0 = 0;
    local_3b8 = 0;
    local_3b0 = 0;
    local_3d8 = &DAT_7ff6741e6370;
    FUN_7ff674135f20(&local_3d8,0x48);
    _eh_vector_constructor_iterator_(local_198,0x50,2,FUN_7ff674092a40,FUN_7ff674092990);
    local_380 = 0;
    local_378 = 0;
    local_370 = 0;
    local_368 = 0;
    local_360 = 0;
    local_388 = &DAT_7ff6741776b0;
    FUN_7ff674135f20(&local_388,0x48);
    _eh_vector_constructor_iterator_(local_238,0x50,2,FUN_7ff674121450,FUN_7ff6741213a0);
    local_4c0 = 0;
    local_4b8 = 0;
    local_4b0 = 0;
    local_4a8 = 0;
    local_4a0 = 0;
    local_4c8 = &DAT_7ff6741dfa60;
    FUN_7ff674135f20(&local_4c8,0x48);
    local_470 = 0;
    local_468 = 0;
    local_460 = 0;
    local_458 = 0;
    local_450 = 0;
    local_478 = &DAT_7ff6741734b0;
    FUN_7ff674135f20(&local_478,0x48);
    local_4f4 = 0;
    local_508 = (short *)0x0;
    local_500 = 0;
    sVar4 = FUN_7ff67413aec0(param_5,&local_508);
    if (sVar4 == 0) {
      FUN_7ff674131d20(0,L"PcCache.cpp",0x21e,
                       L"[%s], %s; failed to decompose packet, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                      );
      uVar5 = 2;
    }
    else {
      cVar3 = FUN_7ff6741360b0(&local_2d8,0x158,param_2,1);
      if (((cVar3 == '\0') || (cVar3 = FUN_7ff674136270(&local_2d8,0x159,param_3,1), cVar3 == '\0'))
         || (cVar3 = FUN_7ff6741368a0(&local_2d8,local_500,(longlong)*local_508), cVar3 == '\0')) {
        pwVar8 = 
        L"[%s], %s; failed to initialize creature property data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
        ;
        uVar7 = 0x226;
LAB_7ff67412c69f:
        FUN_7ff674131d20(0,L"PcCache.cpp",uVar7,pwVar8);
LAB_7ff67412c6c5:
        uVar5 = 0xc;
      }
      else {
        (*(code *)0x76126cb8)(param_4,local_2a6,0x21);
        sVar4 = FUN_7ff67413a9a0(param_5 + 0x28,
                                 (ulonglong)*(uint *)(param_5 + 0x40) + *(longlong *)(param_5 + 8),
                                 *(int *)(param_5 + 0x10) - *(uint *)(param_5 + 0x40));
        local_4e0 = (int)sVar4;
        local_4f8 = 0;
        if (0 < local_4e0) {
          do {
            local_518[0] = 0;
            cVar3 = FUN_7ff67413acb0(param_5,1,local_518);
            if (cVar3 == '\0') {
              FUN_7ff674131d20(0,L"PcCache.cpp",0x233,
                               L"[%s], %s; failed to decompose packet, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                              );
              uVar5 = 2;
              goto LAB_7ff67412c6cf;
            }
            sVar4 = FUN_7ff67413a9a0(param_5 + 0x28,
                                     (ulonglong)*(uint *)(param_5 + 0x40) +
                                     *(longlong *)(param_5 + 8),
                                     *(int *)(param_5 + 0x10) - *(uint *)(param_5 + 0x40));
            iVar9 = (int)sVar4;
            switch(local_518[0]) {
            case 4:
            case 8:
            case 0xc:
            case 0xd:
            case 0x11:
            case 0x1a:
              if (iVar9 != 1) {
                FUN_7ff674131d20(0,L"PcCache.cpp",0x242,
                                 L"[%s], %s; invalid property data count, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, type:%d, propertyDataCount:%d"
                                );
                goto LAB_7ff67412c6c5;
              }
              break;
            default:
              FUN_7ff674131d20(0,L"PcCache.cpp",0x25e,
                               L"[%s], %s; invalid property type id, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, type:%d"
                              );
              goto LAB_7ff67412c6c5;
            case 7:
              local_4f4 = iVar9;
              if (1 < iVar9 - 1U) {
                FUN_7ff674131d20(0,L"PcCache.cpp",0x24a,
                                 L"[%s], %s; invalid init quest count, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, type:%d, initQuestCount:%d"
                                );
                uVar5 = 0xd;
                goto LAB_7ff67412c6cf;
              }
              break;
            case 0xe:
              if (iVar9 != 2) {
                FUN_7ff674131d20(0,L"PcCache.cpp",0x251,
                                 L"[%s], %s; invalid client option count, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, type:%d, clientOptionCount:%d"
                                );
                goto LAB_7ff67412c6c5;
              }
              break;
            case 0x1b:
              if (iVar9 != 2) {
                FUN_7ff674131d20(0,L"PcCache.cpp",600,
                                 L"[%s], %s; invalid random store count, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, type:%d, randomStoreCount:%d"
                                );
                goto LAB_7ff67412c6c5;
              }
            }
            iVar6 = 0;
            if (0 < iVar9) {
              do {
                local_4e8 = 0;
                local_508 = (short *)0x0;
                local_500 = 0;
                cVar3 = FUN_7ff67413acb0(param_5,1,&local_4e8);
                if (cVar3 == '\0') {
                  FUN_7ff674131d20(0,L"PcCache.cpp",0x268,
                                   L"[%s], %s; failed to decompose packet, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                                  );
                  uVar5 = 2;
                  goto LAB_7ff67412c6cf;
                }
                sVar4 = FUN_7ff67413aec0(param_5,&local_508);
                if (sVar4 == 0) {
                  FUN_7ff674131d20(0,L"PcCache.cpp",0x26d,
                                   L"[%s], %s; failed to decompose packet, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                                  );
                  uVar5 = 2;
                  goto LAB_7ff67412c6cf;
                }
                switch(local_518[0]) {
                case 4:
                  cVar3 = FUN_7ff6741360b0(&local_4c8,0xe,param_2,1);
                  if ((cVar3 == '\0') ||
                     (cVar3 = FUN_7ff6741368a0(&local_4c8,local_500,(longlong)*local_508),
                     cVar3 == '\0')) {
                    pwVar8 = 
                    L"[%s], %s; failed to initialize costume property data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    ;
                    uVar7 = 0x2ad;
                    goto LAB_7ff67412c69f;
                  }
                  break;
                case 7:
                  puVar2 = local_238 + (longlong)iVar6 * 0x50;
                  cVar3 = FUN_7ff6741360b0(puVar2,0x24,param_2,1);
                  if (((cVar3 == '\0') ||
                      (cVar3 = FUN_7ff6741360b0(puVar2,0x25,local_4e8,1), cVar3 == '\0')) ||
                     (cVar3 = FUN_7ff6741368a0(puVar2,local_500,(longlong)*local_508), cVar3 == '\0'
                     )) {
                    pwVar8 = 
                    L"[%s], %s; failed to initialize quest property data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    ;
                    uVar7 = 0x2a5;
                    goto LAB_7ff67412c69f;
                  }
                  break;
                case 8:
                  cVar3 = FUN_7ff6741368a0(&local_3d8,local_500,(longlong)*local_508);
                  if (cVar3 == '\0') {
                    pwVar8 = 
                    L"[%s], %s; failed to initialize quest list data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    ;
                    uVar7 = 0x28c;
                    goto LAB_7ff67412c69f;
                  }
                  break;
                case 0xc:
                  cVar3 = FUN_7ff6741368a0(&local_338,local_500,(longlong)*local_508);
                  if (cVar3 == '\0') {
                    pwVar8 = 
                    L"[%s], %s; failed to initialize discovery area data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    ;
                    uVar7 = 0x285;
                    goto LAB_7ff67412c69f;
                  }
                  break;
                case 0xd:
                  cVar3 = FUN_7ff6741368a0(&local_428,local_500,(longlong)*local_508);
                  if (cVar3 == '\0') {
                    pwVar8 = 
                    L"[%s], %s; failed to initialize activated teleport data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    ;
                    uVar7 = 0x275;
                    goto LAB_7ff67412c69f;
                  }
                  break;
                case 0xe:
                  puVar2 = local_f8 + (longlong)iVar6 * 0x50;
                  cVar3 = FUN_7ff6741360b0(puVar2,3,param_2,1);
                  if (((cVar3 == '\0') ||
                      (cVar3 = FUN_7ff6741360b0(puVar2,4,local_4e8,1), cVar3 == '\0')) ||
                     (cVar3 = FUN_7ff6741368a0(puVar2,local_500,(longlong)*local_508), cVar3 == '\0'
                     )) {
                    pwVar8 = 
                    L"[%s], %s; failed to initialize client option data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    ;
                    uVar7 = 0x27e;
                    goto LAB_7ff67412c69f;
                  }
                  break;
                case 0x11:
                  cVar3 = FUN_7ff6741368a0(&local_478,local_500,(longlong)*local_508);
                  if (cVar3 == '\0') {
                    pwVar8 = 
                    L"[%s], %s; failed to initialize extra creature property data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    ;
                    uVar7 = 0x2b4;
                    goto LAB_7ff67412c69f;
                  }
                  break;
                case 0x1a:
                  cVar3 = FUN_7ff6741368a0(&local_388,local_500,(longlong)*local_508);
                  if (cVar3 == '\0') {
                    pwVar8 = 
                    L"[%s], %s; failed to initialize skill page data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    ;
                    uVar7 = 0x29c;
                    goto LAB_7ff67412c69f;
                  }
                  break;
                case 0x1b:
                  puVar2 = local_198 + (longlong)iVar6 * 0x50;
                  cVar3 = FUN_7ff6741360b0(puVar2,0x38,param_2,1);
                  if (((cVar3 == '\0') ||
                      (cVar3 = FUN_7ff6741360b0(puVar2,0x39,local_4e8,1), cVar3 == '\0')) ||
                     (cVar3 = FUN_7ff6741368a0(puVar2,local_500,(longlong)*local_508), cVar3 == '\0'
                     )) {
                    pwVar8 = 
                    L"[%s], %s; failed to initialize random store data, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    ;
                    uVar7 = 0x295;
                    goto LAB_7ff67412c69f;
                  }
                }
                *(int *)(param_5 + 0x3c) =
                     *(int *)(param_5 + 0x50 + (longlong)*(int *)(param_5 + 0x5c) * 4) + 1;
                psVar1 = (short *)(param_5 + 0x48 + (longlong)*(int *)(param_5 + 0x5c) * 2);
                *psVar1 = *psVar1 + -1;
                iVar6 = iVar6 + 1;
              } while (iVar6 < iVar9);
            }
            FUN_7ff67413a910(param_5 + 0x28);
            *(int *)(param_5 + 0x3c) =
                 *(int *)(param_5 + 0x50 + (longlong)*(int *)(param_5 + 0x5c) * 4) + 1;
            psVar1 = (short *)(param_5 + 0x48 + (longlong)*(int *)(param_5 + 0x5c) * 2);
            *psVar1 = *psVar1 + -1;
            local_4f8 = local_4f8 + 1;
          } while (local_4f8 < local_4e0);
        }
        FUN_7ff67413a910(param_5 + 0x28);
        local_4f0[0] = 0;
        cVar3 = CacheDB__Extra_CreateCharacter(local_4f0,param_2,&local_2d8,&local_428);
        if (cVar3 != '\0') {
          local_478 = &DAT_7ff6741734b0;
          FUN_7ff674135e40(&local_478);
          local_4c8 = &DAT_7ff6741dfa60;
          FUN_7ff674135e40(&local_4c8);
          _eh_vector_destructor_iterator_(local_238,0x50,2,FUN_7ff6741213a0);
          local_388 = &DAT_7ff6741776b0;
          FUN_7ff674135e40(&local_388);
          _eh_vector_destructor_iterator_(local_198,0x50,2,FUN_7ff674092990);
          local_3d8 = &DAT_7ff6741e6370;
          FUN_7ff674135e40(&local_3d8);
          local_338 = &DAT_7ff6741e5e00;
          FUN_7ff674135e40(&local_338);
          _eh_vector_destructor_iterator_(local_f8,0x50,2,FUN_7ff6741209d0);
          local_428 = &DAT_7ff6741df910;
          FUN_7ff674135e40(&local_428);
          local_2d8 = &DAT_7ff6741e5d70;
          FUN_7ff674135e40(&local_2d8);
          return 0;
        }
        FUN_7ff674131d20(0,L"PcCache.cpp",0x2c4,
                         L"[%s], %s; failed to create character, dbRetValue:%d, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, characterName:%s"
                        );
        uVar5 = 3;
      }
    }
LAB_7ff67412c6cf:
    local_478 = &DAT_7ff6741734b0;
    FUN_7ff674135e40(&local_478);
    local_4c8 = &DAT_7ff6741dfa60;
    FUN_7ff674135e40(&local_4c8);
    _eh_vector_destructor_iterator_(local_238,0x50,2,FUN_7ff6741213a0);
    local_388 = &DAT_7ff6741776b0;
    FUN_7ff674135e40(&local_388);
    _eh_vector_destructor_iterator_(local_198,0x50,2,FUN_7ff674092990);
    local_3d8 = &DAT_7ff6741e6370;
    FUN_7ff674135e40(&local_3d8);
    local_338 = &DAT_7ff6741e5e00;
    FUN_7ff674135e40(&local_338);
    _eh_vector_destructor_iterator_(local_f8,0x50,2,FUN_7ff6741209d0);
    local_428 = &DAT_7ff6741df910;
    FUN_7ff674135e40(&local_428);
    local_2d8 = &DAT_7ff6741e5d70;
    FUN_7ff674135e40(&local_2d8);
  }
  return uVar5;
}



// ===== sub_AD1A0  PcCache_cpp  size=4149 =====

void PcCache_cpp(longlong *param_1)

{
  int iVar1;
  char cVar2;
  undefined8 *puVar3;
  longlong lVar4;
  longlong lVar5;
  
  iVar1 = *(int *)(DAT_7ff6742205a0 + 0x730);
  cVar2 = FUN_7ff6741269c0(param_1,(&DAT_7ff6742173fc)[(longlong)iVar1 * 0x10]);
  if (cVar2 != '\0') {
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x30,L"PcCache.cpp",0x362);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741ecbd0;
      *(undefined1 *)(puVar3 + 5) = 3;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0x18) == 0) {
      *(undefined8 **)(lVar5 + 0x18) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",3
                      );
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x30,L"PcCache.cpp",0x363);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741ecbd0;
      *(undefined1 *)(puVar3 + 5) = 4;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0x20) == 0) {
      *(undefined8 **)(lVar5 + 0x20) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",4
                      );
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x30,L"PcCache.cpp",0x364);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741ecbd0;
      *(undefined1 *)(puVar3 + 5) = 5;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0x28) == 0) {
      *(undefined8 **)(lVar5 + 0x28) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",5
                      );
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x30,L"PcCache.cpp",0x365);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741ecbd0;
      *(undefined1 *)(puVar3 + 5) = 0xb;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0x58) == 0) {
      *(undefined8 **)(lVar5 + 0x58) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",
                       0xb);
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x28,L"PcCache.cpp",0x367);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741eec80;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0x38) == 0) {
      *(undefined8 **)(lVar5 + 0x38) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",7
                      );
    }
    lVar4 = (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x78,L"PcCache.cpp",0x368);
    lVar5 = 0;
    if (lVar4 != 0) {
      lVar5 = FUN_7ff67412f090();
    }
    if (lVar5 == 0) {
      lVar5 = 0;
    }
    else {
      lVar5 = lVar5 + 0x28;
    }
    lVar4 = param_1[4];
    if (lVar4 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar4 + 0x40) == 0) {
      *(longlong *)(lVar4 + 0x40) = lVar5;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",8
                      );
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x28,L"PcCache.cpp",0x36a);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741ef540;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0x48) == 0) {
      *(undefined8 **)(lVar5 + 0x48) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",9
                      );
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x28,L"PcCache.cpp",0x36b);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741ef650;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0x50) == 0) {
      *(undefined8 **)(lVar5 + 0x50) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",
                       10);
    }
    lVar4 = (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x78,L"PcCache.cpp",0x36d);
    lVar5 = 0;
    if (lVar4 != 0) {
      lVar5 = FUN_7ff674128840();
    }
    if (lVar5 == 0) {
      lVar5 = 0;
    }
    else {
      lVar5 = lVar5 + 0x28;
    }
    lVar4 = param_1[4];
    if (lVar4 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar4 + 0x60) == 0) {
      *(longlong *)(lVar4 + 0x60) = lVar5;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",
                       0xc);
    }
    lVar4 = (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x78,L"PcCache.cpp",0x36e);
    lVar5 = 0;
    if (lVar4 != 0) {
      lVar5 = FUN_7ff6741284a0();
    }
    if (lVar5 == 0) {
      lVar5 = 0;
    }
    else {
      lVar5 = lVar5 + 0x28;
    }
    lVar4 = param_1[4];
    if (lVar4 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar4 + 0x68) == 0) {
      *(longlong *)(lVar4 + 0x68) = lVar5;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",
                       0xd);
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x28,L"PcCache.cpp",0x36f);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741ec6b0;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0x70) == 0) {
      *(undefined8 **)(lVar5 + 0x70) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",
                       0xe);
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x30,L"PcCache.cpp",0x370);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741ecbd0;
      *(undefined1 *)(puVar3 + 5) = 0xf;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0x78) == 0) {
      *(undefined8 **)(lVar5 + 0x78) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",
                       0xf);
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x28,L"PcCache.cpp",0x375);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741df030;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0x80) == 0) {
      *(undefined8 **)(lVar5 + 0x80) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",
                       0x10);
    }
    if ((0 < iVar1) && (iVar1 < 8)) {
      lVar4 = (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x78,L"PcCache.cpp",0x382);
      lVar5 = 0;
      if (lVar4 != 0) {
        lVar5 = FUN_7ff67412fb90(lVar4);
      }
      if (lVar5 == 0) {
        lVar5 = 0;
      }
      else {
        lVar5 = lVar5 + 0x28;
      }
      FUN_7ff674126a50(param_1,0x11,lVar5);
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x28,L"PcCache.cpp",0x388);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741ef760;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0xa0) == 0) {
      *(undefined8 **)(lVar5 + 0xa0) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",
                       0x14);
    }
    lVar4 = (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x78,L"PcCache.cpp",0x38a);
    lVar5 = 0;
    if (lVar4 != 0) {
      lVar5 = FUN_7ff6741294c0();
    }
    if (lVar5 == 0) {
      lVar5 = 0;
    }
    else {
      lVar5 = lVar5 + 0x28;
    }
    lVar4 = param_1[4];
    if (lVar4 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar4 + 0xd0) == 0) {
      *(longlong *)(lVar4 + 0xd0) = lVar5;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",
                       0x1a);
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x28,L"PcCache.cpp",0x38b);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741ef180;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0xa8) == 0) {
      *(undefined8 **)(lVar5 + 0xa8) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",
                       0x15);
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x28,L"PcCache.cpp",0x38c);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741ef1e0;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0xb0) == 0) {
      *(undefined8 **)(lVar5 + 0xb0) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",
                       0x16);
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x28,L"PcCache.cpp",0x38d);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741ef240;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0xb8) == 0) {
      *(undefined8 **)(lVar5 + 0xb8) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",
                       0x17);
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x28,L"PcCache.cpp",0x38e);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741ef2a0;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0xc0) == 0) {
      *(undefined8 **)(lVar5 + 0xc0) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",
                       0x18);
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x28,L"PcCache.cpp",0x38f);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741ef300;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 200) == 0) {
      *(undefined8 **)(lVar5 + 200) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",
                       0x19);
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x28,L"PcCache.cpp",0x390);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741eeb50;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0xd8) == 0) {
      *(undefined8 **)(lVar5 + 0xd8) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",
                       0x1b);
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x28,L"PcCache.cpp",0x392);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741decd0;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0xe8) == 0) {
      *(undefined8 **)(lVar5 + 0xe8) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",
                       0x1d);
    }
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x28,L"PcCache.cpp",0x393);
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      FUN_7ff674127390(puVar3);
      *puVar3 = &DAT_7ff6741dee10;
    }
    lVar5 = param_1[4];
    if (lVar5 == 0) {
      cVar2 = (**(code **)(*param_1 + 0x40))(param_1);
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x181,
                       L"[cache object], not initialized children, type:%d",(int)cVar2);
    }
    else if (*(longlong *)(lVar5 + 0xf0) == 0) {
      *(undefined8 **)(lVar5 + 0xf0) = puVar3;
    }
    else {
      FUN_7ff674131d20(0,L"CacheObject.cpp",0x186,L"[cache object], already set children, type:%d",
                       0x1e);
    }
  }
  return;
}



// ===== sub_BCA60  Daemon_Usage  size=263 =====

void Daemon_Usage(undefined8 param_1)

{
  code *pcVar1;
  
  (*(code *)0x76125454)(L"Usage: %s [<option>]\n",param_1);
  (*(code *)0x76125454)(L"      %s\n",L"--help");
  (*(code *)0x76125454)(L"        : this screen.\n");
  (*(code *)0x76125454)(L"      %s\n",L"--version");
  (*(code *)0x76125454)(L"        : version.\n");
  (*(code *)0x76125454)(L"      %s\n",L"--window");
  (*(code *)0x76125454)(L"        : window console mode. DEFAULT\n");
  (*(code *)0x76125454)(L"      %s\n",L"--window-exitcmd");
  (*(code *)0x76125454)(L"        : window console mode and exit cmd\n");
  (*(code *)0x76125454)(L"      %s\n",L"--text");
  (*(code *)0x76125454)(L"        : text console mode.\n");
  (*(code *)0x76125454)(L"      %s [<postfix>] [<confdir>]\n",L"--install");
  (*(code *)0x76125454)
            (
            L"        : install service [with service name <postfix>] [with config dir <confdir>].\n"
            );
  (*(code *)0x76125454)(L"      %s [<postfix>]\n",L"--uninstall");
  (*(code *)0x76125454)(L"        : uninstall service [with service name <postfix>].\n");
  (*(code *)0x76110d20)(1);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}



// ===== sub_BCCC0  Daemon_Main  size=1013 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void Daemon_Main(int param_1,undefined8 *param_2)

{
  longlong *plVar1;
  code *pcVar2;
  int iVar3;
  int iVar4;
  undefined8 uVar5;
  longlong lVar6;
  int iVar7;
  longlong lVar8;
  undefined1 auStack_298 [32];
  wchar_t *local_278;
  undefined4 local_264;
  undefined4 local_248;
  undefined4 local_240;
  undefined1 local_238 [528];
  ulonglong local_28;
  
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_298;
  lVar8 = (longlong)param_1;
  (*(code *)0x7ffddb81d8a0)();
  _DAT_7ff67421ff6c = local_264;
  DAT_7ff67421ff68 = local_248;
  DAT_7ff67421fd5c = local_240;
  FUN_7ff67413bd60();
  if (DAT_7ff67421fd48 == 0) {
    DAT_7ff67421fd48 = FUN_7ff674134e50();
  }
  else {
    local_278 = (wchar_t *)CONCAT44(local_278._4_4_,1);
    FUN_7ff674131d20(0,L"source\\Memory.cpp",0x39,
                     L"== CRASH == [memory], already initialized memory manager, section: %d");
    FUN_7ff674131110(L"source\\Memory.cpp",0x39,
                     L"== CRASH == [memory], already initialized memory manager, section: %d");
  }
  if (DAT_7ff67421fd50 == 0) {
    DAT_7ff67421fd50 = FUN_7ff674134e50(2);
  }
  else {
    local_278 = (wchar_t *)CONCAT44(local_278._4_4_,2);
    FUN_7ff674131d20(0,L"source\\Memory.cpp",0x39,
                     L"== CRASH == [memory], already initialized memory manager, section: %d");
    FUN_7ff674131110(L"source\\Memory.cpp",0x39,
                     L"== CRASH == [memory], already initialized memory manager, section: %d");
  }
  if (DAT_7ff674220a18 == (longlong *)0x0) {
    FUN_7ff674131d20(0,L"source\\Daemon.cpp",0xa5,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\Daemon.cpp",0xa5,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\Daemon.cpp",0xa5,&DAT_7ff674178378);
  }
  lVar6 = 1;
  if (1 < lVar8) {
    do {
      iVar3 = (*(code *)0x7614bcfc)(param_2[lVar6],L"--version");
      if (iVar3 == 0) {
        uVar5 = (**(code **)(*DAT_7ff674220a18 + 0x20))();
        (*(code *)0x76125454)(&DAT_7ff6741f30a8,uVar5);
        plVar1 = DAT_7ff674220a18 + 0xb;
        uVar5 = (**(code **)(*DAT_7ff674220a18 + 0x18))();
        local_278 = L"0.0.210.359";
        (*(code *)0x76125454)(L"%s %s %s / PlatformBinary server %s\n",uVar5,L"service",plVar1);
        (**(code **)(*DAT_7ff674220a18 + 0x38))();
        (*(code *)0x76110d20)(0);
        pcVar2 = (code *)swi(3);
        (*pcVar2)();
        return;
      }
      lVar6 = lVar6 + 1;
    } while (lVar6 < lVar8);
  }
  (*(code *)0x7ffddb81c630)(0,local_238,0x104);
  (*(code *)0x7ffddc88c210)(local_238);
  (*(code *)0x7ffddc88c480)(local_238);
  FUN_7ff67413eb80(DAT_7ff674220a18 + 0x5e,local_238);
  lVar6 = (*(code *)0x7ffddb837ec0)();
  if (lVar6 == 0) {
    DAT_7ff67421fd58 = 0;
  }
  else {
    iVar3 = 1;
    DAT_7ff67421fd58 = 2;
    lVar6 = 1;
    if (1 < lVar8) {
      iVar7 = 3;
      do {
        iVar4 = (*(code *)0x7614bcfc)(param_2[lVar6],L"--help");
        if (iVar4 == 0) {
          Daemon_Usage(*param_2);
          pcVar2 = (code *)swi(3);
          (*pcVar2)();
          return;
        }
        iVar4 = (*(code *)0x7614bcfc)(param_2[lVar6],L"--text");
        if (iVar4 == 0) {
          DAT_7ff67421fd58 = 1;
        }
        else {
          iVar4 = (*(code *)0x7614bcfc)(param_2[lVar6],L"--window");
          if (iVar4 == 0) {
            DAT_7ff67421fd58 = 2;
          }
          else {
            iVar4 = (*(code *)0x7614bcfc)(param_2[lVar6],L"--install");
            if ((iVar4 == 0) && (iVar7 < param_1)) {
              Service_BuildCommandLine(param_2[(longlong)iVar3 + 1],param_2[(longlong)iVar3 + 2]);
              (*(code *)0x76110d20)(0);
              pcVar2 = (code *)swi(3);
              (*pcVar2)();
              return;
            }
            iVar4 = (*(code *)0x7614bcfc)(param_2[lVar6],L"--uninstall");
            if (iVar4 == 0) {
              FUN_7ff67414b4c0(param_2[(longlong)iVar3 + 1]);
              (*(code *)0x76110d20)(0);
              pcVar2 = (code *)swi(3);
              (*pcVar2)();
              return;
            }
            iVar4 = (*(code *)0x7614c470)(param_2[lVar6],L"--conf",(longlong)DAT_7ff674219110);
            if (iVar4 != 0) {
              Daemon_Usage(*param_2);
              pcVar2 = (code *)swi(3);
              (*pcVar2)();
              return;
            }
            FUN_7ff67413eb80(DAT_7ff674220a18 + 0x5e,
                             param_2[lVar6] + 2 + (longlong)DAT_7ff674219110 * 2);
          }
        }
        lVar6 = lVar6 + 1;
        iVar3 = iVar3 + 1;
        iVar7 = iVar7 + 1;
      } while (lVar6 < lVar8);
    }
  }
  uVar5 = FUN_7ff67413cb70();
  FUN_7ff67413d320(uVar5,DAT_7ff67421fd58 != 0);
  return;
}



// ===== sub_BD710  Daemon_Start  size=2341 =====

undefined8 Daemon_Start(longlong *param_1)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *plVar3;
  char cVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  undefined8 uVar8;
  longlong lVar9;
  longlong lVar10;
  ulonglong uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 *puVar14;
  longlong lVar15;
  wchar_t *pwVar16;
  
  uVar8 = (*(code *)0x7612aba4)(0);
  (*(code *)0x76169458)(uVar8);
  FUN_7ff674142f50();
  FUN_7ff674143f80();
  lVar9 = (*(code *)0x7ffddb836f90)(0,0,0,0);
  param_1[5] = lVar9;
  FUN_7ff6741478f0(param_1 + 0x13);
  FUN_7ff674146f90(param_1[1]);
  *(undefined4 *)(param_1 + 4) = 3;
  lVar9 = param_1[2];
  if (lVar9 != 0) {
    (*(code *)0x7ffddd12d780)(lVar9 + 0x30);
    *(undefined4 *)(lVar9 + 0x58) = 3;
    (*(code *)0x7ffddd12d880)(lVar9 + 0x30);
  }
  plVar2 = (longlong *)param_1[1];
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x40))(plVar2,3);
  }
  lVar10 = (*(code *)0x7ffddb7f2b00)();
  lVar9 = *(longlong *)param_1[1];
  plVar2 = param_1 + 0xb;
  uVar11 = (**(code **)(*param_1 + 0x20))(param_1);
  uVar8 = (**(code **)(*param_1 + 0x10))(param_1);
  (**(code **)(lVar9 + 0x48))
            (param_1[1],1,L"[%s], starting, daemon: %s, version: %s",uVar8,uVar11,plVar2);
  if (DAT_7ff67421fd40 == (longlong *)0x0) {
    DAT_7ff67421fd40 = (longlong *)FUN_7ff674134e50(0);
  }
  else {
    FUN_7ff674131d20(0,L"source\\Memory.cpp",0x39,
                     L"== CRASH == [memory], already initialized memory manager, section: %d",
                     uVar11 & 0xffffffff00000000);
    FUN_7ff674131110(L"source\\Memory.cpp",0x39,
                     L"== CRASH == [memory], already initialized memory manager, section: %d",0);
  }
  FUN_7ff674131950();
  if (DAT_7ff6742208b8 != 0) {
    *(undefined1 *)(DAT_7ff6742208b8 + 0x30) = 1;
  }
  if (DAT_7ff67421fd58 == 0) {
    FUN_7ff67413e270();
  }
  cVar4 = (**(code **)(*param_1 + 0x40))(param_1);
  if (cVar4 == '\0') {
    lVar9 = *(longlong *)param_1[1];
    uVar8 = (**(code **)(*param_1 + 0x20))();
    uVar12 = (**(code **)(*param_1 + 0x10))(param_1);
    (**(code **)(lVar9 + 0x48))
              (param_1[1],0,L"[%s], log initialize failed, daemon: %s",uVar12,uVar8);
  }
  else {
    FUN_7ff67413e350(param_1);
    uVar8 = (**(code **)(*param_1 + 0x20))(param_1);
    uVar12 = (**(code **)(*param_1 + 0x20))(param_1);
    uVar13 = (**(code **)(*param_1 + 0x10))(param_1);
    FUN_7ff674131d20(1,L"source\\Daemon.cpp",0x1e3,
                     L"[%s], Starting, daemon: %s, version: %s, desc: %s",uVar13,uVar12,plVar2,uVar8
                    );
    lVar9 = DAT_7ff674220a18 + 0x2c8;
    lVar15 = DAT_7ff674220a18 + 0x29c;
    lVar1 = DAT_7ff674220a18 + 0x98;
    uVar8 = (**(code **)(*param_1 + 0x20))(param_1);
    uVar12 = (**(code **)(*param_1 + 0x10))(param_1);
    FUN_7ff674131d20(1,L"source\\Daemon.cpp",0x1e4,
                     L"[%s], Network Configuration, daemon: %s, hostname: %s, public: %s, internal: %s"
                     ,uVar12,uVar8,lVar1,lVar15,lVar9);
    cVar4 = (**(code **)(*param_1 + 0x50))(param_1);
    if (cVar4 == '\0') {
      uVar8 = (**(code **)(*param_1 + 0x20))(param_1);
      uVar12 = (**(code **)(*param_1 + 0x10))(param_1);
      pwVar16 = L"[%s], initialize error, daemon: %s";
      uVar13 = 0x1ee;
    }
    else {
      uVar5 = (*(code *)0x7ffddb7f8600)();
      *(undefined4 *)(param_1 + 6) = uVar5;
      lVar9 = (*(code *)0x7ffddb7f2b00)();
      param_1[7] = lVar9;
      *(undefined4 *)(param_1 + 8) = 0;
      iVar6 = (**(code **)(*param_1 + 0x28))(param_1);
      if (iVar6 != 0) {
        puVar14 = (undefined8 *)
                  (**(code **)(DAT_7ff674219118 + 0x18))
                            (&DAT_7ff674219118,0x78,L"source\\Daemon.cpp",0x1f9);
        if (puVar14 == (undefined8 *)0x0) {
          puVar14 = (undefined8 *)0x0;
        }
        else {
          *puVar14 = &DAT_7ff6741f6460;
          (*(code *)0x7ffddb837010)(puVar14 + 2,4000);
          puVar14[10] = 0;
          puVar14[0xb] = 0;
          puVar14[0xc] = 0;
          *(undefined1 *)(puVar14 + 0xe) = 0;
          *(undefined4 *)(puVar14 + 1) = 0;
          *(undefined4 *)(puVar14 + 7) = 0;
          puVar14[8] = 0;
          *(undefined4 *)(puVar14 + 9) = 0;
        }
        param_1[0xe3] = (longlong)puVar14;
        iVar6 = (**(code **)(*param_1 + 0x28))(param_1);
        iVar7 = (**(code **)(*param_1 + 0x30))(param_1);
        uVar5 = (**(code **)(*param_1 + 0x28))(param_1);
        FUN_7ff674149a00(param_1[0xe3],uVar5,iVar7 * (int)(1000 / (longlong)iVar6) + 1);
      }
      lVar9 = (**(code **)(DAT_7ff674219118 + 0x18))
                        (&DAT_7ff674219118,0x50,L"source\\Daemon.cpp",0x1fe);
      if (lVar9 == 0) {
        lVar9 = 0;
      }
      else {
        (*(code *)0x7ffddd1f9ee0)(lVar9);
        *(undefined8 *)(lVar9 + 0x28) = 0;
        *(undefined8 *)(lVar9 + 0x30) = 0;
        *(undefined4 *)(lVar9 + 0x38) = 0;
        *(undefined8 *)(lVar9 + 0x40) = 0;
        *(undefined4 *)(lVar9 + 0x48) = 1000;
        *(undefined4 *)(lVar9 + 0x4c) = 10000;
      }
      param_1[0xe4] = lVar9;
      lVar9 = FUN_7ff6741408f0(param_1[3]);
      if ((lVar9 != 0) && (cVar4 = (**(code **)(*param_1 + 0x58))(param_1), cVar4 != '\0')) {
        cVar4 = (**(code **)(*param_1 + 0x60))(param_1);
        if (cVar4 == '\0') {
          uVar8 = (**(code **)(*param_1 + 0x20))(param_1);
          uVar12 = (**(code **)(*param_1 + 0x10))(param_1);
          FUN_7ff674131d20(0,L"source\\Daemon.cpp",0x20a,L"[%s], onStart fail, daemon: %s",uVar12,
                           uVar8);
          FUN_7ff674131b30();
          return 0;
        }
        if (DAT_7ff67421fd40 != (longlong *)0x0) {
          (**(code **)(*DAT_7ff67421fd40 + 0x10))();
          if (DAT_7ff67421fd40 != (longlong *)0x0) {
            (**(code **)*DAT_7ff67421fd40)(DAT_7ff67421fd40,1);
          }
          (**(code **)(DAT_7ff674219118 + 0x38))
                    (&DAT_7ff674219118,DAT_7ff67421fd40,L"source\\Memory.cpp",0x55);
          DAT_7ff67421fd40 = (longlong *)0x0;
        }
        *(undefined4 *)(param_1 + 4) = 4;
        lVar15 = param_1[2];
        if (lVar15 != 0) {
          (*(code *)0x7ffddd12d780)(lVar15 + 0x30);
          *(undefined4 *)(lVar15 + 0x58) = 4;
          (*(code *)0x7ffddd12d880)(lVar15 + 0x30);
        }
        plVar3 = (longlong *)param_1[1];
        if (plVar3 != (longlong *)0x0) {
          (**(code **)(*plVar3 + 0x40))(plVar3,4);
        }
        lVar15 = (*(code *)0x7ffddb7f2b00)();
        uVar8 = (**(code **)(*param_1 + 0x20))(param_1);
        uVar12 = (**(code **)(*param_1 + 0x10))(param_1);
        FUN_7ff674131d20(1,L"source\\Daemon.cpp",0x212,
                         L"[%s], start, daemon: %s, version: %s, loading time: %I64d",uVar12,uVar8,
                         plVar2,lVar15 - lVar10);
        lVar10 = *(longlong *)param_1[1];
        uVar8 = (**(code **)(*param_1 + 0x20))(param_1);
        uVar12 = (**(code **)(*param_1 + 0x10))(param_1);
        (**(code **)(lVar10 + 0x48))
                  (param_1[1],1,L"[%s], start, daemon: %s, version: %s",uVar12,uVar8,plVar2);
        iVar6 = (**(code **)(*param_1 + 0x28))(param_1);
        if (iVar6 == 0) {
          FUN_7ff67413e7d0();
        }
        else {
          FUN_7ff67413e920(param_1,lVar9);
        }
        uVar8 = (**(code **)(*param_1 + 0x20))(param_1);
        uVar12 = (**(code **)(*param_1 + 0x10))(param_1);
        FUN_7ff674131d20(1,L"source\\Daemon.cpp",0x21a,L"[%s], stop, daemon: %s, version: %s",uVar12
                         ,uVar8,plVar2);
        lVar9 = *(longlong *)param_1[1];
        uVar8 = (**(code **)(*param_1 + 0x20))(param_1);
        uVar12 = (**(code **)(*param_1 + 0x10))(param_1);
        (**(code **)(lVar9 + 0x48))
                  (param_1[1],1,L"[%s], stopping, daemon: %s, version: %s",uVar12,uVar8,plVar2);
        *(undefined4 *)(param_1 + 4) = 2;
        lVar9 = param_1[2];
        if (lVar9 != 0) {
          (*(code *)0x7ffddd12d780)(lVar9 + 0x30);
          *(undefined4 *)(lVar9 + 0x58) = 2;
          (*(code *)0x7ffddd12d880)(lVar9 + 0x30);
        }
        plVar3 = (longlong *)param_1[1];
        if (plVar3 != (longlong *)0x0) {
          (**(code **)(*plVar3 + 0x40))(plVar3,2);
        }
        (**(code **)(*param_1 + 0x68))(param_1);
        FUN_7ff6741472c0(param_1[0xe4]);
        FUN_7ff674131b30();
        FUN_7ff674130f60(&DAT_7ff674220b50);
        FUN_7ff6741496a0(param_1[2]);
        FUN_7ff6741429d0(param_1[3],3000);
        if (param_1[3] != 0) {
          FUN_7ff674142730();
        }
        (**(code **)(DAT_7ff674219118 + 0x38))
                  (&DAT_7ff674219118,param_1[3],L"source\\Daemon.cpp",0x22b);
        param_1[3] = 0;
        puVar14 = (undefined8 *)param_1[2];
        if (puVar14 != (undefined8 *)0x0) {
          (**(code **)*puVar14)(puVar14,1);
        }
        (**(code **)(DAT_7ff674219118 + 0x38))
                  (&DAT_7ff674219118,param_1[2],L"source\\Daemon.cpp",0x22c);
        param_1[2] = 0;
        puVar14 = (undefined8 *)param_1[0xe3];
        if (puVar14 != (undefined8 *)0x0) {
          (**(code **)*puVar14)(puVar14,1);
        }
        (**(code **)(DAT_7ff674219118 + 0x38))
                  (&DAT_7ff674219118,param_1[0xe3],L"source\\Daemon.cpp",0x22d);
        param_1[0xe3] = 0;
        lVar9 = param_1[0xe4];
        if (lVar9 != 0) {
          (*(code *)0x7ffddd12d780)(lVar9);
          uVar8 = *(undefined8 *)(lVar9 + 0x28);
          *(undefined8 *)(lVar9 + 0x28) = 0;
          *(undefined8 *)(lVar9 + 0x30) = 0;
          *(undefined4 *)(lVar9 + 0x38) = 0;
          (*(code *)0x7ffddd12d880)(lVar9);
          FUN_7ff674147300(uVar8);
          (*(code *)0x7ffddd1f45b0)(lVar9);
        }
        (**(code **)(DAT_7ff674219118 + 0x38))
                  (&DAT_7ff674219118,param_1[0xe4],L"source\\Daemon.cpp",0x22e);
        param_1[0xe4] = 0;
        *(undefined4 *)(param_1 + 4) = 1;
        lVar9 = param_1[2];
        if (lVar9 != 0) {
          (*(code *)0x7ffddd12d780)(lVar9 + 0x30);
          *(undefined4 *)(lVar9 + 0x58) = 1;
          (*(code *)0x7ffddd12d880)(lVar9 + 0x30);
        }
        plVar3 = (longlong *)param_1[1];
        if (plVar3 != (longlong *)0x0) {
          (**(code **)(*plVar3 + 0x40))(plVar3,1);
        }
        lVar9 = *(longlong *)param_1[1];
        uVar8 = (**(code **)(*param_1 + 0x20))(param_1);
        uVar12 = (**(code **)(*param_1 + 0x10))(param_1);
        (**(code **)(lVar9 + 0x48))
                  (param_1[1],1,L"[%s], stopped, daemon: %s, version: %s",uVar12,uVar8,plVar2);
        (**(code **)(*(longlong *)param_1[1] + 0x38))();
        return 1;
      }
      uVar8 = (**(code **)(*param_1 + 0x20))(param_1);
      uVar12 = (**(code **)(*param_1 + 0x10))(param_1);
      pwVar16 = L"[%s], network initialize error, daemon: %s";
      uVar13 = 0x203;
    }
    FUN_7ff674131d20(0,L"source\\Daemon.cpp",uVar13,pwVar16,uVar12,uVar8);
    lVar9 = DAT_7ff6742208b8;
    if (DAT_7ff6742208b8 != 0) {
      if ((*(char *)(DAT_7ff6742208b8 + 0x30) != '\0') &&
         (*(undefined1 *)(DAT_7ff6742208b8 + 0x31) = 1, *(longlong *)(lVar9 + 0x38) != 0)) {
        (*(code *)0x7ffddb8370b0)();
        lVar9 = DAT_7ff6742208b8;
      }
      *(undefined1 *)(lVar9 + 0x30) = 0;
    }
  }
  return 0;
}



// ===== sub_BFFC0  CreateIoCompletionPort  size=310 =====

undefined4 CreateIoCompletionPort(undefined4 param_1)

{
  char cVar1;
  undefined4 uVar2;
  longlong lVar3;
  
  if (DAT_7ff674220a28 == 0) {
    FUN_7ff674131d20(0,L"source\\Network.cpp",0x50,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\Network.cpp",0x50,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\Network.cpp",0x50,&DAT_7ff674178378);
  }
  FUN_7ff674140bb0();
  DAT_7ff6742208a4 = 1;
  lVar3 = (*(code *)0x7ffddb81fc00)(0xffffffffffffffff,0,0,0);
  *(longlong *)(DAT_7ff674220a28 + 0xd8) = lVar3;
  if ((lVar3 == 0) || (lVar3 == -1)) {
    uVar2 = (*(code *)0x7ffddb7f8640)();
    FUN_7ff674131df0(L"source\\Network.cpp",0x59,uVar2,L"CreateIoCompletionPort");
    return 0;
  }
  cVar1 = FUN_7ff674140a70(param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"source\\Network.cpp",0x60,L"Worker Thread Initialize Error");
    return 0;
  }
  if (DAT_7ff674220b10 < 1) {
    DAT_7ff674220b10 = 4000;
    FUN_7ff67414d160();
    return 1;
  }
  FUN_7ff674131d20(0,L"source\\Network.cpp",0x67,L"Crypt Module initialized failed(%d)",4);
  return 0;
}



// ===== sub_C03F0  Network_OpenPort  size=628 =====

ulonglong Network_OpenPort(int param_1,undefined2 param_2,undefined8 param_3,undefined8 param_4,
                          char param_5,undefined1 param_6)

{
  int *piVar1;
  char cVar2;
  longlong lVar3;
  ulonglong uVar4;
  longlong lVar5;
  uint uVar6;
  undefined8 uVar7;
  longlong lVar8;
  longlong lVar9;
  
  uVar7 = 0xfffffffffffffffe;
  if (param_1 == 0) {
    FUN_7ff674131d20(0,L"source\\Network.cpp",0xaa,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\Network.cpp",0xaa,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\Network.cpp",0xaa,&DAT_7ff674178378);
  }
  if (*(longlong *)(DAT_7ff674220a28 + (ulonglong)(param_1 - 1) * 2 + 4) != 0) {
    FUN_7ff674131d20(0,L"source\\Network.cpp",0xb1,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\Network.cpp",0xb1,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\Network.cpp",0xb1,&DAT_7ff674178378);
  }
  uVar6 = *DAT_7ff674220a28 * 2 + 1;
  if (uVar6 < 0x10) {
    uVar6 = 0x10;
  }
  lVar3 = (**(code **)(DAT_7ff674219118 + 0x18))(&DAT_7ff674219118,0x80,L"source\\Network.cpp",0xb8)
  ;
  lVar9 = lVar3;
  if (lVar3 == 0) {
    lVar5 = 0;
  }
  else {
    lVar8 = lVar3;
    (*(code *)0x7ffddd1f9ee0)(lVar3 + 0x28);
    *(undefined8 *)(lVar3 + 8) = 0;
    *(undefined8 *)(lVar3 + 0x60) = 0;
    *(undefined8 *)(lVar3 + 0x50) = 0;
    *(undefined8 *)(lVar3 + 0x58) = 0;
    *(undefined8 *)(lVar3 + 0x70) = 0;
    *(undefined8 *)(lVar3 + 0x78) = 0;
    *(undefined8 *)(lVar3 + 0x68) = 0;
    FUN_7ff674145500(lVar3);
    lVar5 = lVar3;
    lVar3 = lVar8;
  }
  cVar2 = FUN_7ff674145300(lVar5,param_1,param_2,uVar6,param_6,
                           *(undefined8 *)(DAT_7ff674220a28 + 0x36),param_3,param_4,uVar7,lVar3,
                           lVar9);
  if (cVar2 == '\0') {
    if (lVar5 != 0) {
      FUN_7ff674145500(lVar5);
      (*(code *)0x7ffddd1f45b0)(lVar5 + 0x28);
    }
    uVar7 = 0xbc;
LAB_7ff6741405b3:
    uVar4 = (**(code **)(DAT_7ff674219118 + 0x38))
                      (&DAT_7ff674219118,lVar5,L"source\\Network.cpp",uVar7);
    uVar4 = uVar4 & 0xffffffffffffff00;
  }
  else {
    if (*(short *)(lVar5 + 4) != 0) {
      if (*(longlong *)(lVar5 + 0x60) == 0) {
        FUN_7ff674131d20(0,L"source\\Port.cpp",0x14a,L"Initialize first!");
        FUN_7ff674145a00(lVar5);
        FUN_7ff674145500(lVar5);
        (*(code *)0x7ffddd1f45b0)(lVar5 + 0x28);
        uVar7 = 0xc2;
        goto LAB_7ff6741405b3;
      }
      *(undefined1 *)(lVar5 + 0x10) = 1;
    }
    *(undefined1 *)(lVar5 + 0x11) = 1;
    if (param_5 == '\0') {
      *(undefined1 *)(lVar5 + 0x10) = 0;
    }
    piVar1 = DAT_7ff674220a28;
    *(longlong *)(DAT_7ff674220a28 + (ulonglong)(param_1 - 1) * 2 + 4) = lVar5;
    uVar4 = CONCAT71((int7)((ulonglong)piVar1 >> 8),1);
  }
  return uVar4;
}



// ===== sub_C0670  Network_ReopenPort  size=197 =====

ulonglong Network_ReopenPort(int param_1)

{
  longlong lVar1;
  ulonglong uVar2;
  
  if ((0x17 < param_1 - 1U) ||
     (*(longlong *)(DAT_7ff674220a28 + 0x10 + (ulonglong)(param_1 - 1) * 8) == 0)) {
    FUN_7ff674131d20(0,L"source\\Network.cpp",0xd1,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\Network.cpp",0xd1,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\Network.cpp",0xd1,&DAT_7ff674178378);
  }
  lVar1 = *(longlong *)(DAT_7ff674220a28 + 0x10 + (ulonglong)(param_1 - 1) * 8);
  if (*(short *)(lVar1 + 4) != 0) {
    if (*(longlong *)(lVar1 + 0x60) == 0) {
      FUN_7ff674131d20(0,L"source\\Port.cpp",0x14a,L"Initialize first!");
      uVar2 = FUN_7ff674145a00(lVar1);
      return uVar2 & 0xffffffffffffff00;
    }
    *(undefined1 *)(lVar1 + 0x10) = 1;
  }
  *(undefined1 *)(lVar1 + 0x11) = 1;
  return 1;
}



// ===== sub_C2080  Config_LoadXml  size=966 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

longlong Config_LoadXml(undefined8 param_1)

{
  longlong *plVar1;
  longlong lVar2;
  char cVar3;
  int iVar4;
  longlong lVar5;
  code *pcVar6;
  code *pcVar7;
  code *pcVar8;
  undefined8 uVar9;
  undefined8 *puVar10;
  longlong *plVar11;
  longlong lVar12;
  undefined1 auStack_698 [32];
  undefined *local_678;
  undefined8 local_670;
  wchar_t *local_668;
  undefined1 local_658 [1568];
  ulonglong local_38;
  
  lVar5 = DAT_7ff674220a18;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_698;
  iVar4 = (*(code *)0x7ffddc88da00)(L"cached.config.xml");
  if ((iVar4 == 0) || (*(short *)(lVar5 + 0x2f0) == 0)) {
    FUN_7ff674142700(local_658,L"cached.config.xml");
  }
  else {
    FUN_7ff674142700(local_658,L"%s\\%s",lVar5 + 0x2f0,L"cached.config.xml");
  }
  plVar1 = *(longlong **)(DAT_7ff674220a18 + 8);
  lVar5 = (*(code *)0x7ffddb81f870)(L"XmlReader_sv64.dll");
  if (lVar5 == 0) {
    if (plVar1 != (longlong *)0x0) {
      (**(code **)(*plVar1 + 0x48))
                (plVar1,0,L"[config], cannot load xml reader library, file: %s",
                 L"XmlReader_sv64.dll");
      (*(code *)0x7ffddb811a30)(5000);
    }
  }
  else {
    pcVar6 = (code *)(*(code *)0x7ffddb813d20)(lVar5,"GetInterfaceVersion");
    pcVar7 = (code *)(*(code *)0x7ffddb813d20)(lVar5,"CreateXmlReader");
    pcVar8 = (code *)(*(code *)0x7ffddb813d20)(lVar5,"DestroyXmlReader");
    uVar9 = (*pcVar6)();
    iVar4 = (*(code *)0x7614bcfc)(&DAT_7ff67417abe0,uVar9);
    if (iVar4 == 0) {
      puVar10 = (undefined8 *)(*pcVar7)();
      if (puVar10 == (undefined8 *)0x0) {
        if (plVar1 != (longlong *)0x0) {
          (**(code **)(*plVar1 + 0x48))
                    (plVar1,0,L"[config], cannot load xml reader library, file: %s",
                     L"XmlReader_sv64.dll");
          (*(code *)0x7ffddb811a30)(5000);
        }
        (*(code *)0x7ffddb81c6d0)(lVar5);
      }
      else {
        cVar3 = (**(code **)*puVar10)(puVar10,0,0,0);
        if (cVar3 == '\0') {
          if (plVar1 != (longlong *)0x0) {
            (**(code **)(*plVar1 + 0x48))
                      (plVar1,0,L"[config], xml reader library initialize failed.");
            (*(code *)0x7ffddb811a30)(5000);
          }
          (*pcVar8)(puVar10);
          (*(code *)0x7ffddb81c6d0)(lVar5);
        }
        else {
          pcVar6 = (code *)(*(code *)0x7ffddb813d20)(lVar5,"CreateXmlConfigReader");
          pcVar7 = (code *)(*(code *)0x7ffddb813d20)(lVar5,"DestroyXmlConfigReader");
          plVar11 = (longlong *)(*pcVar6)(puVar10);
          (*(code *)0x7ffddb813d20)(lVar5,"EncodeToConfigPacket");
          (*(code *)0x7ffddb813d20)(lVar5,"DecodeFromConfigPacket");
          if (plVar11 == (longlong *)0x0) {
            if (plVar1 != (longlong *)0x0) {
              (**(code **)(*plVar1 + 0x48))
                        (plVar1,0,L"[config], cannot create xml config, file: %s",
                         L"XmlReader_sv64.dll");
              (*(code *)0x7ffddb811a30)(5000);
            }
            plVar11 = (longlong *)0x0;
          }
          else {
            local_678 = (undefined *)0x58;
            cVar3 = (**(code **)(*plVar11 + 8))
                              (plVar11,&DAT_7ff674219be0,0x18,Config_VisitDefinitions);
            if (cVar3 != '\0') {
              lVar12 = (**(code **)(*plVar11 + 0x28))(plVar11,local_658,param_1,0);
              if ((lVar12 == 0) && (plVar1 != (longlong *)0x0)) {
                lVar2 = *plVar1;
                local_678 = (undefined *)(**(code **)(*plVar11 + 0x30))(plVar11);
                (**(code **)(lVar2 + 0x48))
                          (plVar1,0,L"[config], cannot load config, file: %s, error: %s",local_658);
                (*(code *)0x7ffddb811a30)(5000);
              }
              (*pcVar7)(plVar11);
              (*pcVar8)(puVar10);
              (*(code *)0x7ffddb81c6d0)(lVar5);
              return lVar12;
            }
            if (plVar1 != (longlong *)0x0) {
              lVar12 = *plVar1;
              local_678 = (undefined *)(**(code **)(*plVar11 + 0x30))(plVar11);
              (**(code **)(lVar12 + 0x48))
                        (plVar1,0,
                         L"[config], xml config library initialize failed, file: %s, error: %s",
                         local_658);
              (*(code *)0x7ffddb811a30)(5000);
            }
          }
          (*pcVar7)(plVar11);
          (*pcVar8)(puVar10);
          (*(code *)0x7ffddb81c6d0)(lVar5);
        }
      }
    }
    else {
      if (plVar1 != (longlong *)0x0) {
        lVar12 = *plVar1;
        local_670 = (*pcVar6)();
        local_668 = L"0.0.210.359";
        local_678 = &DAT_7ff67417abe0;
        (**(code **)(lVar12 + 0x48))
                  (plVar1,0,
                   L"[config], xml reader check version failed, file: %s, required: %s, loaded: %s, platform binary:%d"
                   ,L"XmlReader_sv64.dll");
        (*(code *)0x7ffddb811a30)(5000);
      }
      (*(code *)0x7ffddb81c6d0)(lVar5);
    }
  }
  return 0;
}



// ===== sub_C2450  Config_VisitDefinitions  size=30 =====

void Config_VisitDefinitions(undefined8 param_1)

{
                    /* WARNING: Could not recover jumptable at 0x7ff67414246a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_7ff67421fd48 + 0x18))(DAT_7ff67421fd48,param_1,L"source\\DaemonConfig.cpp",0x6e)
  ;
  return;
}



// ===== sub_C6360  CreateIoCompletionPort  size=338 =====

undefined8
CreateIoCompletionPort
          (longlong param_1,undefined8 param_2,longlong param_3,int param_4,short param_5)

{
  undefined4 uVar1;
  longlong lVar2;
  undefined8 uVar3;
  undefined8 in_stack_ffffffffffffffd8;
  
  uVar1 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  if (*(longlong *)(param_1 + 8) != -1) {
    FUN_7ff674131d20(0,L"source\\Connection.cpp",0x2e,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\Connection.cpp",0x2e,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\Connection.cpp",0x2e,&DAT_7ff674178378);
  }
  if (((param_3 == -1) || (param_4 == 0)) || (uVar3 = 0, param_5 == 0)) {
    FUN_7ff674131110(L"source\\Connection.cpp",0x32,
                     L"[connection], Accept failed, invalid parameter SOCKET:0x%I64x, ipaddress:%d, port:%d"
                     ,param_3,CONCAT44(uVar1,param_4),param_5);
    FUN_7ff674131d20(0,L"source\\Connection.cpp",0x32,
                     L"[connection], Accept failed, invalid parameter SOCKET:0x%I64x, ipaddress:%d, port:%d"
                     ,param_3,param_4,param_5);
  }
  else {
    if (DAT_7ff674220a28 != 0) {
      uVar3 = *(undefined8 *)(DAT_7ff674220a28 + 0xd8);
    }
    lVar2 = (*(code *)0x7ffddb81fc00)(param_3,uVar3,param_2,0);
    if (lVar2 != 0) {
      *(longlong *)(param_1 + 8) = param_3;
      *(int *)(param_1 + 0x10) = param_4;
      *(short *)(param_1 + 0x14) = param_5;
      return 1;
    }
    uVar1 = (*(code *)0x7ffddb7f8640)();
    FUN_7ff674131df0(L"source\\Connection.cpp",0x39,uVar1,L"CreateIoCompletionPort");
  }
  return 0;
}



// ===== sub_C64C0  CreateIoCompletionPort  size=481 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 CreateIoCompletionPort(longlong param_1,longlong param_2,undefined1 param_3)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  longlong lVar4;
  longlong lVar5;
  undefined8 uVar6;
  undefined1 auStack_78 [32];
  undefined8 local_58;
  undefined8 local_50;
  longlong local_48;
  undefined4 local_38 [2];
  undefined8 local_30;
  undefined8 local_28;
  ulonglong local_20;
  
  local_20 = DAT_7ff674217020 ^ (ulonglong)auStack_78;
  if (*(longlong *)(param_1 + 8) != -1) {
    FUN_7ff674131d20(0,L"source\\Connection.cpp",0x67,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\Connection.cpp",0x67,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\Connection.cpp",0x67,&DAT_7ff674178378);
  }
  if (*(longlong *)(param_2 + 0x30) == -1) {
    lVar4 = FUN_7ff674146870(param_3);
    if (lVar4 != -1) {
      if (DAT_7ff674220a28 == 0) {
        uVar6 = 0;
      }
      else {
        uVar6 = *(undefined8 *)(DAT_7ff674220a28 + 0xd8);
      }
      lVar5 = (*(code *)0x7ffddb81fc00)(lVar4,uVar6,*(undefined8 *)(param_2 + 0x28),0);
      if (lVar5 != 0) {
        *(longlong *)(param_2 + 0x30) = lVar4;
        goto LAB_7ff6741465ad;
      }
      uVar2 = (*(code *)0x7ffddb7f8640)();
      FUN_7ff674131df0(L"source\\Connection.cpp",0x7a,uVar2,L"CreateIoCompletionPort");
      (*(code *)0x7ffddbec0cf0)(lVar4);
    }
    uVar6 = 0;
  }
  else {
LAB_7ff6741465ad:
    local_50 = 0;
    local_58 = (ulonglong)local_58._4_4_ << 0x20;
    local_48 = param_2;
    iVar3 = (*DAT_7ff674220a50)(*(undefined8 *)(param_2 + 0x30),param_2 + 0x38,0x10);
    if ((iVar3 == 0) && (iVar3 = (*(code *)0x7ffddbed8690)(), iVar3 != 0x3e5)) {
      FUN_7ff674131df0(L"source\\Connection.cpp",0x8a,iVar3,L"ConnectEx()");
      (*(code *)0x7ffddbec0cf0)(*(undefined8 *)(param_2 + 0x30));
      *(undefined8 *)(param_2 + 0x30) = 0xffffffffffffffff;
      return 0;
    }
    local_38[0] = 0x10;
    local_30 = 0;
    local_28 = 0;
    iVar3 = (*(code *)0x7ffddbec25f0)(*(undefined8 *)(param_2 + 0x30),&local_30,local_38);
    if (iVar3 != -1) {
      uVar1 = (*(code *)0x7ffddbed6030)(local_30._2_2_);
      local_50 = FUN_7ff674140860(local_30._4_4_);
      local_48 = CONCAT44(local_48._4_4_,(uint)uVar1);
      local_58 = param_1;
      FUN_7ff674131d20(1,L"source\\Connection.cpp",0x97,
                       L"[session], test, reconnect, this:%p, addr:(%s:%d)");
    }
    uVar6 = 1;
  }
  return uVar6;
}



// ===== sub_CADA0  Service_Install  size=389 =====

void Service_Install(void)

{
  char cVar1;
  int iVar2;
  undefined8 uVar3;
  longlong *plVar4;
  longlong lVar5;
  wchar_t *pwVar6;
  int iVar7;
  longlong *plVar8;
  int local_res18 [2];
  
  local_res18[0] = 0;
  uVar3 = (*(code *)0x7ffddb820fb0)();
  plVar4 = (longlong *)(*(code *)0x7ffddb04f580)(uVar3,local_res18);
  if (plVar4 != (longlong *)0x0) {
    iVar7 = 1;
    if (1 < local_res18[0]) {
      plVar8 = plVar4;
      do {
        plVar8 = plVar8 + 1;
        iVar2 = (*(code *)0x7614c470)(*plVar8,L"--conf",6);
        if (iVar2 == 0) {
          FUN_7ff67413eb80(DAT_7ff674220a18 + 0x5e,*plVar8 + 0xe);
        }
        iVar7 = iVar7 + 1;
      } while (iVar7 < local_res18[0]);
    }
    (*(code *)0x7ffddb814c80)(plVar4);
  }
  plVar4 = DAT_7ff674220178;
  uVar3 = (**(code **)(*DAT_7ff674220a18 + 8))();
  lVar5 = (*(code *)0x7ffddcbca410)(uVar3,FUN_7ff67414ac00);
  plVar4[0x1c] = lVar5;
  if (lVar5 == 0) {
    FUN_7ff67414b110(1,L"RegisterServiceCtrlHandler failed");
    return;
  }
  *(undefined4 *)(plVar4 + 0x1a) = 0;
  *(int *)((longlong)plVar4 + 0xd4) = *(int *)((longlong)plVar4 + 0xbc);
  *(undefined4 *)((longlong)plVar4 + 0xc4) = 2;
  *(undefined4 *)(plVar4 + 0x18) = 0x10;
  plVar4[0x19] = 1;
  *(undefined4 *)(plVar4 + 0x1b) = 0;
  *(int *)((longlong)plVar4 + 0xbc) = *(int *)((longlong)plVar4 + 0xbc) + 1;
  iVar7 = (*(code *)0x7ffddcbc2540)(lVar5);
  if (iVar7 == 0) {
    FUN_7ff67414b110(1,L"SetServiceStatus failed");
    pwVar6 = L"reportStatusToSCManager(SERVICE_START_PENDING) failed";
  }
  else {
    cVar1 = Daemon_Start(DAT_7ff674220a18);
    if (cVar1 != '\0') {
      return;
    }
    pwVar6 = L"Daemon Start failed";
  }
  FUN_7ff67414b110(1,pwVar6);
  (**(code **)(*plVar4 + 0x38))(plVar4);
  return;
}



// ===== sub_CB240  Service_BuildCommandLine  size=640 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong Service_BuildCommandLine(longlong param_1,undefined8 param_2)

{
  short sVar1;
  longlong *plVar2;
  int iVar3;
  ulonglong uVar4;
  longlong lVar5;
  undefined8 uVar6;
  longlong lVar7;
  short *psVar8;
  undefined1 auStack_cd8 [32];
  undefined4 local_cb8;
  undefined4 local_cb0;
  undefined4 local_ca8;
  short *local_ca0;
  undefined8 local_c98;
  undefined8 local_c90;
  undefined *local_c88;
  undefined8 local_c80;
  undefined8 local_c78;
  undefined1 local_c68 [528];
  undefined1 local_a58 [528];
  undefined1 local_848 [512];
  short local_648;
  undefined1 local_646 [1566];
  ulonglong local_28;
  
  plVar2 = DAT_7ff674220a18;
  uVar4 = DAT_7ff674217020 ^ (ulonglong)auStack_cd8;
  if (DAT_7ff674220a18 != (longlong *)0x0) {
    local_28 = uVar4;
    lVar5 = (**(code **)(*DAT_7ff674220a18 + 8))(DAT_7ff674220a18);
    uVar4 = 0;
    if (lVar5 != 0) {
      lVar5 = (**(code **)(*plVar2 + 0x20))(plVar2);
      uVar4 = 0;
      if (lVar5 != 0) {
        uVar6 = (**(code **)(*plVar2 + 8))(plVar2);
        (*(code *)0x761269a8)(local_a58,0x104,uVar6);
        uVar6 = (**(code **)(*plVar2 + 0x20))(plVar2);
        (*(code *)0x761269a8)(local_c68,0x104,uVar6);
        if (param_1 != 0) {
          (*(code *)0x761268b4)(local_a58,0x104,param_1);
          (*(code *)0x761268b4)(local_c68,0x104,param_1);
        }
        local_648 = 0x22;
        iVar3 = (*(code *)0x7ffddb81c630)(0,local_646,0x30c);
        if (iVar3 != 0) {
          uVar4 = 0xffffffffffffffff;
          psVar8 = &local_648;
          do {
            if (uVar4 == 0) break;
            uVar4 = uVar4 - 1;
            sVar1 = *psVar8;
            psVar8 = psVar8 + 1;
          } while (sVar1 != 0);
          lVar5 = ~uVar4 - 1;
          *(undefined2 *)(local_848 + lVar5 * 2 + 0x200) = 0x22;
          (*(code *)0x76122070)(local_646 + lVar5 * 2,0x30b - lVar5,L" \"--conf=%s\"",param_2);
          lVar5 = (*(code *)0x7ffddcbc1850)(0,0,0xf003f);
          if (lVar5 == 0) {
            uVar6 = FUN_7ff67414b060(local_848);
            (*(code *)0x76125454)(L"OpenSCManager failed - %s\n",uVar6);
            return 0;
          }
          local_c78 = 0;
          local_c80 = 0;
          local_c88 = &DAT_7ff6741f680c;
          local_c90 = 0;
          local_c98 = 0;
          local_ca0 = &local_648;
          local_ca8 = 1;
          local_cb0 = 3;
          local_cb8 = 0x10;
          lVar7 = (*(code *)0x7ffddcbc8490)(lVar5,local_a58,local_c68,0xf01ff);
          if (lVar7 == 0) {
            uVar6 = FUN_7ff67414b060(local_848);
            (*(code *)0x76125454)(L"CreateService failed - %s\n",uVar6);
            (*(code *)0x7ffddcbc1040)(lVar5);
            return 0;
          }
          (*(code *)0x76125454)(L"[%s] was registered.\n",local_c68);
          (*(code *)0x7ffddcbc1040)(lVar7);
          (*(code *)0x7ffddcbc1040)(lVar5);
          return 1;
        }
        uVar6 = FUN_7ff67414b060(local_848);
        uVar4 = (*(code *)0x76125454)(L"Unable to register [%s] - %s\n",local_c68,uVar6);
      }
    }
  }
  return uVar4 & 0xffffffffffffff00;
}



// ===== sub_CBBC0  CreateIoCompletionPort__  size=664 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8
CreateIoCompletionPort__(longlong param_1,longlong param_2,undefined8 param_3,undefined2 param_4)

{
  char cVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  int iVar4;
  longlong lVar5;
  undefined8 uVar6;
  int iVar7;
  int *piVar8;
  wchar_t *pwVar9;
  undefined1 auStack_88 [32];
  undefined4 local_68;
  undefined4 local_60;
  undefined4 local_58 [2];
  undefined8 local_50;
  undefined8 local_48;
  ulonglong local_40;
  
  local_40 = DAT_7ff674217020 ^ (ulonglong)auStack_88;
  if (*(longlong *)(param_1 + 0x20) != -1) {
    FUN_7ff674131d20(0,L"source\\Listener.cpp",0x22,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\Listener.cpp",0x22,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\Listener.cpp",0x22,&DAT_7ff674178378);
  }
  iVar7 = 0;
  local_60 = 1;
  local_68 = 0;
  lVar5 = (*(code *)0x7ffddbeb7cd0)(2,1,6,0);
  if (lVar5 == -1) {
    uVar3 = (*(code *)0x7ffddbed8690)();
    FUN_7ff674131df0(L"source\\Listener.cpp",0x29,uVar3,L"WSASocket()");
    return 0;
  }
  local_50 = 2;
  local_48 = 0;
  uVar2 = (*(code *)0x7ffddbed6030)(param_4);
  local_50._0_4_ = CONCAT22(uVar2,(undefined2)local_50);
  iVar4 = (*(code *)0x7ffddbec2800)(lVar5,&local_50,0x10);
  if (iVar4 == -1) {
    uVar3 = (*(code *)0x7ffddbed8690)();
    pwVar9 = L"bind()";
    uVar6 = 0x34;
LAB_7ff67414bce1:
    FUN_7ff674131df0(L"source\\Listener.cpp",uVar6,uVar3,pwVar9);
    (*(code *)0x7ffddbec0cf0)(lVar5);
    return 0;
  }
  if (*(char *)(param_2 + 0x12) == '\0') {
    local_58[0] = 1;
    local_68 = 4;
    iVar4 = (*(code *)0x7ffddbec2f60)(lVar5,6,1,local_58);
    if (iVar4 == -1) {
      uVar3 = (*(code *)0x7ffddbed8690)();
      pwVar9 = L"setsockopt(), TCP_NODELAY, TRUE";
      uVar6 = 0x3e;
      goto LAB_7ff67414bce1;
    }
  }
  *(longlong *)(param_1 + 0x20) = lVar5;
  *(longlong *)(param_1 + 0x18) = param_2;
  FUN_7ff674081130(param_1,L"source\\Listener.cpp",0x47);
  lVar5 = (*(code *)0x7ffddb81fc00)(*(undefined8 *)(param_1 + 0x20),param_3,param_1,0);
  if (lVar5 == 0) {
    uVar3 = (*(code *)0x7ffddb7f8640)();
    pwVar9 = L"CreateIoCompletionPort()";
    uVar6 = 0x4b;
  }
  else {
    iVar4 = (*(code *)0x7ffddbedb800)(*(undefined8 *)(param_1 + 0x20),0x80);
    if (iVar4 != -1) {
      piVar8 = (int *)(param_1 + 0x50);
      while( true ) {
        FUN_7ff67415857c((longlong)iVar7 * 200 + 0x28 + param_1,0,200);
        piVar8[-2] = 2;
        *piVar8 = iVar7;
        piVar8[2] = -1;
        piVar8[3] = -1;
        piVar8[0x25] = 0x20;
        piVar8[0x26] = 0x20;
        cVar1 = FUN_7ff67414bfe0(param_1);
        if (cVar1 == '\0') break;
        iVar7 = iVar7 + 1;
        piVar8 = piVar8 + 0x32;
        if (0x7f < iVar7) {
          return 1;
        }
      }
      goto LAB_7ff67414bd99;
    }
    uVar3 = (*(code *)0x7ffddbed8690)();
    pwVar9 = L"bind()";
    uVar6 = 0x52;
  }
  FUN_7ff674131df0(L"source\\Listener.cpp",uVar6,uVar3,pwVar9);
LAB_7ff67414bd99:
  FUN_7ff67414be60(param_1);
  return 0;
}



// ===== sub_D7D70  __tmainCRTStartup  size=339 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __tmainCRTStartup
   
   Library: Visual Studio 2010 Release */

ulonglong __tmainCRTStartup(void)

{
  void *pvVar1;
  bool bVar2;
  int iVar3;
  BOOL BVar4;
  void *pvVar5;
  ulonglong uVar6;
  bool bVar7;
  
  pvVar1 = StackBase;
  bVar2 = false;
  while( true ) {
    pvVar5 = (void *)0x0;
    LOCK();
    bVar7 = DAT_7ff674220d88 == (void *)0x0;
    if (bVar7) {
      DAT_7ff674220d88 = pvVar1;
    }
    else {
      pvVar5 = DAT_7ff674220d88;
    }
    UNLOCK();
    if (bVar7) goto LAB_7ff674157db6;
    if (pvVar5 == pvVar1) break;
    (*(code *)0x7ffddb811a30)(1000);
  }
  bVar2 = true;
LAB_7ff674157db6:
  if (DAT_7ff674220d84 == 1) {
    FUN_7ff6741582bc(0x1f);
  }
  else if (DAT_7ff674220d84 == 0) {
    DAT_7ff674220d84 = 1;
    iVar3 = FUN_7ff674158408(&DAT_7ff67415c708,&DAT_7ff67415c720);
    if (iVar3 != 0) {
      return 0xff;
    }
  }
  else {
    DAT_7ff67421f7a4 = 1;
  }
  if (DAT_7ff674220d84 == 1) {
    FUN_7ff674158402(&DAT_7ff67415c6c8,&DAT_7ff67415c700);
    DAT_7ff674220d84 = 2;
  }
  if (!bVar2) {
    LOCK();
    DAT_7ff674220d88 = (void *)0x0;
    UNLOCK();
  }
  if ((DAT_7ff674220da0 != (code *)0x0) &&
     (BVar4 = _IsNonwritableInCurrentImage((PBYTE)&DAT_7ff674220da0), BVar4 != 0)) {
    (*DAT_7ff674220da0)(0,2);
  }
  _DAT_761a73f0 = DAT_7ff67421f788;
  uVar6 = main(DAT_7ff67421f780,DAT_7ff67421f790,DAT_7ff67421f788);
  DAT_7ff67421f7a0 = (uint)uVar6;
  if (DAT_7ff67421f784 == 0) {
    uVar6 = (*(code *)0x76110d20)(uVar6 & 0xffffffff);
  }
  if (DAT_7ff67421f7a4 == 0) {
    (*(code *)0x76110d44)();
    uVar6 = (ulonglong)DAT_7ff67421f7a0;
  }
  return uVar6;
}



// ===== sub_D9BB0  PcCache_cpp  size=37 =====

void PcCache_cpp(undefined8 param_1,longlong param_2)

{
  FUN_7ff6740810d0(*(undefined8 *)(param_2 + 0x68),L"PcCache.cpp",0x368);
  return;
}



// ===== sub_D9C20  PcCache_cpp  size=37 =====

void PcCache_cpp(undefined8 param_1,longlong param_2)

{
  FUN_7ff6740810d0(*(undefined8 *)(param_2 + 0x68),L"PcCache.cpp",0x36d);
  return;
}



// ===== sub_D9C50  PcCache_cpp  size=37 =====

void PcCache_cpp(undefined8 param_1,longlong param_2)

{
  FUN_7ff6740810d0(*(undefined8 *)(param_2 + 0x68),L"PcCache.cpp",0x36e);
  return;
}



// ===== sub_D9CF0  PcCache_cpp  size=37 =====

void PcCache_cpp(undefined8 param_1,longlong param_2)

{
  FUN_7ff6740810d0(*(undefined8 *)(param_2 + 0x68),L"PcCache.cpp",0x382);
  return;
}



// ===== sub_D9D40  PcCache_cpp  size=37 =====

void PcCache_cpp(undefined8 param_1,longlong param_2)

{
  FUN_7ff6740810d0(*(undefined8 *)(param_2 + 0x68),L"PcCache.cpp",0x38a);
  return;
}



// ===== sub_D9E70  PcCache_cpp  size=37 =====

void PcCache_cpp(undefined8 param_1,longlong param_2)

{
  FUN_7ff6740810d0(*(undefined8 *)(param_2 + 0x48),L"PcCache.cpp",0x139);
  return;
}



// ===== sub_DA550  CacheDaemon_cpp  size=37 =====

void CacheDaemon_cpp(undefined8 param_1,longlong param_2)

{
  FUN_7ff6740810d0(*(undefined8 *)(param_2 + 0x48),L"CacheDaemon.cpp",0x13f);
  return;
}


