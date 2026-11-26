// #### module: handler   (114 functions) ####

// ===== sub_4C530  HandleCacheGame_HelloReq  size=1384 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_HelloReq(longlong param_1,undefined8 param_2)

{
  ushort uVar1;
  ushort uVar2;
  char cVar3;
  short sVar4;
  int iVar5;
  longlong lVar6;
  short sVar7;
  ushort *puVar8;
  undefined1 auStack_1f8 [32];
  wchar_t *local_1d8;
  wchar_t *local_1d0;
  ushort *local_1c8;
  ushort *local_1c0;
  undefined8 local_1b8;
  uint local_1b0;
  ushort *local_1a8;
  short local_198 [2];
  ushort local_194 [2];
  short local_190 [2];
  int local_18c;
  undefined2 local_188 [4];
  undefined8 local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 local_158;
  undefined *local_148;
  undefined8 local_140;
  undefined8 local_138;
  undefined4 local_10c;
  undefined4 local_a8;
  ushort local_98;
  undefined1 local_96 [94];
  ulonglong local_38;
  
  local_158 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_1f8;
  local_1d0 = L"HandleCacheGame_HelloReq";
  local_1d8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x33,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_188[0] = 0;
  local_190[0] = 0;
  local_198[0] = 0;
  local_18c = 0;
  local_194[0] = 0;
  local_98 = 0;
  FUN_7ff67415857c(local_96,0,0x50);
  local_1b8 = 0x29;
  local_1c0 = &local_98;
  local_1c8 = local_194;
  local_1d0 = (wchar_t *)&local_18c;
  local_1d8 = local_198;
  sVar4 = FUN_7ff674132ab0(param_2,"hhhihs",local_188,local_190);
  uVar2 = local_194[0];
  if (sVar4 == 0) {
    local_1d0 = L"HandleCacheGame_HelloReq";
    local_1d8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x44,L"[%s], %s; failed to decompose packet");
    sVar7 = 2;
  }
  else {
    local_1b8 = FUN_7ff674140860(local_18c);
    local_1a8 = &local_98;
    local_1b0 = (uint)uVar2;
    local_1c0 = (ushort *)CONCAT44(local_1c0._4_4_,(int)local_198[0]);
    local_1c8 = (ushort *)CONCAT44(local_1c8._4_4_,(int)local_190[0]);
    local_1d0 = L"HandleCacheGame_HelloReq";
    local_1d8 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x49,
                     L"[%s], %s; decomposed packet, cache-game-packet-version:%d, economy-common-packet-version:%d, ipAddress:%s, portNo:%u, publisher:%s"
                    );
    uVar2 = local_194[0];
    if ((((0 < local_190[0]) && (0 < local_198[0])) && (local_18c != 0)) && (local_194[0] != 0)) {
      lVar6 = -1;
      puVar8 = &local_98;
      do {
        if (lVar6 == 0) break;
        lVar6 = lVar6 + -1;
        uVar1 = *puVar8;
        puVar8 = puVar8 + 1;
      } while (uVar1 != 0);
      if (lVar6 != -2) {
        if (local_190[0] == 0x6d) {
          if (local_198[0] == 10) {
            iVar5 = (*(code *)0x7614bcfc)
                              ((&DAT_7ff67416cd60)[*(int *)(DAT_7ff6742205a0 + 0x730)],&local_98);
            lVar6 = DAT_7ff6742205a0;
            if (iVar5 == 0) {
              *(int *)(DAT_7ff6742205a0 + 0x860) = local_18c;
              *(ushort *)(lVar6 + 0x864) = local_194[0];
              local_178 = 0;
              local_180 = 0;
              local_170 = 0;
              local_168 = 0;
              local_148 = &DAT_7ff67417a430;
              local_140 = 0;
              local_138 = 0;
              FUN_7ff674096fd0(&local_148,"hhCh;",0);
              local_148 = &DAT_7ff67419e9b0;
              local_10c = 0xffffffff;
              local_a8 = 0xffffffff;
              FUN_7ff6741321a0(&local_180);
              sVar7 = 2;
              sVar4 = FUN_7ff6741323c0(&local_180,&local_148,1,2);
              if (sVar4 == 0) {
                local_1d0 = L"HandleCacheGame_HelloReq";
                local_1d8 = L"cache packet handler";
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x74,
                                 L"[%s], %s; failed to compose hello success packet");
                FUN_7ff674132010(&local_180);
              }
              else {
                cVar3 = WorldManager__ComposeWorldListPacket
                                  (*(undefined8 *)(DAT_7ff6742205a0 + 0x800),&local_148,&local_180);
                local_160 = local_170;
                if (cVar3 != '\0') {
                  FUN_7ff674143c80(local_170,*(undefined8 *)(param_1 + 0x108),
                                   *(undefined8 *)(param_1 + 0x120));
                  (*(code *)0x7ffddd12d780)(param_1 + 0x18);
                  FUN_7ff6741349a0(param_1,&local_160);
                  (*(code *)0x7ffddd12d880)(param_1 + 0x18);
                  local_1d0 = L"HandleCacheGame_HelloReq";
                  local_1d8 = L"cache packet handler";
                  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x80,
                                   L"[%s], %s; sent hello success ack");
                  FUN_7ff674132010(&local_180);
                  local_1d0 = L"HandleCacheGame_HelloReq";
                  local_1d8 = L"cache packet handler";
                  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x83,
                                   L"[%s], %s; <END PACKET HANDLER>");
                  return 1;
                }
                local_1d0 = L"HandleCacheGame_HelloReq";
                local_1d8 = L"cache packet handler";
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x7a,
                                 L"[%s], %s; failed to compose hello success packet");
                FUN_7ff674132010(&local_180);
              }
            }
            else {
              local_1c8 = &local_98;
              local_1d0 = L"HandleCacheGame_HelloReq";
              local_1d8 = L"cache packet handler";
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x65,
                               L"[%s], %s; invalid publisher, publisher:%s");
              sVar7 = 7;
            }
          }
          else {
            local_1c0 = (ushort *)CONCAT44(local_1c0._4_4_,10);
            local_1c8 = (ushort *)CONCAT44(local_1c8._4_4_,(int)local_198[0]);
            local_1d0 = L"HandleCacheGame_HelloReq";
            local_1d8 = L"cache packet handler";
            FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x5e,
                             L"[%s], %s; economy common packet version is not same, request version:%d, my version:%d"
                            );
            sVar7 = 6;
          }
        }
        else {
          local_1c0 = (ushort *)CONCAT44(local_1c0._4_4_,0x6d);
          local_1c8 = (ushort *)CONCAT44(local_1c8._4_4_,(int)local_190[0]);
          local_1d0 = L"HandleCacheGame_HelloReq";
          local_1d8 = L"cache packet handler";
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x59,
                           L"[%s], %s; cache game packet version is not same, request version:%d, my version:%d"
                          );
          sVar7 = 6;
        }
        goto LAB_7ff6740cca01;
      }
    }
    local_1b8 = FUN_7ff674140860(local_18c);
    local_1a8 = &local_98;
    local_1b0 = (uint)uVar2;
    local_1c0 = (ushort *)CONCAT44(local_1c0._4_4_,(int)local_198[0]);
    local_1c8 = (ushort *)CONCAT44(local_1c8._4_4_,(int)local_190[0]);
    local_1d0 = L"HandleCacheGame_HelloReq";
    local_1d8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x52,
                     L"[%s], %s; invalid parameter, cache-game-packet-version:%d, economy-common-packet-version:%d, ipAddress:%s, portNo:%u, publisher:%s"
                    );
    sVar7 = 5;
  }
LAB_7ff6740cca01:
  FUN_7ff674134520(param_1,&DAT_7ff6741884c8,3,(int)sVar7);
  local_1c8 = (ushort *)CONCAT44(local_1c8._4_4_,(int)sVar7);
  local_1d0 = L"HandleCacheGame_HelloReq";
  local_1d8 = L"cache packet handler";
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x88,
                   L"[%s], %s; sent hello failure ack, failReason:%d");
  local_1d0 = L"HandleCacheGame_HelloReq";
  local_1d8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x8a,L"[%s], %s; <END PACKET HANDLER>");
  return 0;
}



// ===== sub_4CAA0  HandleCacheGame_InitializeSeasonContentsScheduleReq  size=349 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8
HandleCacheGame_InitializeSeasonContentsScheduleReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined1 auStack_128 [32];
  wchar_t *local_108;
  wchar_t *local_100;
  undefined2 local_f8 [4];
  undefined8 local_f0;
  undefined8 local_e8;
  undefined8 local_e0;
  undefined *local_d8;
  undefined4 local_d0;
  undefined1 local_cc [160];
  undefined8 local_2c;
  undefined8 local_24;
  undefined4 local_1c;
  ulonglong local_18;
  
  local_e0 = 0xfffffffffffffffe;
  local_18 = DAT_7ff674217020 ^ (ulonglong)auStack_128;
  local_100 = L"HandleCacheGame_InitializeSeasonContentsScheduleReq";
  local_108 = L"cache packet handler";
  local_f0 = param_1;
  local_e8 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x90,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_f8[0] = 1;
  local_d8 = &DAT_7ff67419ea70;
  local_d0 = 0xffffffff;
  FUN_7ff67415857c(local_cc,0,0xa0);
  local_2c = 0;
  local_24 = 0;
  local_1c = 0;
  cVar1 = InitializeSeasonContentsScheduleJob__Initialize(&local_d8,&local_e8);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_d8 + 8))(&local_d8,local_f8);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_d8 + 0x10))(&local_d8,local_f8);
      if (cVar1 != '\0') {
        InitializeSeasonContentsScheduleJob__ReplySuccess(&local_f0);
        goto LAB_7ff6740ccbb0;
      }
    }
    InitializeSeasonContentsScheduleJob__ReplyFailure(&local_f0,local_f8);
  }
LAB_7ff6740ccbb0:
  local_100 = L"HandleCacheGame_InitializeSeasonContentsScheduleReq";
  local_108 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x9e,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_4D0E0  HandleCacheGame_UpdateCacheNotify  size=993 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_UpdateCacheNotify(undefined8 param_1,longlong param_2)

{
  char cVar1;
  short sVar2;
  undefined8 uVar3;
  wchar_t *pwVar4;
  longlong lVar5;
  bool bVar6;
  undefined1 auStack_e8 [32];
  wchar_t *local_c8;
  wchar_t *local_c0;
  short *local_b8;
  undefined8 local_b0;
  undefined8 local_a8;
  int local_a0;
  char local_98;
  char local_97 [3];
  short local_94 [2];
  undefined2 local_90 [4];
  undefined8 local_88;
  longlong local_80;
  undefined2 *local_78;
  wchar_t *local_70;
  undefined *local_68;
  longlong local_60;
  undefined8 local_58;
  uint local_50;
  short asStack_48 [4];
  int aiStack_40 [4];
  ulonglong local_30;
  
  local_30 = DAT_7ff674217020 ^ (ulonglong)auStack_e8;
  local_68 = &DAT_7ff67417a430;
  local_90[0] = 0;
  local_97[0] = '\0';
  local_80 = 0;
  local_98 = '\0';
  local_88 = 0;
  local_94[0] = 0;
  local_60 = 0;
  local_58 = 0;
  FUN_7ff674096fd0(&local_68,"hQCqqchb;",0);
  local_68 = &DAT_7ff67419ea30;
  local_c8 = (wchar_t *)local_97;
  local_50 = 0;
  aiStack_40[3] = -1;
  sVar2 = FUN_7ff674132b50(param_2,&local_68,2,local_90);
  if (sVar2 == 0) {
    local_c0 = L"HandleCacheGame_UpdateCacheNotify";
    local_c8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xe2,
                     L"== CRASH == [%s], %s; failed to decompose packet");
    local_c8 = L"HandleCacheGame_UpdateCacheNotify";
    FUN_7ff674131110(L"CachePacketHandler.cpp",0xe2,
                     L"== CRASH == [%s], %s; failed to decompose packet",L"cache packet handler");
  }
  else {
    bVar6 = local_97[0] != '\0';
    if (param_2 == 0) {
      FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
      FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
      FUN_7ff67413c000("source\\PacketUtil.cpp",0xf1,&DAT_7ff674178378);
    }
    FUN_7ff67413a9a0(&local_68,(ulonglong)local_50 + 2 + (longlong)*(short **)(param_2 + 8),
                     (ushort)(**(short **)(param_2 + 8) - 2) - local_50);
    lVar5 = (longlong)aiStack_40[3];
    local_58 = CONCAT44(aiStack_40[lVar5] + 1,(undefined4)local_58);
    sVar2 = asStack_48[lVar5] + -1;
    asStack_48[lVar5] = sVar2;
    while (-1 < sVar2) {
      local_b8 = local_94;
      local_c0 = (wchar_t *)&local_98;
      local_c8 = (wchar_t *)&local_88;
      sVar2 = FUN_7ff674132b50(param_2,&local_68,4,&local_80);
      if ((sVar2 == 0) || (sVar2 = FUN_7ff674132ca0(param_2,&local_68,&local_78), sVar2 == 0)) {
        local_c0 = L"HandleCacheGame_UpdateCacheNotify";
        local_c8 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xec,
                         L"== CRASH == [%s], %s; failed to decompose packet");
        local_c8 = L"HandleCacheGame_UpdateCacheNotify";
        FUN_7ff674131110(L"CachePacketHandler.cpp",0xec,
                         L"== CRASH == [%s], %s; failed to decompose packet",L"cache packet handler"
                        );
        return 1;
      }
      if (local_80 == 0) {
        pwVar4 = L"[%s], %s; invalid parameter, pcId:0x%I64X, type:%d, key:0x%I64X, fieldCount:%d";
        uVar3 = 0xf2;
        local_b0 = CONCAT44(local_b0._4_4_,(int)local_98);
LAB_7ff6740cd3a4:
        local_a0 = (int)local_94[0];
        local_c0 = L"HandleCacheGame_UpdateCacheNotify";
        local_c8 = L"cache packet handler";
        local_b8 = (short *)local_80;
        local_a8 = local_88;
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",uVar3,pwVar4);
      }
      else {
        local_a8 = CONCAT71(local_a8._1_7_,bVar6);
        local_b0 = 0;
        local_b8 = (short *)CONCAT62(local_b8._2_6_,local_94[0]);
        local_c0 = (wchar_t *)CONCAT62(local_c0._2_6_,*local_78);
        local_c8 = local_70;
        cVar1 = FUN_7ff6741226c0(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),local_80,local_98,
                                 local_88);
        if (cVar1 == '\0') {
          pwVar4 = 
          L"[%s], %s; failed to add update cache operation, pcId:0x%I64X, type:%d, key:0x%I64X, fieldCount:%d"
          ;
          uVar3 = 0x103;
          local_b0 = CONCAT44(local_b0._4_4_,(int)local_98);
          goto LAB_7ff6740cd3a4;
        }
      }
      lVar5 = (longlong)aiStack_40[3];
      local_58 = CONCAT44(aiStack_40[lVar5] + 1,(undefined4)local_58);
      sVar2 = asStack_48[lVar5] + -1;
      asStack_48[lVar5] = sVar2;
    }
    if ((aiStack_40[3] < 0) || (*(char *)(aiStack_40[aiStack_40[3]] + local_60) != 'C')) {
      FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
      FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
      FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
    }
    (**(code **)(local_68 + 0x38))(&local_68);
  }
  return 1;
}



// ===== sub_4D4D0  HandleCacheGame_DeleteCacheNotify  size=836 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_DeleteCacheNotify(undefined8 param_1,longlong param_2)

{
  char cVar1;
  short sVar2;
  undefined8 uVar3;
  wchar_t *pwVar4;
  longlong lVar5;
  undefined1 auStack_c8 [32];
  wchar_t *local_a8;
  wchar_t *local_a0;
  longlong local_98;
  int local_90;
  undefined8 local_88;
  char local_78 [8];
  undefined8 local_70;
  longlong local_68;
  undefined *local_60;
  char *local_58;
  undefined4 local_50;
  int local_4c;
  uint local_48;
  short asStack_40 [4];
  int aiStack_38 [4];
  ulonglong local_28;
  
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_c8;
  local_58 = "hCqqc;";
  local_68 = 0;
  local_78[0] = '\0';
  local_60 = &DAT_7ff67419ea30;
  local_70 = 0;
  local_50 = 6;
  local_4c = 1;
  local_48 = 2;
  aiStack_38[3] = -1;
  if (param_2 == 0) {
    FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\PacketUtil.cpp",0xf1,&DAT_7ff674178378);
  }
  FUN_7ff67413a9a0(&local_60,(ulonglong)local_48 + 2 + (longlong)*(short **)(param_2 + 8),
                   (ushort)(**(short **)(param_2 + 8) - 2) - local_48);
  lVar5 = (longlong)aiStack_38[3];
  local_4c = aiStack_38[lVar5];
  sVar2 = asStack_40[lVar5] + -1;
  asStack_40[lVar5] = sVar2;
  do {
    local_4c = local_4c + 1;
    if (sVar2 < 0) {
      if ((aiStack_38[3] < 0) || (local_58[aiStack_38[aiStack_38[3]]] != 'C')) {
        FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
        FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
        FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
      }
      (**(code **)(local_60 + 0x38))(&local_60);
      return 1;
    }
    local_a0 = (wchar_t *)local_78;
    local_a8 = (wchar_t *)&local_70;
    sVar2 = FUN_7ff674132b50(param_2,&local_60,3,&local_68);
    if (sVar2 == 0) {
      local_a0 = L"HandleCacheGame_DeleteCacheNotify";
      local_a8 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x11f,
                       L"== CRASH == [%s], %s; failed to decompose packet");
      local_a8 = L"HandleCacheGame_DeleteCacheNotify";
      FUN_7ff674131110(L"CachePacketHandler.cpp",0x11f,
                       L"== CRASH == [%s], %s; failed to decompose packet",L"cache packet handler");
      return 1;
    }
    if (*(char *)(*(longlong *)(DAT_7ff6742205a0 + 0x728) + 0x50) != '\0') {
      local_90 = (int)local_78[0];
      local_88 = local_70;
      local_98 = local_68;
      local_a0 = L"HandleCacheGame_DeleteCacheNotify";
      local_a8 = L"cache packet handler";
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x123,
                       L"[%s], %s; decomposed packet, pcId:0x%I64X, type:%d, key:0x%I64X");
    }
    if (local_68 == 0) {
      pwVar4 = L"[%s], %s; invalid parameter, pcId:0x%I64X, type:%d, key:0x%I64X";
      uVar3 = 0x12a;
LAB_7ff6740cd6f1:
      local_90 = (int)local_78[0];
      local_a0 = L"HandleCacheGame_DeleteCacheNotify";
      local_a8 = L"cache packet handler";
      local_98 = local_68;
      local_88 = local_70;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",uVar3,pwVar4);
    }
    else {
      cVar1 = FUN_7ff674122570(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),local_68,local_78[0],
                               local_70);
      if (cVar1 == '\0') {
        pwVar4 = 
        L"[%s], %s; failed to add delete cache operation, pcId:0x%I64X, type:%d, key:0x%I64X";
        uVar3 = 0x13a;
        goto LAB_7ff6740cd6f1;
      }
    }
    lVar5 = (longlong)aiStack_38[3];
    local_4c = aiStack_38[lVar5];
    sVar2 = asStack_40[lVar5] + -1;
    asStack_40[lVar5] = sVar2;
  } while( true );
}



// ===== sub_4D820  HandleCacheGame_InsertCacheReq  size=905 =====

undefined8 HandleCacheGame_InsertCacheReq(longlong param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 uVar5;
  wchar_t *pwVar6;
  char local_res18 [8];
  longlong local_res20;
  undefined4 uVar7;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 *local_60;
  undefined2 *local_58;
  undefined8 local_50;
  undefined *local_48;
  char *local_40;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  
  local_68 = 0xfffffffffffffffe;
  puVar4 = (undefined8 *)0x0;
  local_res20 = 0;
  local_78 = 0;
  local_70 = 0;
  local_res18[0] = '\0';
  local_40 = "hqqqcb";
  local_38 = 6;
  local_34 = 1;
  local_48 = &DAT_7ff67419e9f0;
  local_30 = 2;
  sVar2 = FUN_7ff674132b50(param_2,&local_48,4,&local_res20,&local_78,&local_70,local_res18);
  if ((sVar2 == 0) || (sVar2 = FUN_7ff674132ca0(param_2,&local_48,&local_58), sVar2 == 0)) {
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x15a,
                     L"== CRASH == [%s], %s; failed to decompose packet",L"cache packet handler",
                     L"HandleCacheGame_InsertCacheReq");
    FUN_7ff674131110(L"CachePacketHandler.cpp",0x15a,
                     L"== CRASH == [%s], %s; failed to decompose packet",L"cache packet handler",
                     L"HandleCacheGame_InsertCacheReq");
    return 1;
  }
  if (*(char *)(*(longlong *)(DAT_7ff6742205a0 + 0x728) + 0x50) != '\0') {
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x15e,
                     L"[%s], %s; decomposed packet, pcId:0x%I64X, pcObjectId:0x%I64X, gameTID:0x%I64X, type:%d"
                     ,L"cache packet handler",L"HandleCacheGame_InsertCacheReq",local_res20,local_78
                     ,local_70,(int)local_res18[0]);
  }
  if (local_res20 == 0) {
    pwVar6 = 
    L"[%s], %s; invalid parameter, pcId:0x%I64X, pcObjectId:0x%I64X, gameTID:0x%I64X, type:%d";
    uVar5 = 0x165;
  }
  else {
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x38,L"CachePacketHandler.cpp",0x16a);
    local_60 = puVar3;
    if (puVar3 != (undefined8 *)0x0) {
      *(undefined4 *)((longlong)puVar3 + 0xc) = 1;
      *(undefined4 *)(puVar3 + 1) = 10;
      puVar3[2] = 0;
      *puVar3 = &DAT_7ff67417a490;
      puVar3[3] = param_1;
      puVar3[4] = local_res20;
      puVar3[5] = local_78;
      puVar3[6] = local_70;
      if (param_1 != 0) {
        FUN_7ff674081130(param_1,L"CacheCallback.cpp",0x23);
      }
      puVar4 = puVar3;
    }
    cVar1 = FUN_7ff6741223e0(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),local_res20,local_res18[0],
                             local_50,*local_58,puVar4);
    if (cVar1 != '\0') {
      FUN_7ff674081210(puVar4,L"CachePacketHandler.cpp",0x173);
      return 1;
    }
    pwVar6 = 
    L"[%s], %s; failed to add insert cache operation, pcId:0x%I64X, pcObjectId:0x%I64X, gameTID:0x%I64X, type:%d"
    ;
    uVar5 = 0x16d;
  }
  uVar7 = 0x7ff6;
  FUN_7ff674131d20(0,L"CachePacketHandler.cpp",uVar5,pwVar6,L"cache packet handler",
                   L"HandleCacheGame_InsertCacheReq",local_res20,local_78,local_70,
                   (int)local_res18[0]);
  FUN_7ff674134520(param_1,"hqqqcE",0xe,local_res20,local_78,CONCAT44(uVar7,(int)local_res18[0]),8);
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x179,
                   L"[%s], %s; sent insert cache failure ack, pcId:0x%I64X, pcObjectId:0x%I64X, gameTID:0x%I64X, type:%d, failReason:%d"
                   ,L"cache packet handler",L"HandleCacheGame_InsertCacheReq",local_res20,local_78,
                   local_70,(int)local_res18[0],8);
  if (puVar4 == (undefined8 *)0x0) {
    return 1;
  }
  FUN_7ff674081210(puVar4,L"CachePacketHandler.cpp",0x17c);
  return 1;
}



// ===== sub_4DBB0  HandleCacheGame_UnloadCacheNotify  size=836 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_UnloadCacheNotify(undefined8 param_1,longlong param_2)

{
  char cVar1;
  short sVar2;
  undefined8 uVar3;
  wchar_t *pwVar4;
  longlong lVar5;
  undefined1 auStack_c8 [32];
  wchar_t *local_a8;
  wchar_t *local_a0;
  longlong local_98;
  int local_90;
  undefined8 local_88;
  char local_78 [8];
  undefined8 local_70;
  longlong local_68;
  undefined *local_60;
  char *local_58;
  undefined4 local_50;
  int local_4c;
  uint local_48;
  short asStack_40 [4];
  int aiStack_38 [4];
  ulonglong local_28;
  
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_c8;
  local_58 = "hCqqc;";
  local_68 = 0;
  local_78[0] = '\0';
  local_60 = &DAT_7ff67419ea30;
  local_70 = 0;
  local_50 = 6;
  local_4c = 1;
  local_48 = 2;
  aiStack_38[3] = -1;
  if (param_2 == 0) {
    FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\PacketUtil.cpp",0xf1,&DAT_7ff674178378);
  }
  FUN_7ff67413a9a0(&local_60,(ulonglong)local_48 + 2 + (longlong)*(short **)(param_2 + 8),
                   (ushort)(**(short **)(param_2 + 8) - 2) - local_48);
  lVar5 = (longlong)aiStack_38[3];
  local_4c = aiStack_38[lVar5];
  sVar2 = asStack_40[lVar5] + -1;
  asStack_40[lVar5] = sVar2;
  do {
    local_4c = local_4c + 1;
    if (sVar2 < 0) {
      if ((aiStack_38[3] < 0) || (local_58[aiStack_38[aiStack_38[3]]] != 'C')) {
        FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
        FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
        FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
      }
      (**(code **)(local_60 + 0x38))(&local_60);
      return 1;
    }
    local_a0 = (wchar_t *)local_78;
    local_a8 = (wchar_t *)&local_70;
    sVar2 = FUN_7ff674132b50(param_2,&local_60,3,&local_68);
    if (sVar2 == 0) {
      local_a0 = L"HandleCacheGame_UnloadCacheNotify";
      local_a8 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x18c,
                       L"== CRASH == [%s], %s; failed to decompose packet");
      local_a8 = L"HandleCacheGame_UnloadCacheNotify";
      FUN_7ff674131110(L"CachePacketHandler.cpp",0x18c,
                       L"== CRASH == [%s], %s; failed to decompose packet",L"cache packet handler");
      return 1;
    }
    if (*(char *)(*(longlong *)(DAT_7ff6742205a0 + 0x728) + 0x50) != '\0') {
      local_90 = (int)local_78[0];
      local_88 = local_70;
      local_98 = local_68;
      local_a0 = L"HandleCacheGame_UnloadCacheNotify";
      local_a8 = L"cache packet handler";
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",400,
                       L"[%s], %s; decomposed packet, pcId:0x%I64X, type:%d, key:0x%I64X");
    }
    if (local_68 == 0) {
      pwVar4 = L"[%s], %s; invalid parameter, pcId:0x%I64X, type:%d, key:0x%I64X";
      uVar3 = 0x197;
LAB_7ff6740cddd1:
      local_90 = (int)local_78[0];
      local_a0 = L"HandleCacheGame_UnloadCacheNotify";
      local_a8 = L"cache packet handler";
      local_98 = local_68;
      local_88 = local_70;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",uVar3,pwVar4);
    }
    else {
      cVar1 = FUN_7ff674122290(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),local_68,local_78[0],
                               local_70);
      if (cVar1 == '\0') {
        pwVar4 = 
        L"[%s], %s; failed to add unload cache operation, pcId:0x%I64X, type:%d, key:0x%I64X";
        uVar3 = 0x19c;
        goto LAB_7ff6740cddd1;
      }
    }
    lVar5 = (longlong)aiStack_38[3];
    local_4c = aiStack_38[lVar5];
    sVar2 = asStack_40[lVar5] + -1;
    asStack_40[lVar5] = sVar2;
  } while( true );
}



// ===== sub_4DF00  HandleCacheGame_CreateCharacterReq  size=2035 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_CreateCharacterReq(longlong param_1,undefined8 param_2)

{
  int iVar1;
  char cVar2;
  short sVar3;
  undefined8 *puVar4;
  longlong lVar5;
  undefined8 uVar6;
  undefined1 auStack_1e8 [32];
  wchar_t *local_1c8;
  wchar_t *local_1c0;
  undefined8 local_1b8;
  longlong local_1b0;
  undefined4 local_1a8;
  uint local_1a0;
  uint local_198;
  uint local_190;
  uint local_188;
  uint local_180;
  uint local_178;
  uint local_170;
  uint local_168;
  uint local_160;
  uint local_158;
  undefined2 *local_150;
  int local_148;
  char local_138 [8];
  longlong local_130;
  undefined8 local_128;
  undefined8 local_120;
  undefined8 local_118;
  undefined8 local_110;
  undefined *local_108;
  undefined8 local_100;
  undefined4 local_f8;
  longlong local_f0;
  undefined4 local_e8;
  undefined *local_e0;
  undefined8 local_d8;
  undefined8 local_d0;
  undefined4 local_c8;
  undefined4 local_ac;
  undefined2 local_a8;
  undefined4 local_a4;
  undefined2 local_98;
  undefined8 local_96;
  undefined8 local_8e;
  undefined8 local_86;
  undefined8 local_7e;
  undefined8 local_76;
  undefined8 local_6e;
  undefined8 local_66;
  undefined8 local_5e;
  ulonglong local_48;
  
  local_120 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_1e8;
  local_1c0 = L"HandleCacheGame_CreateCharacterReq";
  local_1c8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1a8,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_138[0] = '\0';
  puVar4 = *(undefined8 **)(param_1 + 0xf0);
  if (puVar4 == (undefined8 *)0x0) {
    local_d8 = 0;
    local_d0 = 0;
    local_c8 = 0;
    local_e0 = &DAT_7ff67419ea30;
    local_ac = 0xffffffff;
    local_100 = 0;
    local_f8 = 0;
    local_f0 = 0;
    local_e8 = 0;
    local_108 = &DAT_7ff6741df6c0;
    local_a8 = 0;
    local_a4 = 0;
    puVar4 = (undefined8 *)FUN_7ff674134750(param_1,&local_108);
    local_108 = &DAT_7ff6741f2320;
    if (local_f0 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))
                (DAT_7ff67421fd50,local_f0,L"source\\PacketUtil.cpp",0x12e);
      local_f0 = 0;
    }
  }
  cVar2 = FragmentPacketConcatenater__Add___failed__add_failed(puVar4,param_2,local_138);
  if (cVar2 == '\0') {
    local_1c0 = L"HandleCacheGame_CreateCharacterReq";
    local_1c8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1b4,L"[%s], %s; invalid packet from peer");
    (**(code **)*puVar4)(puVar4);
    uVar6 = 0x1b6;
    goto LAB_7ff6740ce6b2;
  }
  if (local_138[0] == '\0') {
    uVar6 = 0x1bc;
    goto LAB_7ff6740ce6b2;
  }
  local_128 = 0;
  local_130 = 0;
  local_118 = 0;
  local_110 = 0;
  local_98 = 0;
  local_96 = 0;
  local_8e = 0;
  local_86 = 0;
  local_7e = 0;
  local_76 = 0;
  local_6e = 0;
  local_66 = 0;
  local_5e = 0;
  sVar3 = 2;
  (**(code **)(puVar4[5] + 8))(puVar4 + 5,"hiqqobCcCqb;;",2);
  local_1c8 = (wchar_t *)&local_118;
  cVar2 = FUN_7ff67413acb0(puVar4,3,&local_128,&local_130);
  if (cVar2 == '\0') {
    local_1c0 = L"HandleCacheGame_CreateCharacterReq";
    local_1c8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1cb,L"[%s], %s; failed to decompose packet");
  }
  else {
    local_158 = (uint)local_110._7_1_;
    local_160 = (uint)local_110._6_1_;
    local_168 = (uint)local_110._5_1_;
    local_170 = (uint)local_110._4_1_;
    local_178 = (uint)local_110._3_1_;
    local_180 = (uint)local_110._2_1_;
    local_188 = (uint)local_110._1_1_;
    local_190 = (uint)(byte)local_110;
    local_198 = (uint)local_118._6_2_;
    local_1a0 = (uint)local_118._4_2_;
    local_1a8 = (undefined4)local_118;
    local_1b0 = local_130;
    local_1b8 = local_128;
    local_1c0 = L"HandleCacheGame_CreateCharacterReq";
    local_1c8 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1cf,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                    );
    if (local_130 == 0) {
      local_158 = (uint)local_110._7_1_;
      local_160 = (uint)local_110._6_1_;
      local_168 = (uint)local_110._5_1_;
      local_170 = (uint)local_110._4_1_;
      local_178 = (uint)local_110._3_1_;
      local_180 = (uint)local_110._2_1_;
      local_188 = (uint)local_110._1_1_;
      local_190 = (uint)(byte)local_110;
      local_198 = (uint)local_118._6_2_;
      local_1a0 = (uint)local_118._4_2_;
      local_1a8 = (undefined4)local_118;
      local_1b0 = 0;
      local_1b8 = local_128;
      local_1c0 = L"HandleCacheGame_CreateCharacterReq";
      local_1c8 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1d3,
                       L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                      );
      sVar3 = 10;
    }
    else {
      lVar5 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0));
      if (lVar5 == 0) {
        iVar1 = *(int *)(DAT_7ff6742205a0 + 0x730);
        local_1c8 = (wchar_t *)puVar4;
        if (iVar1 == 0) {
          sVar3 = PcCache_cpp(local_128,local_130,&local_118,&local_98);
        }
        else {
          if (6 < iVar1 - 1U) {
            local_150 = (undefined2 *)CONCAT44(local_150._4_4_,iVar1);
            local_158 = (uint)local_110._7_1_;
            local_160 = (uint)local_110._6_1_;
            local_168 = (uint)local_110._5_1_;
            local_170 = (uint)local_110._4_1_;
            local_178 = (uint)local_110._3_1_;
            local_180 = (uint)local_110._2_1_;
            local_188 = (uint)local_110._1_1_;
            local_190 = (uint)(byte)local_110;
            local_198 = (uint)local_118._6_2_;
            local_1a0 = (uint)local_118._4_2_;
            local_1a8 = (undefined4)local_118;
            local_1b0 = local_130;
            local_1b8 = local_128;
            local_1c0 = L"HandleCacheGame_CreateCharacterReq";
            local_1c8 = L"cache packet handler";
            FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1f6,
                             L"[%s], %s; invalid publisher, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, publisher:%d"
                            );
            goto LAB_7ff6740ce4b7;
          }
          sVar3 = PcCache_cpp(local_128,local_130,&local_118,&local_98);
        }
        if (sVar3 == 0) {
          (**(code **)*puVar4)(puVar4);
          local_1c8 = (wchar_t *)local_130;
          FUN_7ff674134520(param_1,&DAT_7ff674179fdc,0x11,local_128);
          local_150 = &local_98;
          local_158 = (uint)local_110._7_1_;
          local_160 = (uint)local_110._6_1_;
          local_168 = (uint)local_110._5_1_;
          local_170 = (uint)local_110._4_1_;
          local_178 = (uint)local_110._3_1_;
          local_180 = (uint)local_110._2_1_;
          local_188 = (uint)local_110._1_1_;
          local_190 = (uint)(byte)local_110;
          local_198 = (uint)local_118._6_2_;
          local_1a0 = (uint)local_118._4_2_;
          local_1a8 = (undefined4)local_118;
          local_1b0 = local_130;
          local_1b8 = local_128;
          local_1c0 = L"HandleCacheGame_CreateCharacterReq";
          local_1c8 = L"cache packet handler";
          FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x201,
                           L"[%s], %s; sent create character success ack, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, characterName:%s"
                          );
          uVar6 = 0x203;
          goto LAB_7ff6740ce6b2;
        }
      }
      else {
        local_158 = (uint)local_110._7_1_;
        local_160 = (uint)local_110._6_1_;
        local_168 = (uint)local_110._5_1_;
        local_170 = (uint)local_110._4_1_;
        local_178 = (uint)local_110._3_1_;
        local_180 = (uint)local_110._2_1_;
        local_188 = (uint)local_110._1_1_;
        local_190 = (uint)(byte)local_110;
        local_198 = (uint)local_118._6_2_;
        local_1a0 = (uint)local_118._4_2_;
        local_1a8 = (undefined4)local_118;
        local_1b0 = local_130;
        local_1b8 = local_128;
        local_1c0 = L"HandleCacheGame_CreateCharacterReq";
        local_1c8 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1da,
                         L"[%s], %s; character already loaded, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"
                        );
        FUN_7ff674081210(lVar5,L"CachePacketHandler.cpp",0x1db);
        sVar3 = 0xb;
      }
    }
  }
LAB_7ff6740ce4b7:
  local_1c0 = (wchar_t *)CONCAT44(local_1c0._4_4_,(int)sVar3);
  local_1c8 = (wchar_t *)local_130;
  FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x12,local_128);
  local_150 = &local_98;
  local_158 = (uint)local_110._7_1_;
  local_160 = (uint)local_110._6_1_;
  local_168 = (uint)local_110._5_1_;
  local_170 = (uint)local_110._4_1_;
  local_178 = (uint)local_110._3_1_;
  local_180 = (uint)local_110._2_1_;
  local_188 = (uint)local_110._1_1_;
  local_190 = (uint)(byte)local_110;
  local_198 = (uint)local_118._6_2_;
  local_1a0 = (uint)local_118._4_2_;
  local_1a8 = (undefined4)local_118;
  local_1b0 = local_130;
  local_1b8 = local_128;
  local_1c0 = L"HandleCacheGame_CreateCharacterReq";
  local_1c8 = L"cache packet handler";
  local_148 = (int)sVar3;
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x208,
                   L"[%s], %s; sent create character failure ack, gameTid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, characterName:%s, failReason:%d"
                  );
  (**(code **)*puVar4)(puVar4);
  uVar6 = 0x20d;
LAB_7ff6740ce6b2:
  local_1c0 = L"HandleCacheGame_CreateCharacterReq";
  local_1c8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",uVar6,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_4E700  HandleCacheGame_DeleteCharacterReq  size=789 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_DeleteCharacterReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_138 [32];
  wchar_t *local_118;
  wchar_t *local_110;
  undefined8 local_108;
  undefined8 local_100;
  int local_f8;
  undefined1 *local_f0;
  int local_e8;
  int local_e0;
  short local_d8 [2];
  undefined2 local_d4 [2];
  undefined8 local_d0;
  undefined4 local_c8;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  undefined *local_b8;
  undefined8 local_b0;
  undefined8 local_a8;
  undefined8 local_a0;
  undefined4 local_98;
  undefined4 uStack_94;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined2 local_88;
  char local_86;
  undefined1 local_84 [66];
  undefined2 local_42;
  ulonglong local_38;
  
  local_d0 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_138;
  local_110 = L"HandleCacheGame_DeleteCharacterReq";
  local_118 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x213,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_d4[0] = 0;
  local_d8[0] = 1;
  local_b8 = &DAT_7ff67419ea88;
  local_b0 = 0;
  local_a8 = 0;
  local_a0 = 0;
  local_98 = 0;
  uStack_94 = 0;
  uStack_90 = 0;
  uStack_8c = 0;
  local_88 = 0;
  local_86 = '\0';
  local_42 = 0;
  FUN_7ff67415857c(local_84,0,0x42);
  local_118 = (wchar_t *)&local_a8;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff674179fdc,local_d4,&local_b0);
  if (sVar2 == 0) {
    local_110 = L"HandleCacheGame_DeleteCharacterReq";
    local_118 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x21e,L"[%s], %s; failed to decompose packet");
    local_d8[0] = 2;
  }
  else {
    local_100 = local_a8;
    local_108 = local_b0;
    local_110 = L"HandleCacheGame_DeleteCharacterReq";
    local_118 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x222,
                     L"[%s], %s; decomposed packet, tid:0x%I64X, pcId:0x%I64X");
    cVar1 = (**(code **)(local_b8 + 8))(&local_b8,local_d8);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_b8 + 0x10))(&local_b8,local_d8), cVar1 != '\0')) {
      local_c8 = local_98;
      uStack_c4 = uStack_94;
      uStack_c0 = uStack_90;
      uStack_bc = uStack_8c;
      local_e0 = (int)local_42._1_1_;
      local_e8 = (int)(char)local_42;
      local_f8 = (int)local_86;
      local_f0 = local_84;
      local_100 = CONCAT44(local_100._4_4_,(int)local_88._1_1_);
      local_108 = CONCAT44(local_108._4_4_,(int)(char)local_88);
      local_110 = (wchar_t *)&local_c8;
      local_118 = (wchar_t *)local_a8;
      FUN_7ff674134520(param_1,"hqqocccscc",0x14,local_b0);
      local_100 = local_a8;
      local_108 = local_b0;
      local_110 = L"HandleCacheGame_DeleteCharacterReq";
      local_118 = L"cache packet handler";
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x228,
                       L"[%s], %s; sent delete character success ack, tid:0x%I64X, pcId:0x%I64X");
      local_110 = L"HandleCacheGame_DeleteCharacterReq";
      local_118 = L"cache packet handler";
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x22a,L"[%s], %s; <END PACKET HANDLER>");
      return 1;
    }
  }
  local_110 = (wchar_t *)CONCAT44(local_110._4_4_,(int)local_d8[0]);
  local_118 = (wchar_t *)local_a8;
  FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x15,local_b0);
  local_f8 = (int)local_d8[0];
  local_100 = local_a8;
  local_108 = local_b0;
  local_110 = L"HandleCacheGame_DeleteCharacterReq";
  local_118 = L"cache packet handler";
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x22f,
                   L"[%s], %s; sent delete character failure ack, tid:0x%I64X, pcId:0x%I64X, failReason:%d"
                  );
  local_110 = L"HandleCacheGame_DeleteCharacterReq";
  local_118 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x231,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_4EA20  HandleCacheGame_RestoreCharacterReq  size=628 =====

undefined8 HandleCacheGame_RestoreCharacterReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [4];
  undefined2 local_res20 [4];
  undefined4 uVar3;
  undefined *local_40;
  undefined8 local_38;
  undefined8 local_30;
  
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x237,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_RestoreCharacterReq");
  local_res20[0] = 0;
  local_res18[0] = 1;
  local_40 = &DAT_7ff67419eaa0;
  local_38 = 0;
  local_30 = 0;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff674179fdc,local_res20,&local_38,&local_30);
  if (sVar2 == 0) {
    uVar3 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x241,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_RestoreCharacterReq");
    local_res18[0] = 2;
  }
  else {
    uVar3 = 0x7ff6;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x245,
                     L"[%s], %s; decomposed packet, tid:0x%I64X, pcId:0x%I64X",
                     L"cache packet handler",L"HandleCacheGame_RestoreCharacterReq",local_38,
                     local_30);
    cVar1 = (**(code **)(local_40 + 8))(&local_40,local_res18);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_40 + 0x10))(&local_40,local_res18), cVar1 != '\0')) {
      FUN_7ff674134520(param_1,&DAT_7ff674179fdc,0x17,local_38,local_30);
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x24b,
                       L"[%s], %s; sent restore character success ack, tid:0x%I64X, pcId:0x%I64X",
                       L"cache packet handler",L"HandleCacheGame_RestoreCharacterReq",local_38,
                       local_30);
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x24d,L"[%s], %s; <END PACKET HANDLER>",
                       L"cache packet handler",L"HandleCacheGame_RestoreCharacterReq");
      return 1;
    }
  }
  FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x18,local_38,local_30,
                   CONCAT44(uVar3,(int)local_res18[0]));
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x252,
                   L"[%s], %s; sent restore character failure ack, tid:0x%I64X, pcId:0x%I64X, failReason:%d"
                   ,L"cache packet handler",L"HandleCacheGame_RestoreCharacterReq",local_38,local_30
                   ,(int)local_res18[0]);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x254,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_RestoreCharacterReq");
  return 1;
}



// ===== sub_4ECA0  HandleCacheGame_PreLoadSeasonContentsCombatRecordReq  size=305 =====

undefined8
HandleCacheGame_PreLoadSeasonContentsCombatRecordReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 local_res8;
  undefined8 local_res10;
  undefined2 local_res18 [8];
  undefined8 uVar2;
  undefined *local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  
  uVar2 = 0xfffffffffffffffe;
  local_res8 = param_1;
  local_res10 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x25a,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_PreLoadSeasonContentsCombatRecordReq",
                   0xfffffffffffffffe);
  local_res18[0] = 1;
  local_50 = &DAT_7ff6741c3898;
  local_48 = 0;
  local_40 = 0;
  local_38 = 0;
  local_30 = 0;
  local_28 = 0;
  cVar1 = PreLoadSeasonContentsCombatRecordJob__Initialize(&local_50,&local_res10);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_50 + 8))(&local_50,local_res18);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_50 + 0x10))(&local_50,local_res18);
      if (cVar1 != '\0') {
        PreLoadSeasonContentsCombatRecordJob__ReplySuccess(&local_50,&local_res8);
        goto LAB_7ff6740ced97;
      }
    }
    PreLoadSeasonContentsCombatRecordJob__ReplyFailure(&local_50,&local_res8,local_res18);
  }
LAB_7ff6740ced97:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x268,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_PreLoadSeasonContentsCombatRecordReq",
                   uVar2);
  FUN_7ff6740f3640(&local_50);
  return 1;
}



// ===== sub_4EDE0  HandleCacheGame_InitializeCharacterReq  size=2038 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_InitializeCharacterReq(undefined8 param_1,longlong param_2)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  longlong lVar4;
  int iVar5;
  undefined8 uVar6;
  wchar_t *pwVar7;
  undefined1 auStack_2c8 [32];
  undefined1 **local_2a8;
  wchar_t *local_2a0;
  undefined1 *local_298;
  undefined1 *local_290;
  undefined1 *local_288;
  undefined1 *local_280;
  undefined1 *local_278;
  undefined1 *local_270;
  undefined1 *local_268;
  undefined1 *local_260;
  short local_258 [4];
  undefined8 local_250;
  undefined *local_248;
  char *local_240;
  undefined4 local_238;
  int local_234;
  uint local_230;
  short asStack_228 [4];
  int aiStack_220 [6];
  longlong local_208;
  undefined1 *local_200;
  undefined1 *local_1f8 [3];
  int local_1e0;
  undefined1 auStack_1dc [2];
  undefined8 uStack_1da;
  int local_150;
  undefined1 auStack_14c [2];
  undefined1 *apuStack_14a [11];
  undefined1 local_f0 [16];
  undefined1 local_e0 [4];
  undefined1 local_dc [4];
  undefined1 local_d8 [4];
  undefined1 local_d4 [4];
  undefined1 local_d0 [4];
  undefined1 local_cc [4];
  undefined1 local_c8 [4];
  undefined1 local_c4 [4];
  undefined1 local_c0 [4];
  undefined1 local_bc [28];
  undefined1 local_a0 [16];
  undefined1 local_90 [8];
  undefined1 auStack_88 [24];
  undefined1 local_70 [16];
  undefined1 local_60 [24];
  ulonglong local_48;
  
  local_250 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_2c8;
  local_2a0 = L"HandleCacheGame_InitializeCharacterReq";
  local_2a8 = (undefined1 **)0x7ff674187eb8;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x26e,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_258[0] = 1;
  FUN_7ff6740f3e20(&local_208);
  local_240 = "hqqCchi;Cch;QiiiiiiiiiiQqCc;Qh";
  local_238 = 0x1e;
  local_234 = 1;
  local_230 = 2;
  local_248 = &DAT_7ff67419ea30;
  aiStack_220[3] = -1;
  local_2a8 = local_1f8;
  sVar2 = FUN_7ff674132b50(param_2,&local_248,2,&local_200);
  if (sVar2 == 0) {
    local_2a0 = L"HandleCacheGame_InitializeCharacterReq";
    local_2a8 = (undefined1 **)0x7ff674187eb8;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x279,L"[%s], %s; failed to decompose packet");
  }
  else {
    if (param_2 == 0) {
      FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
      FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
      FUN_7ff67413c000("source\\PacketUtil.cpp",0xf1,&DAT_7ff674178378);
    }
    uVar3 = FUN_7ff67413a9a0(&local_248,
                             (longlong)*(short **)(param_2 + 8) + (ulonglong)local_230 + 2,
                             (ushort)(**(short **)(param_2 + 8) - 2) - local_230);
    if (((short)uVar3 < 0) || (10 < uVar3)) {
      pwVar7 = L"[%s], %s; too many season contents combat record init count";
      uVar6 = 0x281;
    }
    else {
      local_1e0 = (int)(short)uVar3;
      iVar5 = 0;
      if (0 < (short)uVar3) {
        do {
          lVar4 = (longlong)iVar5;
          local_2a0 = (wchar_t *)(auStack_1dc + lVar4 * 0xc + 4);
          local_2a8 = (undefined1 **)(auStack_1dc + lVar4 * 0xc + 2);
          sVar2 = FUN_7ff674132b50(param_2,&local_248,3,auStack_1dc + lVar4 * 0xc);
          if (sVar2 == 0) {
            pwVar7 = L"[%s], %s; failed to decompose packet";
            uVar6 = 0x28c;
            goto LAB_7ff6740cf563;
          }
          local_234 = aiStack_220[aiStack_220[3]] + 1;
          asStack_228[aiStack_220[3]] = asStack_228[aiStack_220[3]] + -1;
          iVar5 = iVar5 + 1;
        } while (iVar5 < local_1e0);
      }
      if ((aiStack_220[3] < 0) || (local_240[aiStack_220[aiStack_220[3]]] != 'C')) {
        FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
        FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
        FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
      }
      (**(code **)(local_248 + 0x38))(&local_248);
      aiStack_220[3] = aiStack_220[3] + -1;
      uVar3 = FUN_7ff67413a9a0(&local_248,
                               (longlong)*(short **)(param_2 + 8) + (ulonglong)local_230 + 2,
                               (ushort)(**(short **)(param_2 + 8) - 2) - local_230);
      if ((-1 < (short)uVar3) && (uVar3 < 0xb)) {
        local_150 = (int)(short)uVar3;
        iVar5 = 0;
        if (0 < (short)uVar3) {
          do {
            local_2a8 = apuStack_14a + iVar5;
            sVar2 = FUN_7ff674132b50(param_2,&local_248,2,auStack_14c + (longlong)iVar5 * 8);
            if (sVar2 == 0) {
              pwVar7 = L"[%s], %s; failed to decompose packet";
              uVar6 = 0x2a3;
              goto LAB_7ff6740cf563;
            }
            local_234 = aiStack_220[aiStack_220[3]] + 1;
            asStack_228[aiStack_220[3]] = asStack_228[aiStack_220[3]] + -1;
            iVar5 = iVar5 + 1;
          } while (iVar5 < local_150);
        }
        if ((aiStack_220[3] < 0) || (local_240[aiStack_220[aiStack_220[3]]] != 'C')) {
          FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
          FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
          FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
        }
        (**(code **)(local_248 + 0x38))(&local_248);
        aiStack_220[3] = aiStack_220[3] + -1;
        local_260 = local_bc;
        local_268 = local_c0;
        local_270 = local_c4;
        local_278 = local_c8;
        local_280 = local_cc;
        local_288 = local_d0;
        local_290 = local_d4;
        local_298 = local_d8;
        local_2a0 = (wchar_t *)local_dc;
        local_2a8 = (undefined1 **)local_e0;
        sVar2 = FUN_7ff674132b50(param_2,&local_248,0xb,local_f0);
        if (sVar2 == 0) {
          local_2a0 = L"HandleCacheGame_InitializeCharacterReq";
          local_2a8 = (undefined1 **)0x7ff674187eb8;
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x2ba,L"[%s], %s; failed to decompose packet"
                          );
        }
        else {
          local_2a8 = (undefined1 **)local_90;
          sVar2 = FUN_7ff674132b50(param_2,&local_248,2,local_a0);
          if (sVar2 == 0) {
            local_2a0 = L"HandleCacheGame_InitializeCharacterReq";
            local_2a8 = (undefined1 **)0x7ff674187eb8;
            FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x2c0,
                             L"[%s], %s; failed to decompose packet");
          }
          else {
            sVar2 = FUN_7ff67413a9a0(&local_248,
                                     (longlong)*(short **)(param_2 + 8) + (ulonglong)local_230 + 2,
                                     (ushort)(**(short **)(param_2 + 8) - 2) - local_230);
            if (sVar2 == 2) {
              iVar5 = 0;
              do {
                sVar2 = FUN_7ff674132b50(param_2,&local_248,1,auStack_88 + (longlong)iVar5 * 2);
                if (sVar2 == 0) {
                  local_2a0 = L"HandleCacheGame_InitializeCharacterReq";
                  local_2a8 = (undefined1 **)0x7ff674187eb8;
                  FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x2cc,
                                   L"[%s], %s; failed to decompose packet");
                  goto LAB_7ff6740cf581;
                }
                local_234 = aiStack_220[aiStack_220[3]] + 1;
                asStack_228[aiStack_220[3]] = asStack_228[aiStack_220[3]] + -1;
                iVar5 = iVar5 + 1;
              } while (iVar5 < 2);
              if ((aiStack_220[3] < 0) || (local_240[aiStack_220[aiStack_220[3]]] != 'C')) {
                FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
                FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
                FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
              }
              (**(code **)(local_248 + 0x38))(&local_248);
              aiStack_220[3] = aiStack_220[3] + -1;
              local_2a8 = (undefined1 **)local_60;
              sVar2 = FUN_7ff674132b50(param_2,&local_248,2,local_70);
              if (sVar2 == 0) {
                local_2a0 = L"HandleCacheGame_InitializeCharacterReq";
                local_2a8 = (undefined1 **)0x7ff674187eb8;
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x2d8,
                                 L"[%s], %s; failed to decompose packet");
              }
              else {
                local_290 = local_1f8[0];
                local_298 = local_200;
                local_2a0 = L"HandleCacheGame_InitializeCharacterReq";
                local_2a8 = (undefined1 **)0x7ff674187eb8;
                FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x2dc,
                                 L"[%s], %s; decomposed packet, tid:0x%I64X, pcId:0x%I64X");
                cVar1 = (**(code **)(local_208 + 8))(&local_208,local_258);
                if ((cVar1 == '\0') ||
                   (cVar1 = (**(code **)(local_208 + 0x10))(&local_208,local_258), cVar1 == '\0')) {
                  local_2a0 = (wchar_t *)CONCAT44(local_2a0._4_4_,(int)local_258[0]);
                  local_2a8 = (undefined1 **)local_1f8[0];
                  FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0xe6,local_200);
                  local_288 = (undefined1 *)CONCAT44(local_288._4_4_,(int)local_258[0]);
                  local_290 = local_1f8[0];
                  local_298 = local_200;
                  local_2a0 = L"HandleCacheGame_InitializeCharacterReq";
                  local_2a8 = (undefined1 **)0x7ff674187eb8;
                  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x2e4,
                                   L"[%s], %s; sent initialize character failure ack, tid:0x%I64X, pcId:0x%I64X, failReason:%d"
                                  );
                }
                else {
                  local_2a8 = (undefined1 **)local_1f8[0];
                  FUN_7ff674134520(param_1,&DAT_7ff674179fdc,0xe5,local_200);
                  local_290 = local_1f8[0];
                  local_298 = local_200;
                  local_2a0 = L"HandleCacheGame_InitializeCharacterReq";
                  local_2a8 = (undefined1 **)0x7ff674187eb8;
                  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x2e0,
                                   L"[%s], %s; sent initialize character success ack, tid:0x%I64X, pcId:0x%I64X"
                                  );
                }
              }
            }
            else {
              local_280 = (undefined1 *)CONCAT44(local_280._4_4_,2);
              local_288 = (undefined1 *)CONCAT44(local_288._4_4_,(int)sVar2);
              local_290 = local_1f8[0];
              local_298 = local_200;
              local_2a0 = L"HandleCacheGame_InitializeCharacterReq";
              local_2a8 = (undefined1 **)0x7ff674187eb8;
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x2c6,
                               L"[%s], %s; invalid random store initialization data count, tid:0x%I64X, pcId:0x%I64X, repeatCount:%d, maxRandomStoreCount:%d"
                              );
            }
          }
        }
        goto LAB_7ff6740cf581;
      }
      pwVar7 = L"[%s], %s; too many season contents best record init count";
      uVar6 = 0x299;
    }
LAB_7ff6740cf563:
    local_2a0 = L"HandleCacheGame_InitializeCharacterReq";
    local_2a8 = (undefined1 **)0x7ff674187eb8;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",uVar6,pwVar7);
    local_258[0] = 2;
  }
LAB_7ff6740cf581:
  local_2a0 = L"HandleCacheGame_InitializeCharacterReq";
  local_2a8 = (undefined1 **)0x7ff674187eb8;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x2e8,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_4F5E0  HandleCacheGame_RetrieveClosetItemInfoForTakingReq  size=805 =====

undefined8 HandleCacheGame_RetrieveClosetItemInfoForTakingReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [4];
  undefined2 local_res20 [4];
  undefined4 uVar3;
  undefined4 uVar4;
  short *psVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffff48;
  undefined4 uVar9;
  undefined *local_78;
  short *local_70;
  undefined8 local_68;
  short local_60;
  short local_5e [3];
  undefined8 local_58;
  undefined4 local_50;
  char local_4c;
  char local_4b;
  undefined8 local_48;
  char local_40;
  undefined8 local_38;
  undefined1 local_30;
  
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffff48 >> 0x20);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x2ee,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_RetrieveClosetItemInfoForTakingReq");
  local_res20[0] = 0;
  local_res18[0] = 1;
  local_78 = &DAT_7ff67419ecb0;
  local_70 = (short *)0x0;
  local_68 = 0;
  local_60 = 0;
  local_5e[0] = -1;
  local_58 = 0;
  local_4c = '\0';
  local_48 = 0;
  local_40 = '\0';
  local_38 = 0;
  local_30 = 0;
  psVar5 = local_5e;
  sVar2 = FUN_7ff674132ab0(param_2,"hqqhh",local_res20,&local_70,&local_68,&local_60,psVar5);
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x2fa,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_RetrieveClosetItemInfoForTakingReq");
  }
  else {
    uVar4 = 0x7ff6;
    uVar3 = 0x7ff6;
    psVar5 = local_70;
    uVar7 = local_68;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x2fd,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X, closetGroupId:%d, targetBagPos:%d"
                     ,L"cache packet handler",L"HandleCacheGame_RetrieveClosetItemInfoForTakingReq",
                     local_70,local_68,(int)local_60,(int)local_5e[0]);
    uVar6 = (undefined4)((ulonglong)psVar5 >> 0x20);
    uVar8 = (undefined4)((ulonglong)uVar7 >> 0x20);
    cVar1 = (**(code **)(local_78 + 8))(&local_78,local_res18);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_78 + 0x10))(&local_78,local_res18);
      if (cVar1 != '\0') {
        FUN_7ff674134520(param_1,"hqhhqiQQqcq",0xe8,local_70,CONCAT44(uVar3,(int)local_60),
                         CONCAT44(uVar4,(int)local_5e[0]),local_58,CONCAT44(uVar8,local_50),
                         (int)local_4c,(int)local_4b,local_48,(int)local_40,local_38);
        psVar5 = local_70;
        FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x30c,
                         L"[%s], %s; sent closet item info for taking retrieve success ack, gameTid:0x%I64X, pcId:0x%I64X, closetGroupId:%d, targetBagPos:%d, itemInstanceId:0x%I64X, itemDataId:%d, used:%d, locked:%d, timeLimitType:%d"
                         ,L"cache packet handler",
                         L"HandleCacheGame_RetrieveClosetItemInfoForTakingReq",local_70,local_68,
                         (int)local_60,(int)local_5e[0],local_58,local_50,(int)local_4c,
                         (int)local_4b,(int)local_40);
        goto LAB_7ff6740cf8c0;
      }
    }
    FUN_7ff674134520(param_1,"hqhhE",0xe9,local_70,CONCAT44(uVar3,(int)local_60),
                     CONCAT44(uVar4,(int)local_5e[0]),CONCAT44(uVar6,(int)local_res18[0]));
    psVar5 = local_70;
    FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x310,
                     L"[%s], %s; sent closet item info for taking retrieve failure ack, gameTid:0x%I64X, pcId:0x%I64X, closetGroupId:%d, targetBagPos:%d, failReason:%d"
                     ,L"cache packet handler",L"HandleCacheGame_RetrieveClosetItemInfoForTakingReq",
                     local_70,local_68,(int)local_60,(int)local_5e[0],
                     CONCAT44(uVar9,(int)local_res18[0]));
  }
LAB_7ff6740cf8c0:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x314,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_RetrieveClosetItemInfoForTakingReq",
                   psVar5);
  return 1;
}



// ===== sub_4F910  HandleCacheGame_PutCostumeIntoClosetReq  size=868 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_PutCostumeIntoClosetReq(longlong param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 *puVar2;
  undefined1 auStack_178 [32];
  wchar_t *local_158;
  wchar_t *local_150;
  char local_148 [4];
  undefined2 local_144 [2];
  longlong local_140;
  undefined8 *local_138 [2];
  undefined *local_128;
  undefined4 local_120;
  undefined8 *local_118;
  undefined8 local_110;
  undefined8 local_108;
  undefined4 local_100;
  undefined8 local_f8;
  undefined4 local_f0;
  undefined2 local_ec;
  undefined8 local_e8;
  undefined2 local_e0;
  undefined8 local_d8;
  longlong local_d0;
  undefined8 local_c8;
  undefined *local_b8;
  undefined8 local_b0;
  undefined4 local_a8;
  longlong local_a0;
  undefined4 local_98;
  undefined *local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined4 local_78;
  undefined4 local_5c;
  undefined2 local_58;
  undefined4 local_54;
  ulonglong local_48;
  
  local_c8 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_178;
  local_150 = L"HandleCacheGame_PutCostumeIntoClosetReq";
  local_158 = L"cache packet handler";
  local_140 = param_1;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x31b,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_148[0] = '\0';
  puVar2 = *(undefined8 **)(param_1 + 0xf0);
  local_138[0] = puVar2;
  if (puVar2 == (undefined8 *)0x0) {
    local_88 = 0;
    local_80 = 0;
    local_78 = 0;
    local_90 = &DAT_7ff67419ea30;
    local_5c = 0xffffffff;
    local_b0 = 0;
    local_a8 = 0;
    local_a0 = 0;
    local_98 = 0;
    local_b8 = &DAT_7ff6741df6c0;
    local_58 = 0;
    local_54 = 0;
    puVar2 = (undefined8 *)FUN_7ff674134750(param_1,&local_b8);
    local_b8 = &DAT_7ff6741f2320;
    local_138[0] = puVar2;
    if (local_a0 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))
                (DAT_7ff67421fd50,local_a0,L"source\\PacketUtil.cpp",0x12e);
    }
  }
  cVar1 = FragmentPacketConcatenater__Add___failed__add_failed(puVar2,param_2,local_148);
  if (cVar1 == '\0') {
    local_150 = L"HandleCacheGame_PutCostumeIntoClosetReq";
    local_158 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x327,L"[%s], %s; invalid packet from peer");
    (**(code **)*puVar2)(puVar2);
    local_150 = L"HandleCacheGame_PutCostumeIntoClosetReq";
    local_158 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x32a,L"[%s], %s; <END PACKET HANDLER>");
    return 1;
  }
  if (local_148[0] == '\0') {
    local_150 = L"HandleCacheGame_PutCostumeIntoClosetReq";
    local_158 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x330,L"[%s], %s; <END PACKET HANDLER>");
    return 1;
  }
  local_144[0] = 1;
  local_128 = &DAT_7ff6741cf0a0;
  local_120 = 0xc;
  local_118 = (undefined8 *)0x0;
  local_118 = (undefined8 *)
              (**(code **)(*DAT_7ff67421fd50 + 0x18))
                        (DAT_7ff67421fd50,0x28,L"PropertyTransactionJobContext.cpp");
  if (local_118 == (undefined8 *)0x0) {
    local_118 = (undefined8 *)0x0;
  }
  else {
    *(undefined4 *)((longlong)local_118 + 0xc) = 1;
    *(undefined4 *)(local_118 + 1) = 10;
    local_118[2] = 0;
    *local_118 = &DAT_7ff6741c6ae0;
    local_118[3] = 0;
    *(undefined4 *)(local_118 + 4) = 0;
    *(undefined2 *)((longlong)local_118 + 0x24) = 1;
  }
  local_128 = &DAT_7ff6741cf178;
  local_110 = 0;
  local_108 = 0;
  local_100 = 0;
  local_f8 = 0;
  local_f0 = 0;
  local_ec = 0;
  local_e8 = 0;
  local_e0 = 0;
  local_d8 = 0;
  local_d0 = 0;
  cVar1 = PutCostumeIntoClosetJob__Initialize(&local_128,&local_140,local_138);
  if ((cVar1 != '\0') &&
     ((cVar1 = (**(code **)(local_128 + 8))(&local_128,local_144), cVar1 == '\0' ||
      (cVar1 = (**(code **)(local_128 + 0x10))(&local_128,local_144), cVar1 == '\0')))) {
    PutCostumeIntoClosetJob__ReplyFailure(&local_128,&local_140,local_144);
  }
  if (puVar2 != (undefined8 *)0x0) {
    (**(code **)*puVar2)(puVar2);
  }
  local_150 = L"HandleCacheGame_PutCostumeIntoClosetReq";
  local_158 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x341,L"[%s], %s; <END PACKET HANDLER>");
  local_128 = &DAT_7ff6741cf178;
  if (local_d0 != 0) {
    FUN_7ff674081210(local_d0,L"PropertyTransactionJobContext.cpp",0x43b);
    local_d0 = 0;
  }
  local_128 = &DAT_7ff6741cf0a0;
  if (local_118 != (undefined8 *)0x0) {
    FUN_7ff674081210(local_118,L"PropertyTransactionJobContext.cpp",0x42);
  }
  return 1;
}



// ===== sub_4FC80  HandleCacheGame_TakeCostumeFromClosetReq  size=845 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_TakeCostumeFromClosetReq(longlong param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 *puVar2;
  undefined1 auStack_148 [32];
  wchar_t *local_128;
  wchar_t *local_120;
  char local_118 [4];
  undefined2 local_114 [2];
  longlong local_110;
  undefined8 *local_108;
  undefined *local_100;
  undefined4 local_f8;
  undefined8 *local_f0;
  undefined8 local_e8;
  undefined8 local_e0;
  undefined2 local_d8;
  longlong local_d0;
  undefined8 local_c8;
  undefined *local_b8;
  undefined8 local_b0;
  undefined4 local_a8;
  longlong local_a0;
  undefined4 local_98;
  undefined *local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined4 local_78;
  undefined4 local_5c;
  undefined2 local_58;
  undefined4 local_54;
  ulonglong local_48;
  
  local_c8 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_148;
  local_120 = L"HandleCacheGame_TakeCostumeFromClosetReq";
  local_128 = L"cache packet handler";
  local_110 = param_1;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x347,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_118[0] = '\0';
  puVar2 = *(undefined8 **)(param_1 + 0xf0);
  local_108 = puVar2;
  if (puVar2 == (undefined8 *)0x0) {
    local_88 = 0;
    local_80 = 0;
    local_78 = 0;
    local_90 = &DAT_7ff67419ea30;
    local_5c = 0xffffffff;
    local_b0 = 0;
    local_a8 = 0;
    local_a0 = 0;
    local_98 = 0;
    local_b8 = &DAT_7ff6741df6c0;
    local_58 = 0;
    local_54 = 0;
    puVar2 = (undefined8 *)FUN_7ff674134750(param_1,&local_b8);
    local_b8 = &DAT_7ff6741f2320;
    local_108 = puVar2;
    if (local_a0 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))
                (DAT_7ff67421fd50,local_a0,L"source\\PacketUtil.cpp",0x12e);
    }
  }
  cVar1 = FragmentPacketConcatenater__Add___failed__add_failed(puVar2,param_2,local_118);
  if (cVar1 == '\0') {
    local_120 = L"HandleCacheGame_TakeCostumeFromClosetReq";
    local_128 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x353,L"[%s], %s; invalid packet from peer");
    (**(code **)*puVar2)(puVar2);
    local_120 = L"HandleCacheGame_TakeCostumeFromClosetReq";
    local_128 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x356,L"[%s], %s; <END PACKET HANDLER>");
    return 1;
  }
  if (local_118[0] == '\0') {
    local_120 = L"HandleCacheGame_TakeCostumeFromClosetReq";
    local_128 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x35c,L"[%s], %s; <END PACKET HANDLER>");
    return 1;
  }
  local_114[0] = 1;
  local_100 = &DAT_7ff6741cf0a0;
  local_f8 = 0xd;
  local_f0 = (undefined8 *)0x0;
  local_f0 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x28,L"PropertyTransactionJobContext.cpp");
  if (local_f0 == (undefined8 *)0x0) {
    local_f0 = (undefined8 *)0x0;
  }
  else {
    *(undefined4 *)((longlong)local_f0 + 0xc) = 1;
    *(undefined4 *)(local_f0 + 1) = 10;
    local_f0[2] = 0;
    *local_f0 = &DAT_7ff6741c6ae0;
    local_f0[3] = 0;
    *(undefined4 *)(local_f0 + 4) = 0;
    *(undefined2 *)((longlong)local_f0 + 0x24) = 1;
  }
  local_100 = &DAT_7ff6741cf190;
  local_e8 = 0;
  local_e0 = 0;
  local_d8 = 0;
  local_d0 = 0;
  cVar1 = TakeCostumeFromClosetJob__Initialize(&local_100,&local_110,&local_108);
  if ((cVar1 != '\0') &&
     ((cVar1 = (**(code **)(local_100 + 8))(&local_100,local_114), cVar1 == '\0' ||
      (cVar1 = (**(code **)(local_100 + 0x10))(&local_100,local_114), cVar1 == '\0')))) {
    TakeCostumeFromClosetJob__ReplyFailure(&local_100,&local_110,local_114);
  }
  if (puVar2 != (undefined8 *)0x0) {
    (**(code **)*puVar2)(puVar2);
  }
  local_120 = L"HandleCacheGame_TakeCostumeFromClosetReq";
  local_128 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x36d,L"[%s], %s; <END PACKET HANDLER>");
  local_100 = &DAT_7ff6741cf190;
  if (local_d0 != 0) {
    FUN_7ff674081210(local_d0,L"PropertyTransactionJobContext.cpp",0x4cb);
    local_d0 = 0;
  }
  local_100 = &DAT_7ff6741cf0a0;
  if (local_f0 != (undefined8 *)0x0) {
    FUN_7ff674081210(local_f0,L"PropertyTransactionJobContext.cpp",0x42);
  }
  return 1;
}



// ===== sub_4FFD0  HandleCacheGame_LoadCharacterReq  size=3412 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_LoadCharacterReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  longlong lVar3;
  undefined8 uVar4;
  undefined1 auStack_2d8 [32];
  wchar_t *local_2b8;
  wchar_t *local_2b0;
  undefined8 local_2a8;
  longlong local_2a0;
  undefined8 local_298;
  short local_288 [4];
  longlong local_280;
  undefined8 local_278;
  undefined2 local_270 [4];
  undefined8 local_268;
  undefined4 local_260 [2];
  undefined *local_258;
  longlong local_250;
  undefined8 local_248;
  undefined8 local_240;
  undefined8 local_238;
  undefined *local_228;
  longlong local_220;
  undefined8 local_218;
  undefined8 local_210;
  undefined8 local_208;
  undefined *local_1f8;
  longlong local_1f0;
  undefined8 local_1e8;
  undefined8 local_1e0;
  undefined8 local_1d8;
  undefined *local_1c8;
  longlong local_1c0;
  undefined8 local_1b8;
  undefined8 local_1b0;
  undefined8 local_1a8;
  undefined *local_198;
  longlong local_190;
  undefined8 local_188;
  undefined8 local_180;
  undefined8 local_178;
  undefined *local_168;
  longlong local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 local_148;
  undefined8 local_138;
  undefined1 local_128 [8];
  longlong *local_120;
  undefined8 local_118;
  undefined1 local_e0 [168];
  ulonglong local_38;
  
  local_138 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_2d8;
  local_2b0 = L"HandleCacheGame_LoadCharacterReq";
  local_2b8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x373,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_270[0] = 0;
  local_278 = 0;
  local_280 = 0;
  local_288[0] = 1;
  local_268 = 0;
  local_2b8 = (wchar_t *)&local_280;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff674179fdc,local_270,&local_278);
  if (sVar2 == 0) {
    local_2b0 = L"HandleCacheGame_LoadCharacterReq";
    local_2b8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x382,L"[%s], %s; failed to decompose packet");
    local_288[0] = 2;
  }
  else {
    local_2a0 = local_280;
    local_2a8 = local_278;
    local_2b0 = L"HandleCacheGame_LoadCharacterReq";
    local_2b8 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x386,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X");
    if (local_280 == 0) {
      local_2a0 = 0;
      local_2a8 = local_278;
      local_2b0 = L"HandleCacheGame_LoadCharacterReq";
      local_2b8 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x38a,
                       L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X");
      local_288[0] = 0x16;
    }
    else {
      lVar3 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0));
      if (lVar3 == 0) {
        cVar1 = FUN_7ff674121b10(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),local_280);
        if (cVar1 == '\0') {
          local_2a0 = local_280;
          local_2a8 = local_278;
          local_2b0 = L"HandleCacheGame_LoadCharacterReq";
          local_2b8 = L"cache packet handler";
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x397,
                           L"[%s], %s; failed to load character, gameTid:0x%I64X, pcId:0x%I64X");
          local_288[0] = 0x18;
          goto LAB_7ff6740d0c5d;
        }
        local_260[0] = 0;
        cVar1 = CacheDB__RetrieveGuildMember(local_260,local_280,&local_268);
        if (cVar1 == '\0') {
          local_2a0 = local_280;
          local_2a8 = CONCAT44(local_2a8._4_4_,local_260[0]);
          local_2b0 = L"HandleCacheGame_LoadCharacterReq";
          local_2b8 = L"cache packet handler";
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x39f,
                           L"[%s], %s; failed to retrieve guild member, dbRetValue:%d, pcId:0x%I64X"
                          );
          local_288[0] = 0x18;
        }
        else {
          FUN_7ff674120390(local_128,0x1a,
                           "hiqqqbCcCqb;;Cchiiiiiiii;Cchhihis;Chhcccccccccccccccccccc;Cqhh;Cch;CqicqqCihi;;"
                          );
          FUN_7ff674132240(&local_120,local_e0);
          local_2b8 = (wchar_t *)local_268;
          sVar2 = FUN_7ff674097190(local_128,3,local_278,local_280);
          if (sVar2 == 0) {
            local_298 = local_268;
            local_2a0 = local_280;
            local_2a8 = local_278;
            local_2b0 = L"HandleCacheGame_LoadCharacterReq";
            local_2b8 = L"cache packet handler";
            FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x3aa,
                             L"[%s], %s; failed to compose character data packet, gameTid:0x%I64X, pcId:0x%I64X, guildId:0x%I64X"
                            );
            local_288[0] = 2;
          }
          else {
            lVar3 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),local_280);
            if (lVar3 == 0) {
              local_298 = local_268;
              local_2a0 = local_280;
              local_2a8 = local_278;
              local_2b0 = L"HandleCacheGame_LoadCharacterReq";
              local_2b8 = L"cache packet handler";
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x3b1,
                               L"[%s], %s; no such pc; unloaded before load success response, gameTid:0x%I64X, pcId:0x%I64X, guildId:0x%I64X"
                              );
              local_288[0] = 0x19;
            }
            else {
              cVar1 = PcCache__FetchGameSyncPcData(lVar3,local_128);
              if (cVar1 == '\0') {
                local_298 = local_268;
                local_2a0 = local_280;
                local_2a8 = local_278;
                local_2b0 = L"HandleCacheGame_LoadCharacterReq";
                local_2b8 = L"cache packet handler";
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x3b7,
                                 L"[%s], %s; failed to compose character data packet, gameTid:0x%I64X, pcId:0x%I64X, guildId:0x%I64X"
                                );
                local_288[0] = 2;
              }
              else {
                local_258 = &DAT_7ff6741c3c60;
                local_248 = 0;
                local_240 = 0;
                local_238 = 0;
                local_250 = local_280;
                cVar1 = LoadSeasonContentsCombatRecordJob__verifyParameter(&local_258,local_288);
                if (cVar1 != '\0') {
                  cVar1 = (**(code **)(local_258 + 0x10))(&local_258,local_288);
                  if (cVar1 != '\0') {
                    cVar1 = FUN_7ff674100fe0(&local_258,local_128);
                    if (cVar1 == '\0') {
                      local_2b0 = L"HandleCacheGame_LoadCharacterReq";
                      local_2b8 = L"cache packet handler";
                      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x3c7,
                                       L"[%s], %s; failed to compose load season contents combat record"
                                      );
                      local_288[0] = 2;
                      FUN_7ff674100f30(&local_258);
                      goto LAB_7ff6740d0c1f;
                    }
                    local_228 = &DAT_7ff6741c3c78;
                    local_218 = 0;
                    local_210 = 0;
                    local_208 = 0;
                    local_220 = local_280;
                    cVar1 = LoadSeasonContentsTimeAttackRecordJob__verifyParameter
                                      (&local_228,local_288);
                    if (cVar1 != '\0') {
                      cVar1 = (**(code **)(local_228 + 0x10))(&local_228,local_288);
                      if (cVar1 != '\0') {
                        cVar1 = FUN_7ff674102060(&local_228,local_128);
                        if (cVar1 == '\0') {
                          local_2b0 = L"HandleCacheGame_LoadCharacterReq";
                          local_2b8 = L"cache packet handler";
                          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x3d7,
                                           L"[%s], %s; failed to compose load season time attack combat record"
                                          );
                          local_288[0] = 2;
                          FUN_7ff674101fb0(&local_228);
                          FUN_7ff674100f30(&local_258);
                          goto LAB_7ff6740d0c1f;
                        }
                        local_1f8 = &DAT_7ff6741c3c90;
                        local_1e8 = 0;
                        local_1e0 = 0;
                        local_1d8 = 0;
                        local_1f0 = local_280;
                        cVar1 = LoadDuelBotTrainingRoomScoreJob__verifyParameter
                                          (&local_1f8,local_288);
                        if (cVar1 != '\0') {
                          cVar1 = (**(code **)(local_1f8 + 0x10))(&local_1f8,local_288);
                          if (cVar1 != '\0') {
                            cVar1 = FUN_7ff674104e00(&local_1f8,local_128);
                            if (cVar1 == '\0') {
                              local_2a0 = local_280;
                              local_2a8 = local_278;
                              local_2b0 = L"HandleCacheGame_LoadCharacterReq";
                              local_2b8 = L"cache packet handler";
                              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",999,
                                               L"[%s], %s; failed to compose load duel bot training room score, gameTid:0x%I64X, pcId:0x%I64X"
                                              );
                              local_288[0] = 2;
                              FUN_7ff674104d50(&local_1f8);
                              FUN_7ff674101fb0(&local_228);
                              FUN_7ff674100f30(&local_258);
                              goto LAB_7ff6740d0c1f;
                            }
                            local_1c8 = &DAT_7ff6741c3cd8;
                            local_1b8 = 0;
                            local_1b0 = 0;
                            local_1a8 = 0;
                            local_1c0 = local_280;
                            cVar1 = LoadCompletedAchievementRewardJob__verifyParameter
                                              (&local_1c8,local_288);
                            if (cVar1 != '\0') {
                              cVar1 = (**(code **)(local_1c8 + 0x10))(&local_1c8,local_288);
                              if (cVar1 != '\0') {
                                cVar1 = FUN_7ff674106fd0(&local_1c8,local_128);
                                if (cVar1 == '\0') {
                                  local_2a0 = local_280;
                                  local_2a8 = local_278;
                                  local_2b0 = L"HandleCacheGame_LoadCharacterReq";
                                  local_2b8 = L"cache packet handler";
                                  FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x3f7,
                                                                                                      
                                                  L"[%s], %s; failed to compose completed achievement reward job, gameTid:0x%I64X, pcId:0x%I64X"
                                                  );
                                  local_288[0] = 2;
                                  FUN_7ff674106e10(&local_1c8);
                                  FUN_7ff674104d50(&local_1f8);
                                  FUN_7ff674101fb0(&local_228);
                                  FUN_7ff674100f30(&local_258);
                                  goto LAB_7ff6740d0c1f;
                                }
                                local_198 = &DAT_7ff6741c3cf0;
                                local_188 = 0;
                                local_180 = 0;
                                local_178 = 0;
                                local_190 = local_280;
                                cVar1 = LoadCraftUnionJob__verifyParameter(&local_198,local_288);
                                if (cVar1 != '\0') {
                                  cVar1 = (**(code **)(local_198 + 0x10))(&local_198,local_288);
                                  if (cVar1 != '\0') {
                                    cVar1 = FUN_7ff6741071e0(&local_198,local_128);
                                    if (cVar1 == '\0') {
                                      local_2a0 = local_280;
                                      local_2a8 = local_278;
                                      local_2b0 = L"HandleCacheGame_LoadCharacterReq";
                                      local_2b8 = L"cache packet handler";
                                      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x407,
                                                                                                              
                                                  L"[%s], %s; failed to load craft union, gameTid:0x%I64X, pcId:0x%I64X"
                                                  );
                                      local_288[0] = 2;
                                      FUN_7ff674107130(&local_198);
                                      FUN_7ff674106e10(&local_1c8);
                                      FUN_7ff674104d50(&local_1f8);
                                      FUN_7ff674101fb0(&local_228);
                                      FUN_7ff674100f30(&local_258);
                                    }
                                    else {
                                      local_168 = &DAT_7ff6741c3d38;
                                      local_158 = 0;
                                      local_150 = 0;
                                      local_148 = 0;
                                      local_160 = local_280;
                                      cVar1 = LoadCraftListJob__verifyParameter
                                                        (&local_168,local_288);
                                      if (cVar1 != '\0') {
                                        cVar1 = (**(code **)(local_168 + 0x10))
                                                          (&local_168,local_288);
                                        if (cVar1 != '\0') {
                                          cVar1 = FUN_7ff674107fa0(&local_168,local_128);
                                          if (cVar1 != '\0') {
                                            if (local_120 != (longlong *)0x0) {
                                              (**(code **)(*local_120 + 8))(local_120,local_118);
                                            }
                                            FUN_7ff674134550(param_1,&local_120);
                                            local_298 = local_268;
                                            local_2a0 = local_280;
                                            local_2a8 = local_278;
                                            local_2b0 = L"HandleCacheGame_LoadCharacterReq";
                                            local_2b8 = L"cache packet handler";
                                            FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x41f,
                                                                                                                          
                                                  L"[%s], %s; sent load character ok ack, gameTid:0x%I64X, pcId:0x%I64X, guildId:0x%I64X"
                                                  );
                                            FUN_7ff674081210(lVar3,L"CachePacketHandler.cpp",0x422);
                                            FUN_7ff674107ef0(&local_168);
                                            FUN_7ff674107130(&local_198);
                                            FUN_7ff674106e10(&local_1c8);
                                            FUN_7ff674104d50(&local_1f8);
                                            FUN_7ff674101fb0(&local_228);
                                            FUN_7ff674100f30(&local_258);
                                            FUN_7ff674132010(&local_120);
                                            uVar4 = 0x425;
                                            goto LAB_7ff6740d0cd7;
                                          }
                                          local_2a0 = local_280;
                                          local_2a8 = local_278;
                                          local_2b0 = L"HandleCacheGame_LoadCharacterReq";
                                          local_2b8 = L"cache packet handler";
                                          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x417,
                                                                                                                      
                                                  L"[%s], %s; failed to load craft list, gameTid:0x%I64X, pcId:0x%I64X"
                                                  );
                                          local_288[0] = 2;
                                          FUN_7ff674107ef0(&local_168);
                                          FUN_7ff674107130(&local_198);
                                          FUN_7ff674106e10(&local_1c8);
                                          FUN_7ff674104d50(&local_1f8);
                                          FUN_7ff674101fb0(&local_228);
                                          FUN_7ff674100f30(&local_258);
                                          goto LAB_7ff6740d0c1f;
                                        }
                                      }
                                      local_2a0 = local_280;
                                      local_2a8 = local_278;
                                      local_2b0 = L"HandleCacheGame_LoadCharacterReq";
                                      local_2b8 = L"cache packet handler";
                                      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x411,
                                                                                                              
                                                  L"[%s], %s; failed to load craft list, gameTid:0x%I64X, pcId:0x%I64X"
                                                  );
                                      local_288[0] = 2;
                                      FUN_7ff674107ef0(&local_168);
                                      FUN_7ff674107130(&local_198);
                                      FUN_7ff674106e10(&local_1c8);
                                      FUN_7ff674104d50(&local_1f8);
                                      FUN_7ff674101fb0(&local_228);
                                      FUN_7ff674100f30(&local_258);
                                    }
                                    goto LAB_7ff6740d0c1f;
                                  }
                                }
                                local_2a0 = local_280;
                                local_2a8 = local_278;
                                local_2b0 = L"HandleCacheGame_LoadCharacterReq";
                                local_2b8 = L"cache packet handler";
                                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x401,
                                                 L"[%s], %s; failed to load craft union, gameTid:0x%I64X, pcId:0x%I64X"
                                                );
                                local_288[0] = 2;
                                FUN_7ff674107130(&local_198);
                                FUN_7ff674106e10(&local_1c8);
                                FUN_7ff674104d50(&local_1f8);
                                FUN_7ff674101fb0(&local_228);
                                FUN_7ff674100f30(&local_258);
                                goto LAB_7ff6740d0c1f;
                              }
                            }
                            local_2a0 = local_280;
                            local_2a8 = local_278;
                            local_2b0 = L"HandleCacheGame_LoadCharacterReq";
                            local_2b8 = L"cache packet handler";
                            FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x3f1,
                                             L"[%s], %s; failed to load completed achievement reward job, gameTid:0x%I64X, pcId:0x%I64X"
                                            );
                            local_288[0] = 2;
                            FUN_7ff674106e10(&local_1c8);
                            FUN_7ff674104d50(&local_1f8);
                            FUN_7ff674101fb0(&local_228);
                            FUN_7ff674100f30(&local_258);
                            goto LAB_7ff6740d0c1f;
                          }
                        }
                        local_2a0 = local_280;
                        local_2a8 = local_278;
                        local_2b0 = L"HandleCacheGame_LoadCharacterReq";
                        local_2b8 = L"cache packet handler";
                        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x3e1,
                                         L"[%s], %s; failed to load duel bot training room score, gameTid:0x%I64X, pcId:0x%I64X"
                                        );
                        local_288[0] = 2;
                        FUN_7ff674104d50(&local_1f8);
                        FUN_7ff674101fb0(&local_228);
                        FUN_7ff674100f30(&local_258);
                        goto LAB_7ff6740d0c1f;
                      }
                    }
                    local_2a0 = local_280;
                    local_2a8 = local_278;
                    local_2b0 = L"HandleCacheGame_LoadCharacterReq";
                    local_2b8 = L"cache packet handler";
                    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x3d1,
                                     L"[%s], %s; failed to load season contents time attack record, gameTid:0x%I64X, pcId:0x%I64X"
                                    );
                    local_288[0] = 2;
                    FUN_7ff674101fb0(&local_228);
                    FUN_7ff674100f30(&local_258);
                    goto LAB_7ff6740d0c1f;
                  }
                }
                local_2a0 = local_280;
                local_2a8 = local_278;
                local_2b0 = L"HandleCacheGame_LoadCharacterReq";
                local_2b8 = L"cache packet handler";
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x3c1,
                                 L"[%s], %s; failed to load season contents combat record, gameTid:0x%I64X, pcId:0x%I64X"
                                );
                local_288[0] = 2;
                FUN_7ff674100f30(&local_258);
              }
            }
          }
LAB_7ff6740d0c1f:
          FUN_7ff674132010(&local_120);
        }
        FUN_7ff674121cd0(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),local_280);
      }
      else {
        local_2a0 = local_280;
        local_2a8 = local_278;
        local_2b0 = L"HandleCacheGame_LoadCharacterReq";
        local_2b8 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x391,
                         L"[%s], %s; character already loaded, gameTid:0x%I64X, pcId:0x%I64X");
        local_288[0] = 0x17;
      }
      if (lVar3 != 0) {
        FUN_7ff674081210(lVar3,L"CachePacketHandler.cpp",0x42c);
      }
    }
  }
LAB_7ff6740d0c5d:
  local_2b0 = (wchar_t *)CONCAT44(local_2b0._4_4_,(int)local_288[0]);
  local_2b8 = (wchar_t *)local_280;
  FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x1b,local_278);
  local_298 = CONCAT44(local_298._4_4_,(int)local_288[0]);
  local_2a0 = local_280;
  local_2a8 = local_278;
  local_2b0 = L"HandleCacheGame_LoadCharacterReq";
  local_2b8 = L"cache packet handler";
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x42f,
                   L"[%s], %s; sent load character failure ack, gameTid:0x%I64X, pcId:0x%I64X, failReason:%d"
                  );
  uVar4 = 0x431;
LAB_7ff6740d0cd7:
  local_2b0 = L"HandleCacheGame_LoadCharacterReq";
  local_2b8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",uVar4,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_50D30  HandleCacheGame_UnloadCharacterReq  size=628 =====

undefined8 HandleCacheGame_UnloadCharacterReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [4];
  undefined2 local_res20 [4];
  undefined4 uVar3;
  undefined *local_40;
  undefined8 local_38;
  undefined8 local_30;
  
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x437,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_UnloadCharacterReq");
  local_res20[0] = 0;
  local_res18[0] = 1;
  local_40 = &DAT_7ff67419eb48;
  local_38 = 0;
  local_30 = 0;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff674179fdc,local_res20,&local_38,&local_30);
  if (sVar2 == 0) {
    uVar3 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x441,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_UnloadCharacterReq");
    local_res18[0] = 2;
  }
  else {
    uVar3 = 0x7ff6;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x445,
                     L"[%s], %s; decomposed packet, tid:0x%I64X, pcId:0x%I64X",
                     L"cache packet handler",L"HandleCacheGame_UnloadCharacterReq",local_38,local_30
                    );
    cVar1 = (**(code **)(local_40 + 8))(&local_40,local_res18);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_40 + 0x10))(&local_40,local_res18), cVar1 != '\0')) {
      FUN_7ff674134520(param_1,&DAT_7ff674179fdc,0x1d,local_38,local_30);
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",1099,
                       L"[%s], %s; sent unload character success ack, tid:0x%I64X, pcId:0x%I64X",
                       L"cache packet handler",L"HandleCacheGame_UnloadCharacterReq",local_38,
                       local_30);
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x44d,L"[%s], %s; <END PACKET HANDLER>",
                       L"cache packet handler",L"HandleCacheGame_UnloadCharacterReq");
      return 1;
    }
  }
  FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x1e,local_38,local_30,
                   CONCAT44(uVar3,(int)local_res18[0]));
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x452,
                   L"[%s], %s; sent unload character failure ack, tid:0x%I64X, pcId:0x%I64X, failReason:%d"
                   ,L"cache packet handler",L"HandleCacheGame_UnloadCharacterReq",local_38,local_30,
                   (int)local_res18[0]);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x454,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_UnloadCharacterReq");
  return 1;
}



// ===== sub_50FB0  HandleCacheGame_RetrieveCharacterInfoReq  size=749 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_RetrieveCharacterInfoReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_118 [32];
  wchar_t *local_f8;
  wchar_t *local_f0;
  char *local_e8;
  undefined8 *local_e0;
  int local_d8;
  undefined8 local_d0;
  int local_c8;
  short local_b8 [2];
  undefined2 local_b4 [2];
  undefined8 local_b0;
  undefined *local_a8;
  char *local_a0;
  undefined8 local_98;
  undefined8 local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined2 local_58;
  char local_56 [6];
  undefined8 local_50;
  short local_48;
  undefined1 local_46;
  ulonglong local_38;
  
  local_b0 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_118;
  local_f0 = L"HandleCacheGame_RetrieveCharacterInfoReq";
  local_f8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x45a,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_b4[0] = 0;
  local_b8[0] = 1;
  local_a8 = &DAT_7ff67419eb60;
  local_a0 = (char *)0x0;
  local_56[0] = '\0';
  local_50 = 0;
  local_48 = 0;
  local_46 = 0;
  local_98 = 0;
  local_90 = 0;
  local_88 = 0;
  local_80 = 0;
  local_78 = 0;
  local_70 = 0;
  local_68 = 0;
  local_60 = 0;
  local_58 = 0;
  local_e8 = local_56;
  local_f0 = (wchar_t *)0x21;
  local_f8 = (wchar_t *)&local_98;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff67418b0e4,local_b4,&local_a0);
  if (sVar2 == 0) {
    local_f0 = L"HandleCacheGame_RetrieveCharacterInfoReq";
    local_f8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x465,L"[%s], %s; failed to decompose packet");
  }
  else {
    local_d8 = (int)local_56[0];
    local_e0 = &local_98;
    local_e8 = local_a0;
    local_f0 = L"HandleCacheGame_RetrieveCharacterInfoReq";
    local_f8 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x468,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, characterName:%s, searchPurpose:%d"
                    );
    cVar1 = (**(code **)(local_a8 + 8))(&local_a8,local_b8);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_a8 + 0x10))(&local_a8,local_b8);
      if (cVar1 != '\0') {
        local_e0 = (undefined8 *)CONCAT44(local_e0._4_4_,(int)local_48);
        local_e8 = (char *)local_50;
        local_f0 = (wchar_t *)CONCAT44(local_f0._4_4_,(int)local_56[0]);
        local_f8 = (wchar_t *)&local_98;
        FUN_7ff674134520(param_1,"hqsQqh",0x20,local_a0);
        local_c8 = (int)local_48;
        local_d8 = (int)local_56[0];
        local_d0 = local_50;
        local_e0 = &local_98;
        local_e8 = local_a0;
        local_f0 = L"HandleCacheGame_RetrieveCharacterInfoReq";
        local_f8 = L"cache packet handler";
        FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x46c,
                         L"[%s], %s; sent character info retrieve success ack, gameTid:0x%I64X, characterName:%s, searchPurpose:%d, pcId:0x%I64X, worldId:%d"
                        );
        goto LAB_7ff6740d124c;
      }
    }
    local_e8 = (char *)CONCAT44(local_e8._4_4_,(int)local_b8[0]);
    local_f0 = (wchar_t *)CONCAT44(local_f0._4_4_,(int)local_56[0]);
    local_f8 = (wchar_t *)&local_98;
    FUN_7ff674134520(param_1,"hqsQE",0x21,local_a0);
    local_d8 = (int)local_56[0];
    local_d0 = CONCAT44(local_d0._4_4_,(int)local_b8[0]);
    local_e0 = &local_98;
    local_e8 = local_a0;
    local_f0 = L"HandleCacheGame_RetrieveCharacterInfoReq";
    local_f8 = L"cache packet handler";
    FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x470,
                     L"[%s], %s; sent character info retrieve failure ack, gameTid:0x%I64X, characterName:%s, searchPurpose:%d, failReason:%d"
                    );
  }
LAB_7ff6740d124c:
  local_f0 = L"HandleCacheGame_RetrieveCharacterInfoReq";
  local_f8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x474,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_512A0  HandleCacheGame_RetrieveBuilderRightReq  size=740 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_RetrieveBuilderRightReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_f8 [32];
  wchar_t *local_d8;
  wchar_t *local_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined8 *local_b8;
  int local_b0;
  short local_a8 [2];
  undefined2 local_a4 [2];
  undefined8 local_a0;
  undefined *local_98;
  undefined8 local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined8 local_48;
  undefined4 local_40;
  undefined1 local_3c;
  ulonglong local_38;
  
  local_a0 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_f8;
  local_d0 = L"HandleCacheGame_RetrieveBuilderRightReq";
  local_d8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x47a,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_a4[0] = 0;
  local_a8[0] = 1;
  local_98 = &DAT_7ff67419eb78;
  local_90 = 0;
  local_88 = 0;
  local_3c = 0;
  local_80 = 0;
  local_78 = 0;
  local_70 = 0;
  local_68 = 0;
  local_60 = 0;
  local_58 = 0;
  local_50 = 0;
  local_48 = 0;
  local_40 = 0;
  local_d8 = (wchar_t *)&local_88;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff674179fdc,local_a4,&local_90);
  if (sVar2 == 0) {
    local_d0 = L"HandleCacheGame_RetrieveBuilderRightReq";
    local_d8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x484,L"[%s], %s; failed to decompose packet");
    local_a8[0] = 2;
  }
  else {
    local_c0 = local_88;
    local_c8 = local_90;
    local_d0 = L"HandleCacheGame_RetrieveBuilderRightReq";
    local_d8 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x488,
                     L"[%s], %s; decomposed packet, tid:0x%I64X, pcId:0x%I64X");
    cVar1 = (**(code **)(local_98 + 8))(&local_98,local_a8);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_98 + 0x10))(&local_98,local_a8), cVar1 != '\0')) {
      local_c8 = CONCAT44(local_c8._4_4_,(int)local_40._2_2_);
      local_d0 = (wchar_t *)&local_80;
      local_d8 = (wchar_t *)local_88;
      FUN_7ff674134520(param_1,"hqqsh",0x23,local_90);
      local_b0 = (int)local_40._2_2_;
      local_b8 = &local_80;
      local_c0 = local_88;
      local_c8 = local_90;
      local_d0 = L"HandleCacheGame_RetrieveBuilderRightReq";
      local_d8 = L"cache packet handler";
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x48e,
                       L"[%s], %s; sent builder right retrieve success ack, tid:0x%I64X, pcId:0x%I64X, characterName:%s, builderRight:%d"
                      );
      local_d0 = L"HandleCacheGame_RetrieveBuilderRightReq";
      local_d8 = L"cache packet handler";
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x490,L"[%s], %s; <END PACKET HANDLER>");
      return 1;
    }
  }
  local_d0 = (wchar_t *)CONCAT44(local_d0._4_4_,(int)local_a8[0]);
  local_d8 = (wchar_t *)local_88;
  FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x24,local_90);
  local_b8 = (undefined8 *)CONCAT44(local_b8._4_4_,(int)local_a8[0]);
  local_c0 = local_88;
  local_c8 = local_90;
  local_d0 = L"HandleCacheGame_RetrieveBuilderRightReq";
  local_d8 = L"cache packet handler";
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x495,
                   L"[%s], %s; sent builder right retrieve failure ack, tid:0x%I64X, pcId:0x%I64X, failReason:%d"
                  );
  local_d0 = L"HandleCacheGame_RetrieveBuilderRightReq";
  local_d8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x497,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_51F60  HandleCacheGame_CancelPawnReq  size=887 =====

undefined8 HandleCacheGame_CancelPawnReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined8 uVar3;
  undefined2 local_res18 [4];
  undefined4 local_res20 [2];
  undefined4 uVar4;
  undefined4 uVar6;
  undefined8 uVar5;
  char *pcVar7;
  longlong lVar8;
  longlong lVar9;
  undefined8 in_stack_ffffffffffffff90;
  undefined4 uVar11;
  longlong lVar10;
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar13;
  longlong lVar12;
  undefined8 local_58;
  undefined8 local_50;
  longlong local_48;
  longlong local_40;
  char local_38 [8];
  longlong local_30;
  
  uVar13 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x514,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_CancelPawnReq");
  pcVar7 = local_38;
  local_res18[0] = 0;
  local_58 = 0;
  local_50 = 0;
  local_48 = 0;
  local_40 = 0;
  local_38[0] = '\0';
  local_30 = 0;
  sVar2 = FUN_7ff674132ab0(param_2,"hqqqqcq",local_res18,&local_58,&local_50,&local_48,&local_40,
                           pcVar7,&local_30);
  uVar6 = (undefined4)((ulonglong)pcVar7 >> 0x20);
  if (sVar2 == 0) {
    uVar4 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x523,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_CancelPawnReq");
    sVar2 = 2;
  }
  else {
    uVar3 = CONCAT44(uVar11,(int)local_38[0]);
    uVar5 = local_58;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x527,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, pawnId:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X"
                     ,L"cache packet handler",L"HandleCacheGame_CancelPawnReq",local_58,local_48,
                     local_40,uVar3,local_30);
    uVar11 = (undefined4)((ulonglong)uVar3 >> 0x20);
    uVar6 = (undefined4)((ulonglong)uVar5 >> 0x20);
    if ((((local_48 < 1) || (local_40 < 1)) || (6 < (byte)(local_38[0] - 1U))) || (local_30 < 1)) {
      uVar4 = 0x7ff6;
      lVar8 = local_48;
      lVar9 = local_30;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x52e,
                       L"[%s], %s; invalid parameter, gameTid:0x%I64X, pawnId:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X"
                       ,L"cache packet handler",L"HandleCacheGame_CancelPawnReq",local_58,local_48,
                       local_40,CONCAT44(uVar11,(int)local_38[0]),local_30);
      uVar6 = (undefined4)((ulonglong)lVar8 >> 0x20);
      uVar13 = (undefined4)((ulonglong)lVar9 >> 0x20);
      sVar2 = 0x23;
    }
    else {
      local_res20[0] = 0;
      cVar1 = CacheDB__CancelPawn(local_res20,&local_48);
      if (cVar1 != '\0') {
        FUN_7ff674134520(param_1,&DAT_7ff674179fdc,0x29,local_58,local_50);
        lVar10 = CONCAT44(uVar11,(int)local_38[0]);
        uVar5 = local_58;
        lVar8 = local_48;
        lVar9 = local_40;
        lVar12 = local_30;
        FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x53e,
                         L"[%s], %s; sent pawn cancellation success ack, gameTid:0x%I64X, pawnId:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X"
                         ,L"cache packet handler",L"HandleCacheGame_CancelPawnReq",local_58,local_48
                         ,local_40,lVar10,local_30);
        uVar3 = 0x540;
        goto LAB_7ff6740d2297;
      }
      uVar4 = 0x7ff6;
      lVar8 = local_48;
      lVar9 = local_30;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x535,
                       L"[%s], %s; failed to cancel pawn, dbRetValue:%d, pawnId:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X"
                       ,L"cache packet handler",L"HandleCacheGame_CancelPawnReq",
                       CONCAT44(uVar6,local_res20[0]),local_48,local_40,
                       CONCAT44(uVar11,(int)local_38[0]),local_30);
      uVar6 = (undefined4)((ulonglong)lVar8 >> 0x20);
      uVar13 = (undefined4)((ulonglong)lVar9 >> 0x20);
      sVar2 = 3;
    }
  }
  FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x2a,local_58,local_50,CONCAT44(uVar4,(int)sVar2));
  lVar12 = CONCAT44(uVar13,(int)local_38[0]);
  lVar8 = CONCAT44(uVar6,(int)sVar2);
  uVar5 = local_58;
  lVar9 = local_48;
  lVar10 = local_40;
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x546,
                   L"[%s], %s; sent pawn cancellation failure ack, gameTid:0x%I64X, failReason:%d, pawnId:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X"
                   ,L"cache packet handler",L"HandleCacheGame_CancelPawnReq",local_58,lVar8,local_48
                   ,local_40,lVar12,local_30);
  uVar3 = 0x548;
LAB_7ff6740d2297:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",uVar3,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_CancelPawnReq",uVar5,lVar8,lVar9,lVar10
                   ,lVar12);
  return 1;
}



// ===== sub_522E0  HandleCacheGame_AddPawnMoneyReq  size=925 =====

undefined8 HandleCacheGame_AddPawnMoneyReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined8 uVar3;
  undefined2 local_res18 [4];
  undefined4 local_res20 [2];
  undefined4 uVar4;
  undefined4 uVar6;
  undefined8 uVar5;
  char *pcVar7;
  longlong lVar8;
  longlong *plVar9;
  undefined4 uVar11;
  longlong lVar10;
  undefined8 in_stack_ffffffffffffff80;
  longlong lVar12;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar15;
  undefined8 uVar13;
  longlong lVar14;
  undefined8 in_stack_ffffffffffffff90;
  undefined4 uVar17;
  longlong lVar16;
  undefined8 local_58;
  longlong local_50;
  char local_48 [8];
  longlong local_40;
  char local_38 [8];
  longlong local_30;
  
  uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffff80 >> 0x20);
  uVar17 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  uVar15 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x54e,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_AddPawnMoneyReq");
  plVar9 = &local_30;
  pcVar7 = local_38;
  local_res18[0] = 0;
  local_58 = 0;
  local_50 = 0;
  local_48[0] = '\0';
  local_40 = 0;
  local_38[0] = '\0';
  local_30 = 0;
  sVar2 = FUN_7ff674132ab0(param_2,"hqqcqQq",local_res18,&local_58,&local_50,local_48,&local_40,
                           pcVar7,plVar9);
  uVar6 = (undefined4)((ulonglong)pcVar7 >> 0x20);
  if (sVar2 == 0) {
    uVar4 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x55c,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_AddPawnMoneyReq");
    sVar2 = 2;
  }
  else {
    uVar13 = CONCAT44(uVar15,(int)local_38[0]);
    uVar3 = CONCAT44((int)((ulonglong)plVar9 >> 0x20),(int)local_48[0]);
    uVar5 = local_58;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x560,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, moneyAmount:%I64d"
                     ,L"cache packet handler",L"HandleCacheGame_AddPawnMoneyReq",local_58,local_50,
                     uVar3,local_40,uVar13,local_30);
    uVar11 = (undefined4)((ulonglong)uVar3 >> 0x20);
    uVar15 = (undefined4)((ulonglong)uVar13 >> 0x20);
    uVar6 = (undefined4)((ulonglong)uVar5 >> 0x20);
    if ((((local_50 < 1) || (local_48[0] != '\x02')) || (local_40 < 1)) ||
       ((local_38[0] != '\x04' || (local_30 < 1)))) {
      uVar4 = 0x7ff6;
      lVar8 = local_50;
      lVar10 = local_40;
      lVar12 = local_30;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x568,
                       L"[%s], %s; invalid parameter, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, moneyAmount:%I64d"
                       ,L"cache packet handler",L"HandleCacheGame_AddPawnMoneyReq",local_58,local_50
                       ,CONCAT44(uVar11,(int)local_48[0]),local_40,CONCAT44(uVar15,(int)local_38[0])
                       ,local_30);
      uVar6 = (undefined4)((ulonglong)lVar8 >> 0x20);
      uVar11 = (undefined4)((ulonglong)lVar10 >> 0x20);
      uVar17 = (undefined4)((ulonglong)lVar12 >> 0x20);
      sVar2 = 0x24;
    }
    else {
      local_res20[0] = 0;
      cVar1 = CacheDB__AddPawnMoney(local_res20,&local_50);
      if (cVar1 != '\0') {
        FUN_7ff674134520(param_1,&DAT_7ff67418cf68,0x2c,local_58);
        lVar14 = CONCAT44(uVar15,(int)local_38[0]);
        lVar10 = CONCAT44(uVar11,(int)local_48[0]);
        uVar5 = local_58;
        lVar8 = local_50;
        lVar12 = local_40;
        lVar16 = local_30;
        FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x577,
                         L"[%s], %s; sent pawn money addition success ack, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, moneyAmount:%I64d"
                         ,L"cache packet handler",L"HandleCacheGame_AddPawnMoneyReq",local_58,
                         local_50,lVar10,local_40,lVar14,local_30);
        uVar3 = 0x579;
        goto LAB_7ff6740d263d;
      }
      uVar4 = 0x7ff6;
      lVar8 = local_50;
      lVar10 = local_40;
      lVar12 = local_30;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x56f,
                       L"[%s], %s; failed to add pawn money, dbRetValue:%d, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, moneyAmount:%I64d"
                       ,L"cache packet handler",L"HandleCacheGame_AddPawnMoneyReq",
                       CONCAT44(uVar6,local_res20[0]),local_50,CONCAT44(uVar11,(int)local_48[0]),
                       local_40,CONCAT44(uVar15,(int)local_38[0]),local_30);
      uVar6 = (undefined4)((ulonglong)lVar8 >> 0x20);
      uVar11 = (undefined4)((ulonglong)lVar10 >> 0x20);
      uVar17 = (undefined4)((ulonglong)lVar12 >> 0x20);
      sVar2 = 3;
    }
  }
  FUN_7ff674134520(param_1,&DAT_7ff67418d0c4,0x2d,local_58,CONCAT44(uVar4,(int)sVar2));
  lVar16 = CONCAT44(uVar17,(int)local_38[0]);
  lVar12 = CONCAT44(uVar11,(int)local_48[0]);
  lVar8 = CONCAT44(uVar6,(int)sVar2);
  uVar5 = local_58;
  lVar10 = local_50;
  lVar14 = local_40;
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x57e,
                   L"[%s], %s; sent pawn money addition failure ack, gameTid:0x%I64X, failReason:%d, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, moneyAmount:%I64d"
                   ,L"cache packet handler",L"HandleCacheGame_AddPawnMoneyReq",local_58,lVar8,
                   local_50,lVar12,local_40,lVar16,local_30);
  uVar3 = 0x580;
LAB_7ff6740d263d:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",uVar3,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_AddPawnMoneyReq",uVar5,lVar8,lVar10,
                   lVar12,lVar14,lVar16);
  return 1;
}



// ===== sub_52680  HandleCacheGame_SubtractPawnMoneyReq  size=925 =====

undefined8 HandleCacheGame_SubtractPawnMoneyReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined8 uVar3;
  undefined2 local_res18 [4];
  undefined4 local_res20 [2];
  undefined4 uVar4;
  undefined4 uVar6;
  undefined8 uVar5;
  char *pcVar7;
  longlong lVar8;
  longlong *plVar9;
  undefined4 uVar11;
  longlong lVar10;
  undefined8 in_stack_ffffffffffffff80;
  longlong lVar12;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar15;
  undefined8 uVar13;
  longlong lVar14;
  undefined8 in_stack_ffffffffffffff90;
  undefined4 uVar17;
  longlong lVar16;
  undefined8 local_58;
  longlong local_50;
  char local_48 [8];
  longlong local_40;
  char local_38 [8];
  longlong local_30;
  
  uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffff80 >> 0x20);
  uVar17 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  uVar15 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x586,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_SubtractPawnMoneyReq");
  plVar9 = &local_30;
  pcVar7 = local_38;
  local_res18[0] = 0;
  local_58 = 0;
  local_50 = 0;
  local_48[0] = '\0';
  local_40 = 0;
  local_38[0] = '\0';
  local_30 = 0;
  sVar2 = FUN_7ff674132ab0(param_2,"hqqcqQq",local_res18,&local_58,&local_50,local_48,&local_40,
                           pcVar7,plVar9);
  uVar6 = (undefined4)((ulonglong)pcVar7 >> 0x20);
  if (sVar2 == 0) {
    uVar4 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x594,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_SubtractPawnMoneyReq");
    sVar2 = 2;
  }
  else {
    uVar13 = CONCAT44(uVar15,(int)local_38[0]);
    uVar3 = CONCAT44((int)((ulonglong)plVar9 >> 0x20),(int)local_48[0]);
    uVar5 = local_58;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x598,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, moneyAmount:%I64d"
                     ,L"cache packet handler",L"HandleCacheGame_SubtractPawnMoneyReq",local_58,
                     local_50,uVar3,local_40,uVar13,local_30);
    uVar11 = (undefined4)((ulonglong)uVar3 >> 0x20);
    uVar15 = (undefined4)((ulonglong)uVar13 >> 0x20);
    uVar6 = (undefined4)((ulonglong)uVar5 >> 0x20);
    if ((((local_50 < 1) || (local_48[0] != '\x02')) || (local_40 < 1)) ||
       ((local_38[0] != '\x04' || (local_30 < 1)))) {
      uVar4 = 0x7ff6;
      lVar8 = local_50;
      lVar10 = local_40;
      lVar12 = local_30;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x5a0,
                       L"[%s], %s; invalid parameter, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, moneyAmount:%I64d"
                       ,L"cache packet handler",L"HandleCacheGame_SubtractPawnMoneyReq",local_58,
                       local_50,CONCAT44(uVar11,(int)local_48[0]),local_40,
                       CONCAT44(uVar15,(int)local_38[0]),local_30);
      uVar6 = (undefined4)((ulonglong)lVar8 >> 0x20);
      uVar11 = (undefined4)((ulonglong)lVar10 >> 0x20);
      uVar17 = (undefined4)((ulonglong)lVar12 >> 0x20);
      sVar2 = 0x25;
    }
    else {
      local_res20[0] = 0;
      cVar1 = CacheDB__SubtractPawnMoney(local_res20,&local_50);
      if (cVar1 != '\0') {
        FUN_7ff674134520(param_1,&DAT_7ff67418cf68,0x2f,local_58);
        lVar14 = CONCAT44(uVar15,(int)local_38[0]);
        lVar10 = CONCAT44(uVar11,(int)local_48[0]);
        uVar5 = local_58;
        lVar8 = local_50;
        lVar12 = local_40;
        lVar16 = local_30;
        FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x5af,
                         L"[%s], %s; sent pawn money subtraction success ack, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, moneyAmount:%I64d"
                         ,L"cache packet handler",L"HandleCacheGame_SubtractPawnMoneyReq",local_58,
                         local_50,lVar10,local_40,lVar14,local_30);
        uVar3 = 0x5b1;
        goto LAB_7ff6740d29dd;
      }
      uVar4 = 0x7ff6;
      lVar8 = local_50;
      lVar10 = local_40;
      lVar12 = local_30;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x5a7,
                       L"[%s], %s; failed to subtract pawn money, dbRetValue:%d, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, moneyAmount:%I64d"
                       ,L"cache packet handler",L"HandleCacheGame_SubtractPawnMoneyReq",
                       CONCAT44(uVar6,local_res20[0]),local_50,CONCAT44(uVar11,(int)local_48[0]),
                       local_40,CONCAT44(uVar15,(int)local_38[0]),local_30);
      uVar6 = (undefined4)((ulonglong)lVar8 >> 0x20);
      uVar11 = (undefined4)((ulonglong)lVar10 >> 0x20);
      uVar17 = (undefined4)((ulonglong)lVar12 >> 0x20);
      sVar2 = 3;
    }
  }
  FUN_7ff674134520(param_1,&DAT_7ff67418d0c4,0x30,local_58,CONCAT44(uVar4,(int)sVar2));
  lVar16 = CONCAT44(uVar17,(int)local_38[0]);
  lVar12 = CONCAT44(uVar11,(int)local_48[0]);
  lVar8 = CONCAT44(uVar6,(int)sVar2);
  uVar5 = local_58;
  lVar10 = local_50;
  lVar14 = local_40;
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x5b6,
                   L"[%s], %s; sent pawn money subtraction failure ack, gameTid:0x%I64X, failReason:%d, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, moneyAmount:%I64d"
                   ,L"cache packet handler",L"HandleCacheGame_SubtractPawnMoneyReq",local_58,lVar8,
                   local_50,lVar12,local_40,lVar16,local_30);
  uVar3 = 0x5b8;
LAB_7ff6740d29dd:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",uVar3,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_SubtractPawnMoneyReq",uVar5,lVar8,
                   lVar10,lVar12,lVar14,lVar16);
  return 1;
}



// ===== sub_52A20  HandleCacheGame_RestorePawnReq  size=1404 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_RestorePawnReq(undefined8 param_1,longlong param_2)

{
  char cVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  short sVar5;
  undefined8 uVar6;
  undefined1 auStack_118 [32];
  wchar_t *local_f8;
  wchar_t *local_f0;
  longlong local_e8;
  longlong local_e0;
  longlong local_d8;
  longlong local_d0;
  longlong local_c8;
  int local_c0;
  longlong local_b8;
  longlong local_b0;
  longlong local_a8;
  char local_a0 [8];
  longlong local_98;
  char local_90 [8];
  undefined4 local_88 [2];
  undefined *local_80;
  char *local_78;
  undefined4 local_70;
  int local_6c;
  uint local_68;
  short asStack_60 [4];
  int aiStack_58 [4];
  ulonglong local_48;
  
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_118;
  local_f0 = L"HandleCacheGame_RestorePawnReq";
  local_f8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x5be,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_78 = "hqqCcqQ;";
  sVar5 = 2;
  local_80 = &DAT_7ff67419ea30;
  local_f8 = (wchar_t *)&local_b0;
  iVar4 = 0;
  local_b8 = 0;
  local_b0 = 0;
  local_70 = 8;
  local_6c = 1;
  local_68 = 2;
  aiStack_58[3] = -1;
  sVar2 = FUN_7ff674132b50(param_2,&local_80,2,&local_b8);
  if (sVar2 == 0) {
    uVar6 = 0x5c8;
LAB_7ff6740d2f28:
    local_f0 = L"HandleCacheGame_RestorePawnReq";
    local_f8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",uVar6,L"[%s], %s; failed to decompose packet");
  }
  else {
    local_e0 = local_b0;
    local_e8 = local_b8;
    local_f0 = L"HandleCacheGame_RestorePawnReq";
    local_f8 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x5cc,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X");
    if (local_b0 < 1) {
      local_e0 = local_b0;
      local_e8 = local_b8;
      local_f0 = L"HandleCacheGame_RestorePawnReq";
      local_f8 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x5d0,
                       L"[%s], %s; invalid parameter, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X");
      sVar5 = 0x26;
    }
    else {
      if (param_2 == 0) {
        FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
        FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
        FUN_7ff67413c000("source\\PacketUtil.cpp",0xf1,&DAT_7ff674178378);
      }
      sVar2 = FUN_7ff67413a9a0(&local_80,
                               (longlong)*(short **)(param_2 + 8) + (ulonglong)local_68 + 2,
                               (ushort)(**(short **)(param_2 + 8) - 2) - local_68);
      if (0 < sVar2) {
        do {
          local_a8 = local_b0;
          local_98 = 0;
          local_90[0] = '\0';
          local_f0 = (wchar_t *)local_90;
          local_f8 = (wchar_t *)&local_98;
          local_a0[0] = '\0';
          sVar3 = FUN_7ff674132b50(param_2,&local_80,3,local_a0);
          if (sVar3 == 0) {
            uVar6 = 0x5e2;
            goto LAB_7ff6740d2f28;
          }
          local_d0 = local_98;
          local_e0 = local_a8;
          local_e8 = local_b8;
          local_f0 = L"HandleCacheGame_RestorePawnReq";
          local_f8 = L"cache packet handler";
          local_c8._0_4_ = (int)local_90[0];
          local_d8._0_4_ = (int)local_a0[0];
          FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x5e6,
                           L"[%s], %s; decomposed packet, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d"
                          );
          if ((((byte)(local_a0[0] - 1U) < 7) && (0 < local_98)) && ((byte)(local_90[0] - 1U) < 6))
          {
            local_88[0] = 0;
            cVar1 = CacheDB__RestorePawn(local_88,&local_a8);
            if (cVar1 == '\0') {
              local_c8 = local_98;
              local_d0 = CONCAT44(local_d0._4_4_,(int)local_a0[0]);
              local_d8 = local_a8;
              local_e0 = local_b8;
              local_e8 = CONCAT44(local_e8._4_4_,local_88[0]);
              local_f0 = L"HandleCacheGame_RestorePawnReq";
              local_f8 = L"cache packet handler";
              local_c0 = (int)local_90[0];
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x5f0,
                               L"[%s], %s; failed to restore pawn, dbRetValue:%d, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d"
                              );
            }
            else {
              local_c8 = CONCAT44(local_c8._4_4_,(int)local_90[0]);
              local_d0 = local_98;
              local_d8 = CONCAT44(local_d8._4_4_,(int)local_a0[0]);
              local_e0 = local_a8;
              local_e8 = local_b8;
              local_f0 = L"HandleCacheGame_RestorePawnReq";
              local_f8 = L"cache packet handler";
              FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x5f3,
                               L"[%s], %s; succeeded to restore pawn, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d"
                              );
            }
          }
          else {
            local_c8 = CONCAT44(local_c8._4_4_,(int)local_90[0]);
            local_d0 = local_98;
            local_d8 = CONCAT44(local_d8._4_4_,(int)local_a0[0]);
            local_e0 = local_a8;
            local_e8 = local_b8;
            local_f0 = L"HandleCacheGame_RestorePawnReq";
            local_f8 = L"cache packet handler";
            FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x5eb,
                             L"[%s], %s; invalid parameter, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d"
                            );
          }
          iVar4 = iVar4 + 1;
          local_6c = aiStack_58[aiStack_58[3]] + 1;
          asStack_60[aiStack_58[3]] = asStack_60[aiStack_58[3]] + -1;
        } while (iVar4 < sVar2);
        if ((aiStack_58[3] < 0) || (local_78[aiStack_58[aiStack_58[3]]] != 'C')) {
          FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
          FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
          FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
        }
        (**(code **)(local_80 + 0x38))(&local_80);
        aiStack_58[3] = aiStack_58[3] + -1;
        FUN_7ff674134520(param_1,&DAT_7ff67418cf68,0x32,local_b8);
        local_e8 = local_b8;
        local_f0 = L"HandleCacheGame_RestorePawnReq";
        local_f8 = L"cache packet handler";
        FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x5fc,
                         L"[%s], %s; sent pawn restoration success ack, gameTid:0x%I64X");
        uVar6 = 0x5fe;
        goto LAB_7ff6740d2ed7;
      }
      local_e0 = local_b0;
      local_e8 = local_b8;
      local_f0 = L"HandleCacheGame_RestorePawnReq";
      local_f8 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x5d7,
                       L"[%s], %s; invalid restoration count, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X"
                      );
      sVar5 = 0x27;
    }
  }
  local_f8 = (wchar_t *)CONCAT44(local_f8._4_4_,(int)sVar5);
  FUN_7ff674134520(param_1,&DAT_7ff67418d0c4,0x33,local_b8);
  local_e0 = CONCAT44(local_e0._4_4_,(int)sVar5);
  local_e8 = local_b8;
  local_f0 = L"HandleCacheGame_RestorePawnReq";
  local_f8 = L"cache packet handler";
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x603,
                   L"[%s], %s; sent pawn restoration failure ack, gameTid:0x%I64X, failReason:%d");
  uVar6 = 0x605;
LAB_7ff6740d2ed7:
  local_f0 = L"HandleCacheGame_RestorePawnReq";
  local_f8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",uVar6,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_52FA0  HandleCacheGame_CheckPostCapacityReq  size=726 =====

undefined8 HandleCacheGame_CheckPostCapacityReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined8 uVar3;
  undefined2 local_res18 [4];
  int local_res20 [2];
  undefined4 uVar4;
  undefined4 uVar6;
  undefined8 uVar5;
  longlong lVar7;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar8;
  undefined8 local_38;
  longlong local_30;
  
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x60b,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_CheckPostCapacityReq");
  local_res18[0] = 0;
  local_38 = 0;
  local_30 = 0;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff674179fdc,local_res18,&local_38,&local_30);
  if (sVar2 == 0) {
    uVar4 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x615,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_CheckPostCapacityReq");
    sVar2 = 2;
  }
  else {
    uVar5 = local_38;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x619,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X",
                     L"cache packet handler",L"HandleCacheGame_CheckPostCapacityReq",local_38,
                     local_30);
    uVar6 = (undefined4)((ulonglong)uVar5 >> 0x20);
    if (local_30 == 0) {
      uVar4 = 0x7ff6;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x61d,
                       L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X",
                       L"cache packet handler",L"HandleCacheGame_CheckPostCapacityReq",local_38,0);
      sVar2 = 0x28;
    }
    else {
      uVar8 = *(undefined4 *)(*(longlong *)(DAT_7ff6742205a0 + 0x728) + 0x38);
      local_res20[0] = 0;
      cVar1 = CacheDB__CheckPostCapacity(local_res20,local_30,uVar8);
      if (cVar1 != '\0') {
        FUN_7ff674134520(param_1,&DAT_7ff67418cf68,0x35,local_38);
        uVar5 = local_38;
        lVar7 = local_30;
        FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x636,
                         L"[%s], %s; sent post capacity check success ack, gameTid:0x%I64X, pcId:0x%I64X"
                         ,L"cache packet handler",L"HandleCacheGame_CheckPostCapacityReq",local_38,
                         local_30);
        uVar3 = 0x638;
        goto LAB_7ff6740d323e;
      }
      uVar4 = 0x7ff6;
      lVar7 = local_30;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x626,
                       L"[%s], %s; failed to check post capacity, dbRetValue:%d, gameTid:0x%I64X, pcId:0x%I64X, maxPostCount:%d"
                       ,L"cache packet handler",L"HandleCacheGame_CheckPostCapacityReq",
                       CONCAT44(uVar6,local_res20[0]),local_38,local_30,uVar8);
      uVar8 = (undefined4)((ulonglong)lVar7 >> 0x20);
      if (local_res20[0] == 2) {
        sVar2 = 0x29;
      }
      else if (local_res20[0] == 3) {
        sVar2 = 0x2a;
      }
      else {
        sVar2 = 3;
      }
    }
  }
  FUN_7ff674134520(param_1,&DAT_7ff67418d0c4,0x36,local_38,CONCAT44(uVar4,(int)sVar2));
  uVar5 = local_38;
  lVar7 = local_30;
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x63d,
                   L"[%s], %s; sent post capacity check failure ack, gameTid:0x%I64X, pcId:0x%I64X, failReason:%d"
                   ,L"cache packet handler",L"HandleCacheGame_CheckPostCapacityReq",local_38,
                   local_30,CONCAT44(uVar8,(int)sVar2));
  uVar3 = 0x63f;
LAB_7ff6740d323e:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",uVar3,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_CheckPostCapacityReq",uVar5,lVar7);
  return 1;
}



// ===== sub_53280  HandleCacheGame_DeliverPostReq  size=5301 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

undefined8 HandleCacheGame_DeliverPostReq(longlong param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  undefined8 uVar7;
  longlong lVar8;
  code *pcVar9;
  undefined1 **ppuVar10;
  undefined8 *puVar11;
  undefined8 *puVar12;
  char cVar13;
  short sVar14;
  int iVar15;
  ulonglong uVar16;
  char *pcVar17;
  char *pcVar18;
  longlong lVar19;
  int iVar20;
  longlong lVar21;
  ulonglong uVar22;
  byte *pbVar23;
  undefined1 *puVar24;
  short *psVar25;
  ulonglong uVar26;
  byte *pbVar27;
  undefined8 uVar28;
  undefined1 auStack_bd8 [32];
  wchar_t *local_bb8;
  wchar_t *local_bb0;
  undefined1 **local_ba8;
  undefined4 *local_ba0;
  short *local_b98;
  undefined8 local_b90;
  short *local_b88;
  undefined8 local_b80;
  undefined2 *local_b78;
  longlong *local_b70;
  short *local_b68;
  undefined8 local_b60;
  undefined1 *local_b58;
  undefined8 local_b50;
  undefined1 *local_b48;
  undefined8 local_b40;
  uint local_b38;
  uint local_b30;
  uint local_b28;
  uint local_b20;
  uint local_b18;
  uint local_b10;
  uint local_b08;
  uint local_b00;
  short *local_af8;
  short *local_af0;
  longlong local_ae8;
  short *local_ae0;
  uint local_ad8;
  char local_ac8 [8];
  undefined1 **local_ac0;
  undefined8 *local_ab8;
  int local_ab0;
  int local_aac;
  longlong local_aa8;
  undefined8 local_aa0;
  char local_a98 [8];
  short *local_a90;
  undefined8 local_a88;
  short *local_a80;
  byte local_a78;
  byte local_a77 [7];
  longlong *local_a70;
  byte local_a68;
  short local_a66 [3];
  undefined1 *local_a60;
  undefined4 local_a58;
  ushort uStack_a54;
  ushort uStack_a52;
  byte local_a50;
  byte bStack_a4f;
  byte bStack_a4e;
  byte bStack_a4d;
  byte bStack_a4c;
  byte bStack_a4b;
  byte bStack_a4a;
  byte bStack_a49;
  short local_a48 [33];
  short local_a06 [33];
  undefined2 local_9c4 [2];
  longlong local_9c0;
  short local_9b8 [33];
  undefined1 local_976 [130];
  undefined1 local_8f4 [2050];
  byte local_f2;
  undefined1 local_f1;
  undefined1 local_f0;
  uint local_d0;
  char *local_c8;
  undefined *local_b8;
  undefined8 local_b0;
  undefined4 local_a8;
  longlong local_a0;
  undefined4 local_98;
  undefined *local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined4 local_78;
  undefined4 local_5c;
  undefined2 local_58;
  undefined4 local_54;
  ulonglong local_48;
  
  local_aa0 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)&local_ae8;
  local_bb0 = L"HandleCacheGame_DeliverPostReq";
  local_bb8 = L"cache packet handler";
  local_aa8 = param_1;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x645,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_ac8[0] = '\0';
  local_ab8 = *(undefined8 **)(param_1 + 0xf0);
  if (local_ab8 == (undefined8 *)0x0) {
    local_88 = 0;
    local_80 = 0;
    local_78 = 0;
    local_90 = &DAT_7ff67419ea30;
    local_5c = 0xffffffff;
    local_b0 = 0;
    local_a8 = 0;
    local_a0 = 0;
    local_98 = 0;
    local_b8 = &DAT_7ff6741df6c0;
    local_58 = 0;
    local_54 = 0;
    local_ab8 = (undefined8 *)FUN_7ff674134750(param_1,&local_b8);
    local_b8 = &DAT_7ff6741f2320;
    if (local_a0 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))
                (DAT_7ff67421fd50,local_a0,L"source\\PacketUtil.cpp",0x12e);
      local_a0 = 0;
    }
  }
  cVar13 = FragmentPacketConcatenater__Add___failed__add_failed(local_ab8,param_2,local_ac8);
  puVar24 = auStack_bd8;
  if (cVar13 == '\0') {
    local_bb0 = L"HandleCacheGame_DeliverPostReq";
    local_bb8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x651,L"[%s], %s; invalid packet from peer.");
    (**(code **)*local_ab8)();
    puVar24 = auStack_bd8;
    uVar28 = 0x654;
  }
  else {
    if (local_ac8[0] == '\0') {
      local_bb0 = L"HandleCacheGame_DeliverPostReq";
      local_bb8 = L"cache packet handler";
      uVar28 = 0x65a;
      goto LAB_7ff6740d46f2;
    }
    local_ac0 = (undefined1 **)0x0;
    FUN_7ff67415857c(local_a98,0,0x9d8);
    puVar11 = local_ab8;
    local_a98[0] = '\x01';
    local_a68 = 3;
    sVar14 = 2;
    (**(code **)(local_ab8[5] + 8))(local_ab8 + 5,"hiqcchqosshqsssCQQqihqs;",2);
    local_b40 = 0x401;
    local_b48 = local_8f4;
    local_b50 = 0x41;
    local_b58 = local_976;
    local_b60 = 0x21;
    local_b68 = local_9b8;
    local_b70 = &local_9c0;
    local_b78 = local_9c4;
    local_b80 = 0x21;
    local_b88 = local_a06;
    local_b90 = 0x21;
    local_b98 = local_a48;
    local_ba0 = &local_a58;
    local_ba8 = &local_a60;
    local_bb0 = local_a66;
    local_bb8 = (wchar_t *)local_a77;
    cVar13 = FUN_7ff67413acb0(puVar11,0xd,&local_ac0,&local_a78);
    if (cVar13 == '\0') {
      local_bb0 = L"HandleCacheGame_DeliverPostReq";
      local_bb8 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x683,L"[%s], %s; failed to decompose packet");
      puVar24 = auStack_bd8;
      goto LAB_7ff6740d4655;
    }
    local_ad8 = (uint)local_f2;
    local_ae0 = local_9b8;
    local_ae8 = local_9c0;
    local_af0 = local_a06;
    local_af8 = local_a48;
    local_b00 = (uint)bStack_a49;
    local_b08 = (uint)bStack_a4a;
    local_b10 = (uint)bStack_a4b;
    local_b18 = (uint)bStack_a4c;
    local_b20 = (uint)bStack_a4d;
    local_b28 = (uint)bStack_a4e;
    local_b30 = (uint)bStack_a4f;
    local_b38 = (uint)local_a50;
    local_b40 = CONCAT44(local_b40._4_4_,(uint)uStack_a52);
    local_b48 = (undefined1 *)CONCAT44(local_b48._4_4_,(uint)uStack_a54);
    local_b50 = CONCAT44(local_b50._4_4_,local_a58);
    local_b58 = local_a60;
    local_b60 = CONCAT44(local_b60._4_4_,(int)local_a66[0]);
    local_b68 = (short *)CONCAT44(local_b68._4_4_,(uint)local_a68);
    local_b70 = local_a70;
    local_b78 = (undefined2 *)CONCAT44(local_b78._4_4_,(uint)local_a77[0]);
    local_b80 = CONCAT44(local_b80._4_4_,(uint)local_a78);
    local_b88 = local_a80;
    local_b90 = local_a88;
    local_b98 = local_a90;
    local_ba0 = (undefined4 *)CONCAT44(local_ba0._4_4_,(int)local_a98[0]);
    local_ba8 = local_ac0;
    local_bb0 = L"HandleCacheGame_DeliverPostReq";
    local_bb8 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x687,
                     L"[%s], %s; decomposed post data packet, gameTid:0x%I64X, postKind:%d, postId:0x%I64X, invoiceId:0x%I64X, serviceId:0x%I64X, postType:%d, deliveryReason:%d, postHint:%I64d, senderServiceType:%d, senderWid:%d, senderPcId:0x%I64X, senderAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, senderWorldName:%s, senderName:%s, recipientPcId:0x%I64X, recipientName:%s, postStatus:%d"
                    );
    bVar4 = local_a77[0];
    if (((((byte)(local_a78 - 1) < 2) && (local_a77[0] != 0)) && (local_a60 != (undefined1 *)0x0))
       && ((CONCAT26(uStack_a52,CONCAT24(uStack_a54,local_a58)) != 0 ||
           (CONCAT17(bStack_a49,
                     CONCAT16(bStack_a4a,
                              CONCAT15(bStack_a4b,
                                       CONCAT14(bStack_a4c,
                                                CONCAT13(bStack_a4d,
                                                         CONCAT12(bStack_a4e,
                                                                  CONCAT11(bStack_a4f,local_a50)))))
                             )) != 0)))) {
      lVar21 = -1;
      psVar25 = local_a48;
      do {
        if (lVar21 == 0) break;
        lVar21 = lVar21 + -1;
        sVar14 = *psVar25;
        psVar25 = psVar25 + 1;
      } while (sVar14 != 0);
      if (lVar21 == -2) goto LAB_7ff6740d44bc;
      lVar21 = -1;
      psVar25 = local_a06;
      do {
        if (lVar21 == 0) break;
        lVar21 = lVar21 + -1;
        sVar14 = *psVar25;
        psVar25 = psVar25 + 1;
      } while (sVar14 != 0);
      if ((lVar21 == -2) || (local_9c0 == 0)) goto LAB_7ff6740d44bc;
      lVar21 = -1;
      psVar25 = local_9b8;
      do {
        if (lVar21 == 0) break;
        lVar21 = lVar21 + -1;
        sVar14 = *psVar25;
        psVar25 = psVar25 + 1;
      } while (sVar14 != 0);
      if (lVar21 == -2) goto LAB_7ff6740d44bc;
      cVar13 = FUN_7ff6741303c0(*(undefined8 *)(DAT_7ff6742205a0 + 0x800),local_9c4[0]);
      puVar11 = local_ab8;
      if (cVar13 == '\0') {
        local_ad8 = (uint)local_f2;
        local_ae0 = local_9b8;
        local_ae8 = local_9c0;
        local_af0 = local_a06;
        local_af8 = local_a48;
        local_b00 = (uint)bStack_a49;
        local_b08 = (uint)bStack_a4a;
        local_b10 = (uint)bStack_a4b;
        local_b18 = (uint)bStack_a4c;
        local_b20 = (uint)bStack_a4d;
        local_b28 = (uint)bStack_a4e;
        local_b30 = (uint)bStack_a4f;
        local_b38 = (uint)local_a50;
        local_b40 = CONCAT44(local_b40._4_4_,(uint)uStack_a52);
        local_b48 = (undefined1 *)CONCAT44(local_b48._4_4_,(uint)uStack_a54);
        local_b50 = CONCAT44(local_b50._4_4_,local_a58);
        local_b58 = local_a60;
        local_b60 = CONCAT44(local_b60._4_4_,(int)local_a66[0]);
        local_b68 = (short *)CONCAT44(local_b68._4_4_,(uint)local_a68);
        local_b70 = local_a70;
        local_b78 = (undefined2 *)CONCAT44(local_b78._4_4_,(uint)bVar4);
        local_b80 = CONCAT44(local_b80._4_4_,(uint)local_a78);
        local_b88 = local_a80;
        local_b90 = local_a88;
        local_b98 = local_a90;
        local_ba0 = (undefined4 *)CONCAT44(local_ba0._4_4_,(int)local_a98[0]);
        local_ba8 = local_ac0;
        local_bb0 = L"HandleCacheGame_DeliverPostReq";
        local_bb8 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x699,
                         L"[%s], %s; invalid recipient wid, gameTid:0x%I64X, postKind:%d, postId:0x%I64X, invoiceId:0x%I64X, serviceId:0x%I64X, postType:%d, deliveryReason:%d, postHint:%I64d, senderServiceType:%d, senderWid:%d, senderPcId:0x%I64X, senderAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, senderWorldName:%s, senderName:%s, recipientPcId:0x%I64X, recipientName:%s, postStatus:%d"
                        );
        puVar24 = auStack_bd8;
        sVar14 = 0x2b;
      }
      else {
        puVar1 = local_ab8 + 5;
        sVar14 = FUN_7ff67413a9a0(puVar1,(ulonglong)*(uint *)(local_ab8 + 8) + local_ab8[1],
                                  *(int *)(local_ab8 + 2) - *(uint *)(local_ab8 + 8));
        uVar26 = (ulonglong)sVar14;
        local_d0 = (uint)sVar14;
        if (local_d0 < 0xb) {
          local_f2 = (sVar14 < 1) + 1;
          local_f1 = (undefined1)sVar14;
          uVar22 = uVar26 * 0x828 + 0x10;
          local_f0 = local_f1;
          if (uVar22 < 0x401) {
            uVar16 = uVar26 * 0x828 + 0x1f;
            if (uVar16 <= uVar22) {
              uVar16 = 0xffffffffffffff0;
            }
            lVar21 = -(uVar16 & 0xfffffffffffffff0);
            puVar24 = auStack_bd8 + lVar21;
            pcVar17 = local_ac8 + lVar21;
            pcVar18 = (char *)0x0;
            if (pcVar17 != (char *)0x0) {
              pcVar17[0] = -0x34;
              pcVar17[1] = -0x34;
              pcVar17[2] = '\0';
              pcVar17[3] = '\0';
              puVar24 = auStack_bd8 + lVar21;
              goto LAB_7ff6740d3a34;
            }
          }
          else {
            pcVar17 = (char *)(*(code *)0x76158cbc)();
            puVar24 = auStack_bd8;
            pcVar18 = (char *)0x0;
            if (pcVar17 != (char *)0x0) {
              pcVar17[0] = -0x23;
              pcVar17[1] = -0x23;
              pcVar17[2] = '\0';
              pcVar17[3] = '\0';
              puVar24 = auStack_bd8;
LAB_7ff6740d3a34:
              pcVar18 = pcVar17 + 0x10;
              uVar26 = (ulonglong)local_d0;
            }
          }
          local_c8 = pcVar18;
          *(undefined8 *)(puVar24 + -8) = 0x7ff6740d3a59;
          FUN_7ff67415857c(pcVar18,0,(longlong)(int)uVar26 * 0x828);
          uVar28 = 0;
          local_aac = 0;
          if (0 < (int)local_d0) {
            do {
              pbVar23 = (byte *)(local_c8 + (longlong)local_aac * 0x828);
              *pbVar23 = (char)local_aac + 1;
              pbVar23[0x822] = 1;
              pbVar27 = pbVar23 + 0x14;
              pbVar2 = pbVar23 + 0x10;
              pbVar3 = pbVar23 + 8;
              *(undefined8 *)(puVar24 + 0x48) = 0x401;
              *(byte **)(puVar24 + 0x40) = pbVar23 + 0x20;
              *(byte **)(puVar24 + 0x38) = pbVar23 + 0x18;
              *(byte **)(puVar24 + 0x30) = pbVar27;
              *(byte **)(puVar24 + 0x28) = pbVar2;
              *(byte **)(puVar24 + 0x20) = pbVar3;
              puVar12 = local_ab8;
              *(undefined8 *)(puVar24 + -8) = 0x7ff6740d3ad8;
              cVar13 = FUN_7ff67413acb0(puVar12,7,pbVar23 + 1,pbVar23 + 2);
              if (cVar13 == '\0') {
                *(wchar_t **)(puVar24 + 0x28) = L"HandleCacheGame_DeliverPostReq";
                *(wchar_t **)(puVar24 + 0x20) = L"cache packet handler";
                *(undefined8 *)(puVar24 + -8) = 0x7ff6740d3f80;
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x6cf,
                                 L"[%s], %s; failed to decompose packet");
                sVar14 = 2;
                goto LAB_7ff6740d4655;
              }
              sVar14 = *(short *)pbVar27;
              bVar4 = pbVar23[2];
              bVar5 = pbVar23[1];
              bVar6 = *pbVar23;
              *(uint *)(puVar24 + 0x78) = (uint)pbVar23[0x822];
              *(byte **)(puVar24 + 0x70) = pbVar23 + 0x20;
              *(undefined8 *)(puVar24 + 0x68) = *(undefined8 *)(pbVar23 + 0x18);
              *(int *)(puVar24 + 0x60) = (int)sVar14;
              *(undefined4 *)(puVar24 + 0x58) = *(undefined4 *)pbVar2;
              *(undefined8 *)(puVar24 + 0x50) = *(undefined8 *)pbVar3;
              *(uint *)(puVar24 + 0x48) = (uint)bVar4;
              *(uint *)(puVar24 + 0x40) = (uint)bVar5;
              *(uint *)(puVar24 + 0x38) = (uint)bVar6;
              *(undefined1 ***)(puVar24 + 0x30) = local_ac0;
              *(wchar_t **)(puVar24 + 0x28) = L"HandleCacheGame_DeliverPostReq";
              *(wchar_t **)(puVar24 + 0x20) = L"cache packet handler";
              *(undefined8 *)(puVar24 + -8) = 0x7ff6740d3b6e;
              FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x6d3,
                               L"[%s], %s; decomposed item data packet, gameTid:0x%I64X, itemNo:%d, itemType:%d, itemCategory:%d, itemInstanceId:0x%I64X, itemDataId:%u, itemLevel:%d, itemAmount:%I64d, itemXmlData:%s, itemStatus:%d"
                              );
              bVar4 = pbVar23[1];
              if ((((bVar4 == 0) || (3 < bVar4)) || (bVar5 = pbVar23[2], bVar5 == 0)) ||
                 ((6 < bVar5 || (*(longlong *)(pbVar23 + 0x18) < 1)))) {
                sVar14 = *(short *)(pbVar23 + 0x14);
                bVar4 = pbVar23[2];
                bVar5 = pbVar23[1];
                bVar6 = *pbVar23;
                *(uint *)(puVar24 + 0x78) = (uint)pbVar23[0x822];
                *(byte **)(puVar24 + 0x70) = pbVar23 + 0x20;
                *(undefined8 *)(puVar24 + 0x68) = *(undefined8 *)(pbVar23 + 0x18);
                *(int *)(puVar24 + 0x60) = (int)sVar14;
                *(undefined4 *)(puVar24 + 0x58) = *(undefined4 *)(pbVar23 + 0x10);
                *(undefined8 *)(puVar24 + 0x50) = *(undefined8 *)(pbVar23 + 8);
                *(uint *)(puVar24 + 0x48) = (uint)bVar4;
                *(uint *)(puVar24 + 0x40) = (uint)bVar5;
                *(uint *)(puVar24 + 0x38) = (uint)bVar6;
                *(undefined1 ***)(puVar24 + 0x30) = local_ac0;
                *(wchar_t **)(puVar24 + 0x28) = L"HandleCacheGame_DeliverPostReq";
                *(wchar_t **)(puVar24 + 0x20) = L"cache packet handler";
                *(undefined8 *)(puVar24 + -8) = 0x7ff6740d3f43;
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x6d9,
                                 L"[%s], %s; invalid item data, gameTid:0x%I64X, itemNo:%d, itemType:%d, itemCategory:%d, itemInstanceId:0x%I64X, itemDataId:%u, itemLevel:%d, itemAmount:%I64d, itemXmlData:%s, itemStatus:%d"
                                );
                sVar14 = 0x2d;
                goto LAB_7ff6740d4655;
              }
              if (bVar4 == 1) {
                if (((bVar5 == 1) && (*(longlong *)pbVar3 == 0)) &&
                   ((*(int *)pbVar2 == 0 && (*(short *)pbVar27 == 0)))) {
                  lVar21 = -1;
                  pbVar27 = pbVar23 + 0x20;
                  do {
                    if (lVar21 == 0) break;
                    lVar21 = lVar21 + -1;
                    sVar14 = *(short *)pbVar27;
                    pbVar27 = pbVar27 + 2;
                  } while (sVar14 != 0);
                  if (lVar21 == -2) goto LAB_7ff6740d3c80;
                }
                sVar14 = *(short *)(pbVar23 + 0x14);
                bVar4 = pbVar23[2];
                bVar5 = pbVar23[1];
                bVar6 = *pbVar23;
                *(uint *)(puVar24 + 0x78) = (uint)pbVar23[0x822];
                *(byte **)(puVar24 + 0x70) = pbVar23 + 0x20;
                *(undefined8 *)(puVar24 + 0x68) = *(undefined8 *)(pbVar23 + 0x18);
                *(int *)(puVar24 + 0x60) = (int)sVar14;
                *(undefined4 *)(puVar24 + 0x58) = *(undefined4 *)(pbVar23 + 0x10);
                *(undefined8 *)(puVar24 + 0x50) = *(undefined8 *)(pbVar23 + 8);
                *(uint *)(puVar24 + 0x48) = (uint)bVar4;
                *(uint *)(puVar24 + 0x40) = (uint)bVar5;
                *(uint *)(puVar24 + 0x38) = (uint)bVar6;
                *(undefined1 ***)(puVar24 + 0x30) = local_ac0;
                *(wchar_t **)(puVar24 + 0x28) = L"HandleCacheGame_DeliverPostReq";
                *(wchar_t **)(puVar24 + 0x20) = L"cache packet handler";
                *(undefined8 *)(puVar24 + -8) = 0x7ff6740d3ead;
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x6e8,
                                 L"[%s], %s; invalid money item data, gameTid:0x%I64X, itemNo:%d, itemType:%d, itemCategory:%d, itemInstanceId:0x%I64X, itemDataId:%u, itemLevel:%d, itemAmount:%I64d, itemXmlData:%s, itemStatus:%d"
                                );
                sVar14 = 0x2e;
                goto LAB_7ff6740d4655;
              }
              if (bVar4 == 2) {
                if (((bVar5 != 1) && (*(longlong *)pbVar3 != 0)) &&
                   ((*(int *)pbVar2 != 0 && (*(short *)pbVar27 != 0)))) {
                  lVar21 = -1;
                  pbVar27 = pbVar23 + 0x20;
                  do {
                    if (lVar21 == 0) break;
                    lVar21 = lVar21 + -1;
                    sVar14 = *(short *)pbVar27;
                    pbVar27 = pbVar27 + 2;
                  } while (sVar14 != 0);
                  if (lVar21 == -2) goto LAB_7ff6740d3c80;
                }
                sVar14 = *(short *)(pbVar23 + 0x14);
                bVar4 = pbVar23[2];
                bVar5 = pbVar23[1];
                bVar6 = *pbVar23;
                *(uint *)(puVar24 + 0x78) = (uint)pbVar23[0x822];
                *(byte **)(puVar24 + 0x70) = pbVar23 + 0x20;
                *(undefined8 *)(puVar24 + 0x68) = *(undefined8 *)(pbVar23 + 0x18);
                *(int *)(puVar24 + 0x60) = (int)sVar14;
                *(undefined4 *)(puVar24 + 0x58) = *(undefined4 *)(pbVar23 + 0x10);
                *(undefined8 *)(puVar24 + 0x50) = *(undefined8 *)(pbVar23 + 8);
                *(uint *)(puVar24 + 0x48) = (uint)bVar4;
                *(uint *)(puVar24 + 0x40) = (uint)bVar5;
                *(uint *)(puVar24 + 0x38) = (uint)bVar6;
                *(undefined1 ***)(puVar24 + 0x30) = local_ac0;
                *(wchar_t **)(puVar24 + 0x28) = L"HandleCacheGame_DeliverPostReq";
                *(wchar_t **)(puVar24 + 0x20) = L"cache packet handler";
                *(undefined8 *)(puVar24 + -8) = 0x7ff6740d3e17;
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x6f3,
                                 L"[%s], %s; invalid default item data, gameTid:0x%I64X, itemNo:%d, itemType:%d, itemCategory:%d, itemInstanceId:0x%I64X, itemDataId:%u, itemLevel:%d, itemAmount:%I64d, itemXmlData:%s, itemStatus:%d"
                                );
                sVar14 = 0x2f;
                goto LAB_7ff6740d4655;
              }
              if (bVar4 != 3) {
                *(uint *)(puVar24 + 0x38) = (uint)pbVar23[1];
                *(undefined1 ***)(puVar24 + 0x30) = local_ac0;
                *(wchar_t **)(puVar24 + 0x28) = L"HandleCacheGame_DeliverPostReq";
                *(wchar_t **)(puVar24 + 0x20) = L"cache packet handler";
                *(undefined8 *)(puVar24 + -8) = 0x7ff6740d3d81;
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x704,
                                 L"[%s], %s; unknown item type, gameTid:0x%I64X, itemType:%d");
                sVar14 = 0x31;
                goto LAB_7ff6740d4655;
              }
              if ((((bVar5 == 1) || (*(longlong *)pbVar3 == 0)) || (*(int *)pbVar2 == 0)) ||
                 (*(short *)pbVar27 == 0)) {
LAB_7ff6740d3cae:
                sVar14 = *(short *)(pbVar23 + 0x14);
                bVar4 = pbVar23[2];
                bVar5 = pbVar23[1];
                bVar6 = *pbVar23;
                *(uint *)(puVar24 + 0x78) = (uint)pbVar23[0x822];
                *(byte **)(puVar24 + 0x70) = pbVar23 + 0x20;
                *(undefined8 *)(puVar24 + 0x68) = *(undefined8 *)(pbVar23 + 0x18);
                *(int *)(puVar24 + 0x60) = (int)sVar14;
                *(undefined4 *)(puVar24 + 0x58) = *(undefined4 *)(pbVar23 + 0x10);
                *(undefined8 *)(puVar24 + 0x50) = *(undefined8 *)(pbVar23 + 8);
                *(uint *)(puVar24 + 0x48) = (uint)bVar4;
                *(uint *)(puVar24 + 0x40) = (uint)bVar5;
                *(uint *)(puVar24 + 0x38) = (uint)bVar6;
                *(undefined1 ***)(puVar24 + 0x30) = local_ac0;
                *(wchar_t **)(puVar24 + 0x28) = L"HandleCacheGame_DeliverPostReq";
                *(wchar_t **)(puVar24 + 0x20) = L"cache packet handler";
                *(undefined8 *)(puVar24 + -8) = 0x7ff6740d3d3a;
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x6fe,
                                 L"[%s], %s; invalid custom item data, gameTid:0x%I64X, itemNo:%d, itemType:%d, itemCategory:%d, itemInstanceId:0x%I64X, itemDataId:%u, itemLevel:%d, itemAmount:%I64d, itemXmlData:%s, itemStatus:%d"
                                );
                sVar14 = 0x30;
                goto LAB_7ff6740d4655;
              }
              lVar21 = -1;
              pbVar27 = pbVar23 + 0x20;
              do {
                if (lVar21 == 0) break;
                lVar21 = lVar21 + -1;
                sVar14 = *(short *)pbVar27;
                pbVar27 = pbVar27 + 2;
              } while (sVar14 != 0);
              if (lVar21 == -2) goto LAB_7ff6740d3cae;
LAB_7ff6740d3c80:
              *(int *)((longlong)puVar11 + 0x3c) =
                   *(int *)((longlong)puVar11 +
                           (longlong)*(int *)((longlong)puVar11 + 0x5c) * 4 + 0x50) + 1;
              psVar25 = (short *)((longlong)puVar11 +
                                 (longlong)*(int *)((longlong)puVar11 + 0x5c) * 2 + 0x48);
              *psVar25 = *psVar25 + -1;
              local_aac = local_aac + 1;
            } while (local_aac < (int)local_d0);
          }
          *(undefined8 *)(puVar24 + -8) = 0x7ff6740d3f92;
          FUN_7ff67413a910(puVar1);
          puVar11 = local_ab8;
          pcVar9 = *(code **)*local_ab8;
          *(undefined8 *)(puVar24 + -8) = 0x7ff6740d3f9e;
          (*pcVar9)(puVar11);
          local_ab8 = (undefined8 *)0x0;
          local_ab0 = 0;
          *(undefined8 *)(puVar24 + -8) = 0x7ff6740d3fb2;
          cVar13 = CacheDB__RegisterPost(&local_ab0,local_a98);
          bVar4 = local_a68;
          if (cVar13 != '\0') {
            *(short **)(puVar24 + 0x20) = local_a90;
            lVar21 = local_aa8;
            ppuVar10 = local_ac0;
            *(undefined8 *)(puVar24 + -8) = 0x7ff6740d419a;
            FUN_7ff674134520(lVar21,&DAT_7ff674179fdc,0x38,ppuVar10);
            *(short **)(puVar24 + 0x38) = local_a90;
            *(undefined1 ***)(puVar24 + 0x30) = local_ac0;
            *(wchar_t **)(puVar24 + 0x28) = L"HandleCacheGame_DeliverPostReq";
            *(wchar_t **)(puVar24 + 0x20) = L"cache packet handler";
            *(undefined8 *)(puVar24 + -8) = 0x7ff6740d41e6;
            FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x720,
                             L"[%s], %s; sent post delivery success ack, gameTid:0x%I64X, postId:0x%I64X"
                            );
            lVar21 = local_9c0;
            uVar7 = *(undefined8 *)(DAT_7ff6742205a0 + 0x8a0);
            *(undefined8 *)(puVar24 + -8) = 0x7ff6740d4200;
            lVar21 = FUN_7ff674123750(uVar7,lVar21);
            if (lVar21 != 0) {
              lVar8 = *(longlong *)(lVar21 + 0x120);
              if (lVar8 == 0) {
                iVar15 = (int)local_a98[0];
                *(longlong *)(puVar24 + 0x40) = local_9c0;
                *(short **)(puVar24 + 0x38) = local_a90;
                *(int *)(puVar24 + 0x30) = iVar15;
                *(wchar_t **)(puVar24 + 0x28) = L"HandleCacheGame_DeliverPostReq";
                *(wchar_t **)(puVar24 + 0x20) = L"cache packet handler";
                *(undefined8 *)(puVar24 + -8) = 0x7ff6740d43fc;
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x736,
                                 L"== CRASH == [%s], %s; failed to get post box; recipient has no post-box, postKind:%d, postId:0x%I64X, recipientPcId:0x%I64X"
                                );
                iVar15 = (int)local_a98[0];
                *(longlong *)(puVar24 + 0x38) = local_9c0;
                *(short **)(puVar24 + 0x30) = local_a90;
                *(int *)(puVar24 + 0x28) = iVar15;
                *(wchar_t **)(puVar24 + 0x20) = L"HandleCacheGame_DeliverPostReq";
                *(undefined8 *)(puVar24 + -8) = 0x7ff6740d4439;
                FUN_7ff674131110(L"CachePacketHandler.cpp",0x736,
                                 L"== CRASH == [%s], %s; failed to get post box; recipient has no post-box, postKind:%d, postId:0x%I64X, recipientPcId:0x%I64X"
                                 ,L"cache packet handler");
              }
              else {
                pcVar9 = *(code **)(*DAT_7ff67421fd50 + 0x18);
                *(undefined8 *)(puVar24 + -8) = 0x7ff6740d423b;
                lVar19 = (*pcVar9)(DAT_7ff67421fd50,0x220,L"CachePacketHandler.cpp",0x726);
                if (lVar19 != 0) {
                  *(undefined8 *)(puVar24 + -8) = 0x7ff6740d4248;
                  uVar28 = FUN_7ff67410aa00(lVar19);
                }
                *(undefined8 *)(puVar24 + -8) = 0x7ff6740d4257;
                cVar13 = FUN_7ff67410acb0(uVar28,local_a98);
                if (cVar13 == '\0') {
                  iVar15 = (int)local_a98[0];
                  *(longlong *)(puVar24 + 0x40) = local_9c0;
                  *(short **)(puVar24 + 0x38) = local_a90;
                  *(int *)(puVar24 + 0x30) = iVar15;
                  *(wchar_t **)(puVar24 + 0x28) = L"HandleCacheGame_DeliverPostReq";
                  *(wchar_t **)(puVar24 + 0x20) = L"cache packet handler";
                  *(undefined8 *)(puVar24 + -8) = 0x7ff6740d4366;
                  FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x731,
                                   L"== CRASH == [%s], %s; failed to initialize post object, postKind:%d, postId:0x%I64X, recipientPcId:0x%I64X"
                                  );
                  iVar15 = (int)local_a98[0];
                  *(longlong *)(puVar24 + 0x38) = local_9c0;
                  *(short **)(puVar24 + 0x30) = local_a90;
                  *(int *)(puVar24 + 0x28) = iVar15;
                  *(wchar_t **)(puVar24 + 0x20) = L"HandleCacheGame_DeliverPostReq";
                  *(undefined8 *)(puVar24 + -8) = 0x7ff6740d43a3;
                  FUN_7ff674131110(L"CachePacketHandler.cpp",0x731,
                                   L"== CRASH == [%s], %s; failed to initialize post object, postKind:%d, postId:0x%I64X, recipientPcId:0x%I64X"
                                   ,L"cache packet handler");
                }
                else {
                  *(undefined8 *)(puVar24 + -8) = 0x7ff6740d426a;
                  iVar15 = FUN_7ff67410c2b0(lVar8,uVar28);
                  if (iVar15 == 0) {
                    *(undefined8 *)(puVar24 + 0x20) = uVar28;
                    lVar19 = local_9c0;
                    cVar13 = local_a98[0];
                    *(undefined8 *)(puVar24 + -8) = 0x7ff6740d4294;
                    FUN_7ff6740f0d90(DAT_7ff6742205a0 + 0x808,cVar13,lVar19,lVar8);
                    iVar15 = (int)local_a98[0];
                    *(longlong *)(puVar24 + 0x40) = local_9c0;
                    *(short **)(puVar24 + 0x38) = local_a90;
                    *(int *)(puVar24 + 0x30) = iVar15;
                    *(wchar_t **)(puVar24 + 0x28) = L"HandleCacheGame_DeliverPostReq";
                    *(wchar_t **)(puVar24 + 0x20) = L"cache packet handler";
                    *(undefined8 *)(puVar24 + -8) = 0x7ff6740d42d7;
                    FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x72b,
                                     L"[%s], %s; sent receipt post notify, postKind:%d, postId:0x%I64X, recipientPcId:0x%I64X"
                                    );
                  }
                  else {
                    iVar20 = (int)local_a98[0];
                    *(int *)(puVar24 + 0x48) = iVar15;
                    *(longlong *)(puVar24 + 0x40) = local_9c0;
                    *(short **)(puVar24 + 0x38) = local_a90;
                    *(int *)(puVar24 + 0x30) = iVar20;
                    *(wchar_t **)(puVar24 + 0x28) = L"HandleCacheGame_DeliverPostReq";
                    *(wchar_t **)(puVar24 + 0x20) = L"cache packet handler";
                    *(undefined8 *)(puVar24 + -8) = 0x7ff6740d4322;
                    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x72e,
                                     L"[%s], %s; failed to add post object, postKind:%d, postId:0x%I64X, recipientPcId:0x%I64X, errorCode:%d"
                                    );
                  }
                }
                *(undefined8 *)(puVar24 + -8) = 0x7ff6740d43b8;
                FUN_7ff674081210(uVar28,L"CachePacketHandler.cpp",0x733);
              }
              *(undefined8 *)(puVar24 + -8) = 0x7ff6740d444e;
              FUN_7ff674081210(lVar21,L"CachePacketHandler.cpp",0x738);
            }
            if ((local_c8 != (char *)0x0) && (*(int *)(local_c8 + -0x10) == 0xdddd)) {
              *(undefined8 *)(puVar24 + -8) = 0x7ff6740d446c;
              (*(code *)0x76158d78)();
            }
            *(wchar_t **)(puVar24 + 0x28) = L"HandleCacheGame_DeliverPostReq";
            *(wchar_t **)(puVar24 + 0x20) = L"cache packet handler";
            uVar28 = 0x73e;
            goto LAB_7ff6740d46f2;
          }
          *(uint *)(puVar24 + 0x108) = (uint)local_f2;
          *(short **)(puVar24 + 0x100) = local_9b8;
          *(longlong *)(puVar24 + 0xf8) = local_9c0;
          *(short **)(puVar24 + 0xf0) = local_a06;
          *(short **)(puVar24 + 0xe8) = local_a48;
          *(uint *)(puVar24 + 0xe0) = (uint)bStack_a49;
          *(uint *)(puVar24 + 0xd8) = (uint)bStack_a4a;
          *(uint *)(puVar24 + 0xd0) = (uint)bStack_a4b;
          *(uint *)(puVar24 + 200) = (uint)bStack_a4c;
          *(uint *)(puVar24 + 0xc0) = (uint)bStack_a4d;
          *(uint *)(puVar24 + 0xb8) = (uint)bStack_a4e;
          *(uint *)(puVar24 + 0xb0) = (uint)bStack_a4f;
          *(uint *)(puVar24 + 0xa8) = (uint)local_a50;
          *(uint *)(puVar24 + 0xa0) = (uint)uStack_a52;
          *(uint *)(puVar24 + 0x98) = (uint)uStack_a54;
          *(undefined4 *)(puVar24 + 0x90) = local_a58;
          *(undefined1 **)(puVar24 + 0x88) = local_a60;
          *(int *)(puVar24 + 0x80) = (int)local_a66[0];
          *(uint *)(puVar24 + 0x78) = (uint)bVar4;
          *(longlong **)(puVar24 + 0x70) = local_a70;
          *(uint *)(puVar24 + 0x68) = (uint)local_a77[0];
          *(uint *)(puVar24 + 0x60) = (uint)local_a78;
          *(short **)(puVar24 + 0x58) = local_a80;
          *(undefined8 *)(puVar24 + 0x50) = local_a88;
          *(short **)(puVar24 + 0x48) = local_a90;
          *(int *)(puVar24 + 0x40) = (int)local_a98[0];
          *(undefined1 ***)(puVar24 + 0x38) = local_ac0;
          *(int *)(puVar24 + 0x30) = local_ab0;
          *(wchar_t **)(puVar24 + 0x28) = L"HandleCacheGame_DeliverPostReq";
          *(wchar_t **)(puVar24 + 0x20) = L"cache packet handler";
          *(undefined8 *)(puVar24 + -8) = 0x7ff6740d4154;
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x710,
                           L"[%s], %s; failed to register post, dbRetValue:%d, gameTid:0x%I64X, postKind:%d, postId:0x%I64X, invoiceId:0x%I64X, serviceId:0x%I64X, postType:%d, deliveryReason:%d, postHint:%I64d, senderServiceType:%d, senderWid:%d, senderPcId:0x%I64X, senderAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, senderWorldName:%s, senderName:%s, recipientPcId:0x%I64X, recipientName:%s, postStatus:%d"
                          );
          if ((local_ab0 == 2) || (local_ab0 != 3)) {
            sVar14 = 3;
          }
          else {
            sVar14 = 0x32;
          }
        }
        else {
          local_ba0 = (undefined4 *)CONCAT44(local_ba0._4_4_,(int)sVar14);
          local_ba8 = (undefined1 **)CONCAT44(local_ba8._4_4_,10);
          local_bb0 = L"HandleCacheGame_DeliverPostReq";
          local_bb8 = L"cache packet handler";
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x6a1,
                           L"[%s], %s; invalid attached item count, maxItemCount:%d, attachedItemCount:%d"
                          );
          puVar24 = auStack_bd8;
          sVar14 = 0x2d;
        }
      }
    }
    else {
LAB_7ff6740d44bc:
      local_ad8 = (uint)local_f2;
      local_ae0 = local_9b8;
      local_ae8 = local_9c0;
      local_af0 = local_a06;
      local_af8 = local_a48;
      local_b00 = (uint)bStack_a49;
      local_b08 = (uint)bStack_a4a;
      local_b10 = (uint)bStack_a4b;
      local_b18 = (uint)bStack_a4c;
      local_b20 = (uint)bStack_a4d;
      local_b28 = (uint)bStack_a4e;
      local_b30 = (uint)bStack_a4f;
      local_b38 = (uint)local_a50;
      local_b40 = CONCAT44(local_b40._4_4_,(uint)uStack_a52);
      local_b48 = (undefined1 *)CONCAT44(local_b48._4_4_,(uint)uStack_a54);
      local_b50 = CONCAT44(local_b50._4_4_,local_a58);
      local_b58 = local_a60;
      local_b60 = CONCAT44(local_b60._4_4_,(int)local_a66[0]);
      local_b68 = (short *)CONCAT44(local_b68._4_4_,(uint)local_a68);
      local_b70 = local_a70;
      local_b78 = (undefined2 *)CONCAT44(local_b78._4_4_,(uint)local_a77[0]);
      local_b80 = CONCAT44(local_b80._4_4_,(uint)local_a78);
      local_b88 = local_a80;
      local_b90 = local_a88;
      local_b98 = local_a90;
      local_ba0 = (undefined4 *)CONCAT44(local_ba0._4_4_,(int)local_a98[0]);
      local_ba8 = local_ac0;
      local_bb0 = L"HandleCacheGame_DeliverPostReq";
      local_bb8 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x692,
                       L"[%s], %s; invalid post data, gameTid:0x%I64X, postKind:%d, postId:0x%I64X, invoiceId:0x%I64X, serviceId:0x%I64X, postType:%d, deliveryReason:%d, postHint:%I64d, senderServiceType:%d, senderWid:%d, senderPcId:0x%I64X, senderAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, senderWorldName:%s, senderName:%s, recipientPcId:0x%I64X, recipientName:%s, postStatus:%d"
                      );
      puVar24 = auStack_bd8;
      sVar14 = 0x2c;
    }
LAB_7ff6740d4655:
    *(int *)(puVar24 + 0x20) = (int)sVar14;
    lVar21 = local_aa8;
    ppuVar10 = local_ac0;
    *(undefined8 *)(puVar24 + -8) = 0x7ff6740d4676;
    FUN_7ff674134520(lVar21,&DAT_7ff67418d0c4,0x39,ppuVar10);
    *(int *)(puVar24 + 0x38) = (int)sVar14;
    *(undefined1 ***)(puVar24 + 0x30) = local_ac0;
    *(wchar_t **)(puVar24 + 0x28) = L"HandleCacheGame_DeliverPostReq";
    *(wchar_t **)(puVar24 + 0x20) = L"cache packet handler";
    *(undefined8 *)(puVar24 + -8) = 0x7ff6740d46b6;
    FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x743,
                     L"[%s], %s; sent post delivery failure ack, gameTid:0x%I64X, failReason:%d");
    if (local_ab8 != (undefined8 *)0x0) {
      pcVar9 = *(code **)*local_ab8;
      *(undefined8 *)(puVar24 + -8) = 0x7ff6740d46c4;
      (*pcVar9)();
    }
    if ((local_c8 != (char *)0x0) && (*(int *)(local_c8 + -0x10) == 0xdddd)) {
      *(undefined8 *)(puVar24 + -8) = 0x7ff6740d46e2;
      (*(code *)0x76158d78)();
    }
    uVar28 = 0x74a;
  }
  *(wchar_t **)(puVar24 + 0x28) = L"HandleCacheGame_DeliverPostReq";
  *(wchar_t **)(puVar24 + 0x20) = L"cache packet handler";
LAB_7ff6740d46f2:
  *(undefined8 *)(puVar24 + -8) = 0x7ff6740d470a;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",uVar28,L"[%s], %s; <END PACKET HANDLER>");
  *(undefined8 *)(puVar24 + -8) = 0x7ff6740d471b;
  return 1;
}



// ===== sub_54740  HandleCacheGame_RetrievePostCountReq  size=1086 =====

undefined8 HandleCacheGame_RetrievePostCountReq(undefined8 param_1,undefined8 param_2)

{
  longlong lVar1;
  short sVar2;
  longlong lVar3;
  longlong *plVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined1 local_res18 [8];
  longlong local_res20;
  undefined8 in_stack_ffffffffffffff70;
  undefined8 uVar11;
  undefined4 uVar12;
  undefined8 in_stack_ffffffffffffff78;
  undefined4 uVar13;
  undefined8 in_stack_ffffffffffffff80;
  undefined4 uVar14;
  undefined8 local_48;
  longlong local_40;
  
  uVar13 = (undefined4)((ulonglong)in_stack_ffffffffffffff78 >> 0x20);
  uVar14 = (undefined4)((ulonglong)in_stack_ffffffffffffff80 >> 0x20);
  uVar12 = (undefined4)((ulonglong)in_stack_ffffffffffffff70 >> 0x20);
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff674179fdc,local_res18,&local_48,&local_res20);
  iVar5 = 0;
  if (sVar2 == 0) {
    uVar12 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x756,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_RetrievePostCountReq");
    uVar11 = CONCAT44(uVar12,2);
  }
  else {
    if (local_res20 != 0) {
      lVar3 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0));
      local_40 = lVar3;
      if (lVar3 == 0) {
        uVar12 = 0x7ff6;
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x764,
                         L"[%s], %s; no such pc, tid:0x%I64X, pcId:0x%I64X",L"cache packet handler",
                         L"HandleCacheGame_RetrievePostCountReq",local_48,local_res20);
        FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x3d,local_48,local_res20,CONCAT44(uVar12,0x34));
      }
      else {
        lVar1 = *(longlong *)(lVar3 + 0x120);
        if (lVar1 == 0) {
          uVar12 = 0x7ff6;
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x76b,
                           L"[%s], %s; no post box, tid:0x%I64X, pcId:0x%I64X",
                           L"cache packet handler",L"HandleCacheGame_RetrievePostCountReq",local_48,
                           local_res20);
          FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x3d,local_48,local_res20,CONCAT44(uVar12,2));
          FUN_7ff674081210(lVar3,L"CachePacketHandler.cpp",0x76d);
        }
        else {
          (*(code *)0x7ffddd12d780)(lVar1);
          iVar9 = 0;
          iVar10 = 0;
          iVar8 = 0;
          for (plVar4 = *(longlong **)(lVar1 + 0x50); plVar4 != *(longlong **)(lVar1 + 0x58);
              plVar4 = plVar4 + 1) {
            lVar3 = *plVar4;
            if ((lVar3 != 0) &&
               ((*(char *)(lVar3 + 500) == '\x01' || (*(char *)(lVar3 + 500) == '\x02')))) {
              iVar9 = iVar9 + 1;
              if (*(char *)(lVar3 + 0x1f7) == '\0') {
                iVar10 = iVar10 + 1;
              }
              if (*(char *)(lVar3 + 0x1f6) != '\0') {
                iVar8 = iVar8 + 1;
              }
            }
          }
          (*(code *)0x7ffddd12d880)(lVar1);
          (*(code *)0x7ffddd12d780)(lVar1 + 0x28);
          iVar6 = 0;
          iVar7 = 0;
          for (plVar4 = *(longlong **)(lVar1 + 0x70); plVar4 != *(longlong **)(lVar1 + 0x78);
              plVar4 = plVar4 + 1) {
            lVar3 = *plVar4;
            if ((lVar3 != 0) &&
               ((*(char *)(lVar3 + 500) == '\x01' || (*(char *)(lVar3 + 500) == '\x02')))) {
              iVar5 = iVar5 + 1;
              if (*(char *)(lVar3 + 0x1f7) == '\0') {
                iVar6 = iVar6 + 1;
              }
              if (*(char *)(lVar3 + 0x1f6) != '\0') {
                iVar7 = iVar7 + 1;
              }
            }
          }
          (*(code *)0x7ffddd12d880)(lVar1 + 0x28);
          FUN_7ff674134520(param_1,"hqqiiiiii",0x3c,local_48,local_res20,CONCAT44(uVar12,iVar9),
                           CONCAT44(uVar13,iVar10),CONCAT44(uVar14,iVar8),iVar5,iVar6,iVar7);
          FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x779,
                           L"[%s], %s; sent retrive post count success ack, system-post-total:%d, system-post-unread:%d, system-post-attached:%d, user-post-total:%d, user-post-unread:%d, user-post-attached:%d, tid:0x%I64X, pcId:0x%I64X"
                           ,L"cache packet handler",L"HandleCacheGame_RetrievePostCountReq",iVar9,
                           iVar10,iVar8,iVar5,iVar6,iVar7,local_48,local_res20);
          FUN_7ff674081210(local_40,L"CachePacketHandler.cpp",0x77b);
        }
      }
      return 1;
    }
    uVar12 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x75d,
                     L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X",
                     L"cache packet handler",L"HandleCacheGame_RetrievePostCountReq",local_48,0);
    uVar11 = CONCAT44(uVar12,0x33);
  }
  FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x3d,local_48,local_res20,uVar11);
  return 1;
}



// ===== sub_54B80  HandleCacheGame_RetrievePostBriefListReq  size=952 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_RetrievePostBriefListReq(undefined8 param_1,undefined8 param_2)

{
  longlong lVar1;
  char cVar2;
  short sVar3;
  longlong lVar4;
  undefined *puVar5;
  undefined4 uVar6;
  undefined1 auStack_178 [32];
  wchar_t **local_158;
  wchar_t *local_150;
  undefined8 local_148;
  wchar_t *local_140;
  undefined8 local_138;
  wchar_t *local_130;
  undefined1 local_128 [8];
  undefined8 local_120;
  undefined1 local_118 [8];
  longlong *local_110;
  undefined8 local_108;
  undefined1 local_d0 [168];
  ulonglong local_28;
  
  local_120 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_178;
  local_158 = &local_130;
  sVar3 = FUN_7ff674132ab0(param_2,&DAT_7ff674179fdc,local_128,&local_138);
  if (sVar3 == 0) {
    local_150 = L"HandleCacheGame_RetrievePostBriefListReq";
    local_158 = (wchar_t **)0x7ff674187eb8;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x787,L"[%s], %s; failed to decompose packet");
    local_150 = (wchar_t *)CONCAT44(local_150._4_4_,2);
  }
  else {
    if (local_130 != (wchar_t *)0x0) {
      lVar4 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0));
      if (lVar4 != 0) {
        lVar1 = *(longlong *)(lVar4 + 0x120);
        if (lVar1 == 0) {
          local_140 = local_130;
          local_148 = local_138;
          local_150 = L"HandleCacheGame_RetrievePostBriefListReq";
          local_158 = (wchar_t **)0x7ff674187eb8;
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x79c,
                           L"[%s], %s; no post box, tid:0x%I64X, pcId:0x%I64X");
          local_150 = (wchar_t *)CONCAT44(local_150._4_4_,2);
          local_158 = (wchar_t **)local_130;
          FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x40,local_138);
          FUN_7ff674081210(lVar4,L"CachePacketHandler.cpp",0x79e);
          return 1;
        }
        FUN_7ff674120390(local_118,0x3f,"hiqqCqQQcqqqccQhsssCQihq;;CqQQcqqqccQhsssCQihq;;");
        FUN_7ff674132240(&local_110,local_d0);
        FUN_7ff674097190(local_118,2,local_138,local_130);
        cVar2 = FUN_7ff67410c610(lVar1,local_118);
        if (cVar2 == '\0') {
          local_140 = local_130;
          local_148 = local_138;
          local_150 = L"HandleCacheGame_RetrievePostBriefListReq";
          local_158 = (wchar_t **)0x7ff674187eb8;
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x7a8,
                           L"[%s], %s; packet compose fail, tid:0x%I64X, pcId:0x%I64X");
          local_150 = (wchar_t *)CONCAT44(local_150._4_4_,2);
          local_158 = (wchar_t **)local_130;
          FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x40,local_138);
          FUN_7ff674081210(lVar4,L"CachePacketHandler.cpp",0x7aa);
        }
        else {
          if (local_110 != (longlong *)0x0) {
            (**(code **)(*local_110 + 8))(local_110,local_108);
          }
          FUN_7ff674134550(param_1,&local_110);
          local_140 = local_130;
          local_148 = local_138;
          local_150 = L"HandleCacheGame_RetrievePostBriefListReq";
          local_158 = (wchar_t **)0x7ff674187eb8;
          FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x7b1,
                           L"[%s], %s; sent retrieve post brief list success ack, tid:0x%I64X, pcId:0x%I64X"
                          );
          FUN_7ff674081210(lVar4,L"CachePacketHandler.cpp",0x7b3);
        }
        FUN_7ff674132010(&local_110);
        return 1;
      }
      local_140 = local_130;
      local_148 = local_138;
      local_150 = L"HandleCacheGame_RetrievePostBriefListReq";
      local_158 = (wchar_t **)0x7ff674187eb8;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x795,
                       L"[%s], %s; no such pc, tid:0x%I64X, pcId:0x%I64X");
      local_150 = (wchar_t *)CONCAT44(local_150._4_4_,0x36);
      uVar6 = 0x40;
      puVar5 = &DAT_7ff674179cd8;
      goto LAB_7ff6740d4c25;
    }
    local_140 = (wchar_t *)0x0;
    local_148 = local_138;
    local_150 = L"HandleCacheGame_RetrievePostBriefListReq";
    local_158 = (wchar_t **)0x7ff674187eb8;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x78e,
                     L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X");
    local_150 = (wchar_t *)CONCAT44(local_150._4_4_,0x35);
  }
  uVar6 = 0x3e;
  puVar5 = &DAT_7ff674179fdc;
LAB_7ff6740d4c25:
  local_158 = (wchar_t **)local_130;
  FUN_7ff674134520(param_1,puVar5,uVar6,local_138);
  return 1;
}



// ===== sub_54F40  HandleCacheGame_RetrievePostReq  size=1509 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_RetrievePostReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  longlong lVar3;
  longlong lVar4;
  undefined1 auStack_198 [32];
  wchar_t *local_178;
  wchar_t *local_170;
  longlong *local_168;
  int local_160;
  longlong local_158;
  longlong local_150;
  char local_148 [8];
  longlong local_140;
  longlong local_138;
  undefined8 local_130;
  undefined1 local_128 [8];
  undefined8 local_120;
  undefined1 local_118 [8];
  longlong *local_110;
  undefined8 local_108;
  undefined1 local_d0 [168];
  ulonglong local_28;
  
  local_120 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_198;
  local_168 = &local_140;
  local_170 = (wchar_t *)&local_138;
  local_178 = (wchar_t *)local_148;
  sVar2 = FUN_7ff674132ab0(param_2,"hqQqq",local_128,&local_130);
  if (sVar2 == 0) {
    local_170 = L"HandleCacheGame_RetrievePostReq";
    local_178 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x7c2,L"[%s], %s; failed to decompose packet");
    local_160 = 2;
  }
  else if ((((local_148[0] == '\0') || (local_148[0] == '\x01')) && (local_138 != 0)) &&
          (local_140 != 0)) {
    lVar3 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),local_138);
    if (lVar3 != 0) {
      if (*(longlong *)(lVar3 + 0x120) == 0) {
        local_160 = (int)local_148[0];
        local_150 = local_140;
        local_158 = local_138;
        local_168 = (longlong *)local_130;
        local_170 = L"HandleCacheGame_RetrievePostReq";
        local_178 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x7d9,
                         L"[%s], %s; no post box, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                        );
        local_160 = 2;
        local_168 = (longlong *)local_140;
        local_170 = (wchar_t *)local_138;
        local_178 = (wchar_t *)CONCAT44(local_178._4_4_,(int)local_148[0]);
        FUN_7ff674134520(param_1,"hqQqqE",0x43,local_130);
        FUN_7ff674081210(lVar3,L"CachePacketHandler.cpp",0x7db);
        return 1;
      }
      lVar4 = FUN_7ff67410c540(*(longlong *)(lVar3 + 0x120),local_148[0],local_140);
      if (lVar4 == 0) {
        local_160 = (int)local_148[0];
        local_150 = local_140;
        local_158 = local_138;
        local_168 = (longlong *)local_130;
        local_170 = L"HandleCacheGame_RetrievePostReq";
        local_178 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x7e1,
                         L"[%s], %s; no such post, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                        );
        local_160 = 0x39;
        local_168 = (longlong *)local_140;
        local_170 = (wchar_t *)local_138;
        local_178 = (wchar_t *)CONCAT44(local_178._4_4_,(int)local_148[0]);
        FUN_7ff674134520(param_1,"hqQqqE",0x43,local_130);
        FUN_7ff674081210(lVar3,L"CachePacketHandler.cpp",0x7e3);
        return 1;
      }
      FUN_7ff674120390(local_118,0x42,"hiqQqqqQQcqqqccQhqssssCQqihqsQ;");
      FUN_7ff674132240(&local_110,local_d0);
      local_170 = (wchar_t *)local_140;
      local_178 = (wchar_t *)local_138;
      FUN_7ff674097190(local_118,4,local_130,(int)local_148[0]);
      (*(code *)0x7ffddd12d780)(lVar4 + 0x18);
      cVar1 = FUN_7ff67410bbf0(lVar4,local_118);
      if (((cVar1 == '\0') || (cVar1 = FUN_7ff67410bcb0(lVar4,local_118), cVar1 == '\0')) ||
         (cVar1 = FUN_7ff67410bfb0(lVar4,local_118), cVar1 == '\0')) {
        (*(code *)0x7ffddd12d880)(lVar4 + 0x18);
        local_160 = (int)local_148[0];
        local_150 = local_140;
        local_158 = local_138;
        local_168 = (longlong *)local_130;
        local_170 = L"HandleCacheGame_RetrievePostReq";
        local_178 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x7ed,
                         L"[%s], %s; packet compose fail, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                        );
        local_160 = 2;
        local_168 = (longlong *)local_140;
        local_170 = (wchar_t *)local_138;
        local_178 = (wchar_t *)CONCAT44(local_178._4_4_,(int)local_148[0]);
        FUN_7ff674134520(param_1,"hqQqqE",0x43,local_130);
        FUN_7ff674081210(lVar4,L"CachePacketHandler.cpp",0x7ef);
        FUN_7ff674081210(lVar3,L"CachePacketHandler.cpp",0x7f0);
        FUN_7ff674132010(&local_110);
        return 1;
      }
      (*(code *)0x7ffddd12d880)(lVar4 + 0x18);
      if (local_110 != (longlong *)0x0) {
        (**(code **)(*local_110 + 8))(local_110,local_108);
      }
      FUN_7ff674134550(param_1,&local_110);
      local_160 = (int)local_148[0];
      local_150 = local_140;
      local_158 = local_138;
      local_168 = (longlong *)local_130;
      local_170 = L"HandleCacheGame_RetrievePostReq";
      local_178 = L"cache packet handler";
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x7f7,
                       L"[%s], %s; sent retrieve post success ack, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                      );
      FUN_7ff674081210(lVar4,L"CachePacketHandler.cpp",0x7f9);
      FUN_7ff674081210(lVar3,L"CachePacketHandler.cpp",0x7fa);
      FUN_7ff674132010(&local_110);
      return 1;
    }
    local_160 = (int)local_148[0];
    local_150 = local_140;
    local_158 = local_138;
    local_168 = (longlong *)local_130;
    local_170 = L"HandleCacheGame_RetrievePostReq";
    local_178 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x7d2,
                     L"[%s], %s; no such pc, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                    );
    local_160 = 0x38;
  }
  else {
    local_160 = (int)local_148[0];
    local_150 = local_140;
    local_158 = local_138;
    local_168 = (longlong *)local_130;
    local_170 = L"HandleCacheGame_RetrievePostReq";
    local_178 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x7cb,
                     L"[%s], %s; invalid parameter, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                    );
    local_160 = 0x37;
  }
  local_168 = (longlong *)local_140;
  local_170 = (wchar_t *)local_138;
  local_178 = (wchar_t *)CONCAT44(local_178._4_4_,(int)local_148[0]);
  FUN_7ff674134520(param_1,"hqQqqE",0x43,local_130);
  return 1;
}



// ===== sub_55530  HandleCacheGame_DetachPostAttachmentReq  size=1920 =====

undefined8 HandleCacheGame_DetachPostAttachmentReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  int iVar3;
  longlong lVar4;
  longlong lVar5;
  int iVar6;
  undefined8 uVar7;
  char local_res18 [8];
  undefined1 local_res20 [8];
  char *pcVar8;
  undefined4 uVar9;
  undefined8 *puVar10;
  undefined4 uVar11;
  undefined8 local_38;
  longlong local_30;
  longlong local_28;
  undefined8 local_20;
  
  puVar10 = &local_38;
  pcVar8 = local_res18;
  sVar2 = FUN_7ff674132ab0(param_2,"hqQqqq",local_res20,&local_20,pcVar8,&local_28,&local_30,puVar10
                          );
  uVar11 = (undefined4)((ulonglong)puVar10 >> 0x20);
  uVar9 = (undefined4)((ulonglong)pcVar8 >> 0x20);
  if (sVar2 == 0) {
    uVar9 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x80a,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_DetachPostAttachmentReq");
    uVar7 = 2;
  }
  else {
    if ((((local_res18[0] == '\0') || (local_res18[0] == '\x01')) && (local_28 != 0)) &&
       (local_30 != 0)) {
      lVar4 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0));
      if (lVar4 == 0) {
        uVar9 = 0x7ff6;
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x81b,
                         L"[%s], %s; no such pc, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X, itemInstanceId:0x%I64X"
                         ,L"cache packet handler",L"HandleCacheGame_DetachPostAttachmentReq",
                         local_20,CONCAT44(uVar11,(int)local_res18[0]),local_28,local_30,local_38);
        FUN_7ff674134520(param_1,"hqQqqqE",0x46,local_20,CONCAT44(uVar9,(int)local_res18[0]),
                         local_28,local_30,local_38,0x3f);
        return 1;
      }
      if (*(longlong *)(lVar4 + 0x120) == 0) {
        uVar9 = 0x7ff6;
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x822,
                         L"[%s], %s; no post box, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X, itemInstanceId:0x%I64X"
                         ,L"cache packet handler",L"HandleCacheGame_DetachPostAttachmentReq",
                         local_20,CONCAT44(uVar11,(int)local_res18[0]),local_28,local_30,local_38);
        FUN_7ff674134520(param_1,"hqQqqqE",0x46,local_20,CONCAT44(uVar9,(int)local_res18[0]),
                         local_28,local_30,local_38,2);
        FUN_7ff674081210(lVar4,L"CachePacketHandler.cpp",0x824);
        return 1;
      }
      lVar5 = FUN_7ff67410c540(*(longlong *)(lVar4 + 0x120),local_res18[0],local_30);
      if (lVar5 == 0) {
        uVar9 = 0x7ff6;
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x82a,
                         L"[%s], %s; no such post, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X, itemInstanceId:0x%I64X"
                         ,L"cache packet handler",L"HandleCacheGame_DetachPostAttachmentReq",
                         local_20,CONCAT44(uVar11,(int)local_res18[0]),local_28,local_30,local_38);
        FUN_7ff674134520(param_1,"hqQqqqE",0x46,local_20,CONCAT44(uVar9,(int)local_res18[0]),
                         local_28,local_30,local_38,0x40);
        uVar7 = 0x82c;
      }
      else {
        cVar1 = FUN_7ff67410ba70(lVar5,local_38);
        if (cVar1 == '\0') {
          uVar9 = 0x7ff6;
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x831,
                           L"[%s], %s; invalid instance id, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X, itemInstanceId:0x%I64X"
                           ,L"cache packet handler",L"HandleCacheGame_DetachPostAttachmentReq",
                           local_20,CONCAT44(uVar11,(int)local_res18[0]),local_28,local_30,local_38)
          ;
          FUN_7ff674134520(param_1,"hqQqqqE",0x46,local_20,CONCAT44(uVar9,(int)local_res18[0]),
                           local_28,local_30,local_38,0x3e);
          FUN_7ff674081210(lVar5,L"CachePacketHandler.cpp",0x833);
          uVar7 = 0x834;
        }
        else {
          iVar3 = FUN_7ff67410b100(lVar5,local_38);
          iVar6 = (int)local_res18[0];
          if (iVar3 == 0) {
            FUN_7ff674134520(param_1,"hqQqqq",0x45,local_20,CONCAT44(uVar9,iVar6),local_28,local_30,
                             local_38);
            FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x855,
                             L"[%s], %s; sent detach post attachment success ack, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X, itemInstanceId:0x%I64X"
                             ,L"cache packet handler",L"HandleCacheGame_DetachPostAttachmentReq",
                             local_20,(int)local_res18[0],local_28,local_30,local_38);
            FUN_7ff674081210(lVar5,L"CachePacketHandler.cpp",0x857);
            uVar7 = 0x858;
          }
          else {
            if (iVar3 == 2) {
              uVar9 = 0x7ff6;
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x83c,
                               L"[%s], %s; invalid status, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X, itemInstanceId:0x%I64X"
                               ,L"cache packet handler",L"HandleCacheGame_DetachPostAttachmentReq",
                               local_20,CONCAT44(uVar11,iVar6),local_28,local_30,local_38);
              uVar7 = 0x42;
            }
            else if (iVar3 == 4) {
              uVar9 = 0x7ff6;
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x840,
                               L"[%s], %s; no such attachment, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X, itemInstanceId:0x%I64X"
                               ,L"cache packet handler",L"HandleCacheGame_DetachPostAttachmentReq",
                               local_20,CONCAT44(uVar11,iVar6),local_28,local_30,local_38);
              uVar7 = 0x41;
            }
            else {
              uVar9 = 0x7ff6;
              if (iVar3 == 5) {
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x844,
                                 L"[%s], %s; already detached, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X, itemInstanceId:0x%I64X"
                                 ,L"cache packet handler",L"HandleCacheGame_DetachPostAttachmentReq"
                                 ,local_20,CONCAT44(uVar11,iVar6),local_28,local_30,local_38);
                uVar7 = 0x43;
              }
              else {
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x848,
                                 L"[%s], %s; detach failed, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X, itemInstanceId:0x%I64X"
                                 ,L"cache packet handler",L"HandleCacheGame_DetachPostAttachmentReq"
                                 ,local_20,CONCAT44(uVar11,iVar6),local_28,local_30,local_38);
                uVar7 = 2;
              }
            }
            FUN_7ff674134520(param_1,"hqQqqqE",0x46,local_20,CONCAT44(uVar9,(int)local_res18[0]),
                             local_28,local_30,local_38,uVar7);
            FUN_7ff674081210(lVar5,L"CachePacketHandler.cpp",0x84d);
            uVar7 = 0x84e;
          }
        }
      }
      FUN_7ff674081210(lVar4,L"CachePacketHandler.cpp",uVar7);
      return 1;
    }
    uVar9 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x814,
                     L"[%s], %s; invalid parameter, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X, itemInstanceId:0x%I64X"
                     ,L"cache packet handler",L"HandleCacheGame_DetachPostAttachmentReq",local_20,
                     CONCAT44(uVar11,(int)local_res18[0]),local_28,local_30,local_38);
    uVar7 = 0x3e;
  }
  FUN_7ff674134520(param_1,"hqQqqqE",0x46,local_20,CONCAT44(uVar9,(int)local_res18[0]),local_28,
                   local_30,local_38,uVar7);
  return 1;
}



// ===== sub_56500  HandleCacheGame_DetachPostItemForInsertReq  size=1848 =====

undefined8 HandleCacheGame_DetachPostItemForInsertReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  undefined8 uVar8;
  char local_res18 [8];
  char local_res20 [8];
  undefined4 uVar9;
  char *pcVar10;
  undefined4 uVar11;
  longlong local_98;
  longlong local_90;
  undefined8 local_88;
  longlong local_80;
  undefined *local_78;
  char *local_70;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined2 *local_58;
  undefined8 local_50;
  longlong local_48;
  undefined8 local_40;
  
  local_40 = 0xfffffffffffffffe;
  lVar7 = 0;
  local_88 = 0;
  local_90 = 0;
  local_res18[0] = '\0';
  local_80 = 0;
  local_98 = 0;
  local_res20[0] = '\0';
  lVar5 = 0;
  lVar6 = 0;
  local_70 = "hqqQqqcb";
  local_68 = 8;
  local_64 = 1;
  local_78 = &DAT_7ff67419e9f0;
  local_60 = 2;
  pcVar10 = local_res20;
  sVar2 = FUN_7ff674132b50(param_2,&local_78,6,&local_88,&local_90,local_res18,&local_80,&local_98,
                           pcVar10);
  uVar11 = (undefined4)((ulonglong)pcVar10 >> 0x20);
  if ((sVar2 == 0) || (sVar2 = FUN_7ff674132ca0(param_2,&local_78,&local_58), sVar2 == 0)) {
    uVar9 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x8eb,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_DetachPostItemForInsertReq");
LAB_7ff6740d6b45:
    sVar2 = 2;
  }
  else {
    iVar3 = (int)local_res20[0];
    uVar8 = CONCAT44(uVar11,(int)local_res18[0]);
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x8ef,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, type:%d"
                     ,L"cache packet handler",L"HandleCacheGame_DetachPostItemForInsertReq",local_88
                     ,local_90,uVar8,local_80,local_98,iVar3);
    uVar11 = (undefined4)((ulonglong)uVar8 >> 0x20);
    if (((local_90 == 0) ||
        (((local_res18[0] != '\0' && (local_res18[0] != '\x01')) || (local_80 == 0)))) ||
       (local_98 == 0)) {
      uVar8 = CONCAT44(uVar11,(int)local_res18[0]);
      uVar9 = 0x7ff6;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x8f6,
                       L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, type:%d"
                       ,L"cache packet handler",L"HandleCacheGame_DetachPostItemForInsertReq",
                       local_88,local_90,uVar8,local_80,local_98,(int)local_res20[0]);
      uVar11 = (undefined4)((ulonglong)uVar8 >> 0x20);
      sVar2 = 0x44;
    }
    else {
      lVar5 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0));
      if (lVar5 == 0) {
        uVar8 = CONCAT44(uVar11,(int)local_res18[0]);
        uVar9 = 0x7ff6;
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x8fd,
                         L"[%s], %s; no such pc, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X"
                         ,L"cache packet handler",L"HandleCacheGame_DetachPostItemForInsertReq",
                         local_88,local_90,uVar8,local_80,local_98,iVar3);
        uVar11 = (undefined4)((ulonglong)uVar8 >> 0x20);
        sVar2 = 0x45;
      }
      else {
        if (*(longlong *)(lVar5 + 0x120) == 0) {
          uVar8 = CONCAT44(uVar11,(int)local_res18[0]);
          uVar9 = 0x7ff6;
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x904,
                           L"[%s], %s; no such post box, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X"
                           ,L"cache packet handler",L"HandleCacheGame_DetachPostItemForInsertReq",
                           local_88,local_90,uVar8,local_80,local_98,iVar3);
          uVar11 = (undefined4)((ulonglong)uVar8 >> 0x20);
          goto LAB_7ff6740d6b45;
        }
        lVar6 = FUN_7ff67410c540(*(longlong *)(lVar5 + 0x120),local_res18[0],local_80);
        if (lVar6 == 0) {
          uVar8 = CONCAT44(uVar11,(int)local_res18[0]);
          uVar9 = 0x7ff6;
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x90b,
                           L"[%s], %s; no such post, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X"
                           ,L"cache packet handler",L"HandleCacheGame_DetachPostItemForInsertReq",
                           local_88,local_90,uVar8,local_80,local_98,iVar3);
          uVar11 = (undefined4)((ulonglong)uVar8 >> 0x20);
          sVar2 = 0x46;
        }
        else {
          cVar1 = FUN_7ff67410ba70(lVar6,local_98);
          if (cVar1 == '\0') {
            uVar8 = CONCAT44(uVar11,(int)local_res18[0]);
            uVar9 = 0x7ff6;
            FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x911,
                             L"[%s], %s; invalid attachment instance id, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X"
                             ,L"cache packet handler",L"HandleCacheGame_DetachPostItemForInsertReq",
                             local_88,local_90,uVar8,local_80,local_98,iVar3);
            uVar11 = (undefined4)((ulonglong)uVar8 >> 0x20);
            sVar2 = 0x47;
          }
          else {
            iVar3 = FUN_7ff67410b100(lVar6,local_98);
            if (iVar3 == 0) {
              uVar8 = CONCAT44(uVar11,(int)local_res18[0]);
              FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x91c,
                               L"[%s], %s; succeeded to try detach post item, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X"
                               ,L"cache packet handler",
                               L"HandleCacheGame_DetachPostItemForInsertReq",local_88,local_90,uVar8
                               ,local_80,local_98);
              uVar11 = (undefined4)((ulonglong)uVar8 >> 0x20);
              local_48 = (**(code **)(*DAT_7ff67421fd50 + 0x18))
                                   (DAT_7ff67421fd50,0x40,L"CachePacketHandler.cpp",0x91e);
              if (local_48 != 0) {
                lVar7 = FUN_7ff6740980f0(local_48,param_1,local_88,local_90,lVar6,local_98);
              }
              cVar1 = FUN_7ff6741223e0(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),local_90,
                                       local_res20[0],local_50,*local_58,lVar7);
              if (cVar1 != '\0') {
                FUN_7ff674081210(lVar7,L"CachePacketHandler.cpp",0x930);
                FUN_7ff674081210(lVar6,L"CachePacketHandler.cpp",0x931);
                uVar8 = 0x932;
                goto LAB_7ff6740d6c0c;
              }
              iVar3 = (int)local_res20[0];
              uVar8 = CONCAT44(uVar11,(int)local_res18[0]);
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x921,
                               L"[%s], %s; failed to add insert cache operation, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, type:%d"
                               ,L"cache packet handler",
                               L"HandleCacheGame_DetachPostItemForInsertReq",local_88,local_90,uVar8
                               ,local_80,local_98,iVar3);
              uVar11 = (undefined4)((ulonglong)uVar8 >> 0x20);
              sVar2 = 0x48;
              iVar4 = FUN_7ff67410b290(lVar6,local_98,0);
              if (iVar4 == 0) {
                uVar8 = CONCAT44(uVar11,(int)local_res18[0]);
                uVar9 = 0x7ff6;
                FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x92a,
                                 L"[%s], %s; succeeded to rollback post item status, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X"
                                 ,L"cache packet handler",
                                 L"HandleCacheGame_DetachPostItemForInsertReq",local_88,local_90,
                                 uVar8,local_80,local_98,iVar3);
                uVar11 = (undefined4)((ulonglong)uVar8 >> 0x20);
              }
              else {
                uVar8 = CONCAT44(uVar11,(int)local_res18[0]);
                uVar9 = 0x7ff6;
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x927,
                                 L"[%s], %s; failed to rollback post item status, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, errorCode:%d"
                                 ,L"cache packet handler",
                                 L"HandleCacheGame_DetachPostItemForInsertReq",local_88,local_90,
                                 uVar8,local_80,local_98,iVar4);
                uVar11 = (undefined4)((ulonglong)uVar8 >> 0x20);
              }
            }
            else {
              uVar8 = CONCAT44(uVar11,(int)local_res18[0]);
              uVar9 = 0x7ff6;
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x918,
                               L"[%s], %s; failed to try detach post item, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, errorCode:%d"
                               ,L"cache packet handler",
                               L"HandleCacheGame_DetachPostItemForInsertReq",local_88,local_90,uVar8
                               ,local_80,local_98,iVar3);
              uVar11 = (undefined4)((ulonglong)uVar8 >> 0x20);
              sVar2 = 0x48;
            }
          }
        }
      }
    }
  }
  FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x4c,local_88,local_90,CONCAT44(uVar9,(int)sVar2));
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x939,
                   L"[%s], %s; sent detach post item for insert failure ack, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, failReason:%d"
                   ,L"cache packet handler",L"HandleCacheGame_DetachPostItemForInsertReq",local_88,
                   local_90,CONCAT44(uVar11,(int)local_res18[0]),local_80,local_98,(int)sVar2);
  if (lVar7 != 0) {
    FUN_7ff674081210(lVar7,L"CachePacketHandler.cpp",0x93b);
  }
  if (lVar6 != 0) {
    FUN_7ff674081210(lVar6,L"CachePacketHandler.cpp",0x93d);
  }
  if (lVar5 == 0) {
    return 1;
  }
  uVar8 = 0x93f;
LAB_7ff6740d6c0c:
  FUN_7ff674081210(lVar5,L"CachePacketHandler.cpp",uVar8);
  return 1;
}



// ===== sub_56C40  HandleCacheGame_DetachPostItemForUpdateReq  size=1779 =====

undefined8 HandleCacheGame_DetachPostItemForUpdateReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  int iVar3;
  longlong lVar4;
  longlong lVar5;
  longlong lVar6;
  int iVar7;
  undefined8 uVar8;
  char local_res18 [8];
  char local_res20 [8];
  undefined4 uVar9;
  char *pcVar10;
  undefined4 uVar12;
  ulonglong uVar11;
  longlong lVar13;
  short local_a8 [4];
  undefined8 local_a0;
  longlong local_98;
  undefined8 local_90;
  longlong local_88;
  longlong local_80;
  undefined *local_78;
  char *local_70;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined2 *local_58;
  undefined8 local_50;
  longlong local_48;
  undefined8 local_40;
  
  local_40 = 0xfffffffffffffffe;
  lVar6 = 0;
  local_90 = 0;
  local_98 = 0;
  local_res18[0] = '\0';
  local_88 = 0;
  local_a0 = 0;
  local_res20[0] = '\0';
  local_80 = 0;
  local_a8[0] = 0;
  lVar4 = 0;
  lVar5 = 0;
  local_70 = "hqqQqqcqhb";
  local_68 = 10;
  local_64 = 1;
  local_78 = &DAT_7ff67419e9f0;
  local_60 = 2;
  pcVar10 = local_res20;
  sVar2 = FUN_7ff674132b50(param_2,&local_78,8,&local_90,&local_98,local_res18,&local_88,&local_a0,
                           pcVar10,&local_80,local_a8);
  uVar12 = (undefined4)((ulonglong)pcVar10 >> 0x20);
  if ((sVar2 == 0) || (sVar2 = FUN_7ff674132ca0(param_2,&local_78,&local_58), sVar2 == 0)) {
    uVar9 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x95f,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_DetachPostItemForUpdateReq");
LAB_7ff6740d723e:
    sVar2 = 2;
  }
  else {
    iVar3 = (int)local_a8[0];
    iVar7 = (int)local_res20[0];
    uVar8 = CONCAT44(uVar12,(int)local_res18[0]);
    lVar13 = local_80;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x964,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, type:%d, updateTargetKey:0x%I64X, fieldCount:%d"
                     ,L"cache packet handler",L"HandleCacheGame_DetachPostItemForUpdateReq",local_90
                     ,local_98,uVar8,local_88,local_a0,iVar7,local_80,iVar3);
    uVar12 = (undefined4)((ulonglong)uVar8 >> 0x20);
    if (((local_98 == 0) ||
        (((local_res18[0] != '\0' && (local_res18[0] != '\x01')) || (local_88 == 0)))) ||
       (local_80 == 0)) {
      uVar8 = CONCAT44(uVar12,(int)local_res18[0]);
      uVar9 = 0x7ff6;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x96c,
                       L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, type:%d, updateTargetKey:0x%I64X, fieldCount:%d"
                       ,L"cache packet handler",L"HandleCacheGame_DetachPostItemForUpdateReq",
                       local_90,local_98,uVar8,local_88,local_a0,(int)local_res20[0],local_80,
                       (int)local_a8[0]);
      uVar12 = (undefined4)((ulonglong)uVar8 >> 0x20);
      sVar2 = 0x49;
    }
    else {
      lVar4 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),local_98);
      if (lVar4 == 0) {
        uVar8 = CONCAT44(uVar12,(int)local_res18[0]);
        uVar9 = 0x7ff6;
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x973,
                         L"[%s], %s; no such pc, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X"
                         ,L"cache packet handler",L"HandleCacheGame_DetachPostItemForUpdateReq",
                         local_90,local_98,uVar8,local_88,local_a0,iVar7,lVar13,iVar3);
        uVar12 = (undefined4)((ulonglong)uVar8 >> 0x20);
        sVar2 = 0x4a;
      }
      else {
        if (*(longlong *)(lVar4 + 0x120) == 0) {
          uVar8 = CONCAT44(uVar12,(int)local_res18[0]);
          uVar9 = 0x7ff6;
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x97a,
                           L"[%s], %s; no such post box, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X"
                           ,L"cache packet handler",L"HandleCacheGame_DetachPostItemForUpdateReq",
                           local_90,local_98,uVar8,local_88,local_a0,iVar7,lVar13,iVar3);
          uVar12 = (undefined4)((ulonglong)uVar8 >> 0x20);
          goto LAB_7ff6740d723e;
        }
        lVar5 = FUN_7ff67410c540(*(longlong *)(lVar4 + 0x120),local_res18[0],local_88);
        if (lVar5 == 0) {
          uVar8 = CONCAT44(uVar12,(int)local_res18[0]);
          uVar9 = 0x7ff6;
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x981,
                           L"[%s], %s; no such post, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X"
                           ,L"cache packet handler",L"HandleCacheGame_DetachPostItemForUpdateReq",
                           local_90,local_98,uVar8,local_88,local_a0,iVar7,lVar13,iVar3);
          uVar12 = (undefined4)((ulonglong)uVar8 >> 0x20);
          sVar2 = 0x4b;
        }
        else {
          cVar1 = FUN_7ff67410ba70(lVar5,local_a0);
          if (cVar1 == '\0') {
            uVar8 = CONCAT44(uVar12,(int)local_res18[0]);
            uVar9 = 0x7ff6;
            FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x987,
                             L"[%s], %s; invalid attachment instance id, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X"
                             ,L"cache packet handler",L"HandleCacheGame_DetachPostItemForUpdateReq",
                             local_90,local_98,uVar8,local_88,local_a0,iVar7,lVar13,iVar3);
            uVar12 = (undefined4)((ulonglong)uVar8 >> 0x20);
            sVar2 = 0x4c;
          }
          else {
            iVar3 = FUN_7ff67410b100(lVar5,local_a0);
            if (iVar3 == 0) {
              uVar11 = CONCAT44(uVar12,(int)local_res18[0]);
              FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x992,
                               L"[%s], %s; succeeded to try detach post item, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X"
                               ,L"cache packet handler",
                               L"HandleCacheGame_DetachPostItemForUpdateReq",local_90,local_98,
                               uVar11,local_88,local_a0);
              local_48 = (**(code **)(*DAT_7ff67421fd50 + 0x18))
                                   (DAT_7ff67421fd50,0x40,L"CachePacketHandler.cpp",0x994);
              if (local_48 != 0) {
                lVar6 = FUN_7ff674098620(local_48,param_1,local_90,local_98,lVar5,local_a0);
              }
              uVar11 = uVar11 & 0xffffffffffffff00;
              cVar1 = FUN_7ff6741226c0(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),local_98,
                                       local_res20[0],local_80,local_50,*local_58,local_a8[0],lVar6,
                                       uVar11);
              if (cVar1 != '\0') {
                FUN_7ff674081210(lVar6,L"CachePacketHandler.cpp",0x9a0);
                FUN_7ff674081210(lVar5,L"CachePacketHandler.cpp",0x9a1);
                uVar8 = 0x9a2;
                goto LAB_7ff6740d7307;
              }
              uVar8 = CONCAT44((int)(uVar11 >> 0x20),(int)local_res18[0]);
              uVar9 = 0x7ff6;
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x998,
                               L"[%s], %s; failed to add update cache operation, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, type:%d, updateTargetKey:0x%I64X, fieldCount:%d"
                               ,L"cache packet handler",
                               L"HandleCacheGame_DetachPostItemForUpdateReq",local_90,local_98,uVar8
                               ,local_88,local_a0,(int)local_res20[0],local_80,(int)local_a8[0]);
              uVar12 = (undefined4)((ulonglong)uVar8 >> 0x20);
              sVar2 = 0x4d;
            }
            else {
              uVar8 = CONCAT44(uVar12,(int)local_res18[0]);
              uVar9 = 0x7ff6;
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x98e,
                               L"[%s], %s; failed to try detach post item, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, errorCode:%d"
                               ,L"cache packet handler",
                               L"HandleCacheGame_DetachPostItemForUpdateReq",local_90,local_98,uVar8
                               ,local_88,local_a0,iVar3);
              uVar12 = (undefined4)((ulonglong)uVar8 >> 0x20);
              sVar2 = 0x4d;
            }
          }
        }
      }
    }
  }
  FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x4f,local_90,local_98,CONCAT44(uVar9,(int)sVar2));
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x9a9,
                   L"[%s], %s; sent detach post item for update failure ack, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, failReason:%d"
                   ,L"cache packet handler",L"HandleCacheGame_DetachPostItemForUpdateReq",local_90,
                   local_98,CONCAT44(uVar12,(int)local_res18[0]),local_88,local_a0,(int)sVar2);
  if (lVar6 != 0) {
    FUN_7ff674081210(lVar6,L"CachePacketHandler.cpp",0x9ab);
  }
  if (lVar5 != 0) {
    FUN_7ff674081210(lVar5,L"CachePacketHandler.cpp",0x9ad);
  }
  if (lVar4 == 0) {
    return 1;
  }
  uVar8 = 0x9af;
LAB_7ff6740d7307:
  FUN_7ff674081210(lVar4,L"CachePacketHandler.cpp",uVar8);
  return 1;
}



// ===== sub_57340  HandleCacheGame_MarkPostTypeToExpressReq  size=1437 =====

undefined8 HandleCacheGame_MarkPostTypeToExpressReq(undefined8 param_1,undefined8 param_2)

{
  short sVar1;
  int iVar2;
  longlong lVar3;
  longlong lVar4;
  int iVar5;
  undefined8 uVar6;
  char local_res18 [8];
  undefined1 local_res20 [8];
  char *pcVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  longlong local_38;
  longlong local_30;
  undefined8 local_28 [2];
  
  pcVar7 = local_res18;
  sVar1 = FUN_7ff674132ab0(param_2,"hqQqq",local_res20,local_28,pcVar7,&local_30,&local_38);
  uVar8 = (undefined4)((ulonglong)pcVar7 >> 0x20);
  if (sVar1 == 0) {
    uVar8 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x9bf,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_MarkPostTypeToExpressReq");
    uVar9 = 2;
  }
  else {
    if ((((local_res18[0] == '\0') || (local_res18[0] == '\x01')) && (local_30 != 0)) &&
       (local_38 != 0)) {
      lVar3 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),local_30);
      if (lVar3 == 0) {
        uVar8 = 0x7ff6;
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x9cf,
                         L"[%s], %s; no such pc, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                         ,L"cache packet handler",L"HandleCacheGame_MarkPostTypeToExpressReq",
                         local_28[0],(int)local_res18[0],local_30,local_38);
        FUN_7ff674134520(param_1,"hqQqqE",0x58,local_28[0],CONCAT44(uVar8,(int)local_res18[0]),
                         local_30,local_38,0x4f);
        return 1;
      }
      if (*(longlong *)(lVar3 + 0x120) == 0) {
        uVar8 = 0x7ff6;
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x9d6,
                         L"[%s], %s; no post box, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                         ,L"cache packet handler",L"HandleCacheGame_MarkPostTypeToExpressReq",
                         local_28[0],(int)local_res18[0],local_30,local_38);
        FUN_7ff674134520(param_1,"hqQqqE",0x58,local_28[0],CONCAT44(uVar8,(int)local_res18[0]),
                         local_30,local_38,2);
        FUN_7ff674081210(lVar3,L"CachePacketHandler.cpp",0x9d8);
        return 1;
      }
      lVar4 = FUN_7ff67410c540(*(longlong *)(lVar3 + 0x120),local_res18[0],local_38);
      if (lVar4 == 0) {
        uVar8 = 0x7ff6;
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x9de,
                         L"[%s], %s; no such post, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                         ,L"cache packet handler",L"HandleCacheGame_MarkPostTypeToExpressReq",
                         local_28[0],(int)local_res18[0],local_30,local_38);
        FUN_7ff674134520(param_1,"hqQqqE",0x58,local_28[0],CONCAT44(uVar8,(int)local_res18[0]),
                         local_30,local_38,0x50);
        uVar6 = 0x9e0;
      }
      else {
        iVar2 = FUN_7ff67410b960(lVar4);
        iVar5 = (int)local_res18[0];
        if (iVar2 == 0) {
          FUN_7ff674134520(param_1,"hqQqq",0x57,local_28[0],CONCAT44(uVar8,iVar5),local_30,local_38)
          ;
          FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x9fd,
                           L"[%s], %s; sent mark post type to express success ack, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                           ,L"cache packet handler",L"HandleCacheGame_MarkPostTypeToExpressReq",
                           local_28[0],(int)local_res18[0],local_30,local_38);
          FUN_7ff674081210(lVar4,L"CachePacketHandler.cpp",0x9ff);
          uVar6 = 0xa00;
        }
        else {
          if (iVar2 == 2) {
            uVar8 = 0x7ff6;
            FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x9e8,
                             L"[%s], %s; invalid status, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                             ,L"cache packet handler",L"HandleCacheGame_MarkPostTypeToExpressReq",
                             local_28[0],iVar5,local_30,local_38);
            uVar9 = 0x51;
          }
          else {
            uVar8 = 0x7ff6;
            if (iVar2 == 10) {
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x9ec,
                               L"[%s], %s; no such attachment, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                               ,L"cache packet handler",L"HandleCacheGame_MarkPostTypeToExpressReq",
                               local_28[0],iVar5,local_30,local_38);
              uVar9 = 0x52;
            }
            else {
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x9f0,
                               L"[%s], %s; change type failed, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                               ,L"cache packet handler",L"HandleCacheGame_MarkPostTypeToExpressReq",
                               local_28[0],iVar5,local_30,local_38);
              uVar9 = 2;
            }
          }
          FUN_7ff674134520(param_1,"hqQqqE",0x58,local_28[0],CONCAT44(uVar8,(int)local_res18[0]),
                           local_30,local_38,uVar9);
          FUN_7ff674081210(lVar4,L"CachePacketHandler.cpp",0x9f5);
          uVar6 = 0x9f6;
        }
      }
      FUN_7ff674081210(lVar3,L"CachePacketHandler.cpp",uVar6);
      return 1;
    }
    uVar8 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x9c8,
                     L"[%s], %s; invalid parameter, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                     ,L"cache packet handler",L"HandleCacheGame_MarkPostTypeToExpressReq",
                     local_28[0],(int)local_res18[0],local_30,local_38);
    uVar9 = 0x4e;
  }
  FUN_7ff674134520(param_1,"hqQqqE",0x58,local_28[0],CONCAT44(uVar8,(int)local_res18[0]),local_30,
                   local_38,uVar9);
  return 1;
}



// ===== sub_578E0  HandleCacheGame_ReadPostReq  size=1432 =====

undefined8 HandleCacheGame_ReadPostReq(undefined8 param_1,undefined8 param_2)

{
  short sVar1;
  int iVar2;
  undefined4 uVar3;
  longlong lVar4;
  longlong lVar5;
  int iVar6;
  undefined8 uVar7;
  char local_res18 [8];
  undefined1 local_res20 [8];
  char *pcVar8;
  undefined4 uVar9;
  longlong local_38;
  longlong local_30;
  undefined8 local_28 [2];
  
  pcVar8 = local_res18;
  sVar1 = FUN_7ff674132ab0(param_2,"hqQqq",local_res20,local_28,pcVar8,&local_30,&local_38);
  uVar3 = (undefined4)((ulonglong)pcVar8 >> 0x20);
  if (sVar1 == 0) {
    uVar3 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xa0f,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_ReadPostReq");
    uVar9 = 2;
  }
  else {
    if ((((local_res18[0] == '\0') || (local_res18[0] == '\x01')) && (local_30 != 0)) &&
       (local_38 != 0)) {
      lVar4 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),local_30);
      if (lVar4 == 0) {
        uVar3 = 0x7ff6;
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xa1f,
                         L"[%s], %s; no such pc, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                         ,L"cache packet handler",L"HandleCacheGame_ReadPostReq",local_28[0],
                         (int)local_res18[0],local_30,local_38);
        FUN_7ff674134520(param_1,"hqQqqE",0x52,local_28[0],CONCAT44(uVar3,(int)local_res18[0]),
                         local_30,local_38,0x3b);
        return 1;
      }
      if (*(longlong *)(lVar4 + 0x120) == 0) {
        uVar3 = 0x7ff6;
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xa26,
                         L"[%s], %s; no post box, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                         ,L"cache packet handler",L"HandleCacheGame_ReadPostReq",local_28[0],
                         (int)local_res18[0],local_30,local_38);
        FUN_7ff674134520(param_1,"hqQqqE",0x52,local_28[0],CONCAT44(uVar3,(int)local_res18[0]),
                         local_30,local_38,2);
        FUN_7ff674081210(lVar4,L"CachePacketHandler.cpp",0xa28);
        return 1;
      }
      lVar5 = FUN_7ff67410c540(*(longlong *)(lVar4 + 0x120),local_res18[0],local_38);
      if (lVar5 == 0) {
        uVar3 = 0x7ff6;
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xa2e,
                         L"[%s], %s; no such post, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                         ,L"cache packet handler",L"HandleCacheGame_ReadPostReq",local_28[0],
                         (int)local_res18[0],local_30,local_38);
        FUN_7ff674134520(param_1,"hqQqqE",0x52,local_28[0],CONCAT44(uVar3,(int)local_res18[0]),
                         local_30,local_38,0x3c);
        uVar7 = 0xa30;
      }
      else {
        iVar2 = FUN_7ff67410afe0(lVar5);
        iVar6 = (int)local_res18[0];
        if (iVar2 == 0) {
          FUN_7ff674134520(param_1,"hqQqq",0x51,local_28[0],CONCAT44(uVar3,iVar6),local_30,local_38)
          ;
          FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xa4c,
                           L"[%s], %s; sent read post success ack, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                           ,L"cache packet handler",L"HandleCacheGame_ReadPostReq",local_28[0],
                           (int)local_res18[0],local_30,local_38);
          FUN_7ff674081210(lVar5,L"CachePacketHandler.cpp",0xa4e);
          uVar7 = 0xa4f;
        }
        else {
          if (iVar2 == 8) {
            uVar9 = 0x7ff6;
            FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xa38,
                             L"[%s], %s; already read, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                             ,L"cache packet handler",L"HandleCacheGame_ReadPostReq",local_28[0],
                             iVar6,local_30,local_38);
            uVar3 = 0x3d;
          }
          else {
            uVar9 = 0x7ff6;
            if (iVar2 == 9) {
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xa3c,
                               L"[%s], %s; no such post, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                               ,L"cache packet handler",L"HandleCacheGame_ReadPostReq",local_28[0],
                               iVar6,local_30,local_38);
              uVar3 = 0x3c;
            }
            else {
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xa40,
                               L"[%s], %s; read post fail; db error, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                               ,L"cache packet handler",L"HandleCacheGame_ReadPostReq",local_28[0],
                               iVar6,local_30,local_38);
              uVar3 = 2;
            }
          }
          FUN_7ff674134520(param_1,"hqQqqE",0x52,local_28[0],CONCAT44(uVar9,(int)local_res18[0]),
                           local_30,local_38,uVar3);
          FUN_7ff674081210(lVar5,L"CachePacketHandler.cpp",0xa45);
          uVar7 = 0xa46;
        }
      }
      FUN_7ff674081210(lVar4,L"CachePacketHandler.cpp",uVar7);
      return 1;
    }
    uVar3 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xa18,
                     L"[%s], %s; invalid parameter, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                     ,L"cache packet handler",L"HandleCacheGame_ReadPostReq",local_28[0],
                     (int)local_res18[0],local_30,local_38);
    uVar9 = 0x3a;
  }
  FUN_7ff674134520(param_1,"hqQqqE",0x52,local_28[0],CONCAT44(uVar3,(int)local_res18[0]),local_30,
                   local_38,uVar9);
  return 1;
}



// ===== sub_57E80  HandleCacheGame_ArchivePostReq  size=1464 =====

undefined8 HandleCacheGame_ArchivePostReq(undefined8 param_1,undefined8 param_2)

{
  longlong lVar1;
  short sVar2;
  int iVar3;
  undefined4 uVar4;
  longlong lVar5;
  longlong lVar6;
  int iVar7;
  undefined8 uVar8;
  char local_res18 [8];
  undefined1 local_res20 [8];
  char *pcVar9;
  undefined4 uVar10;
  longlong local_38;
  longlong local_30;
  undefined8 local_28 [2];
  
  pcVar9 = local_res18;
  sVar2 = FUN_7ff674132ab0(param_2,"hqQqq",local_res20,local_28,pcVar9,&local_30,&local_38);
  uVar4 = (undefined4)((ulonglong)pcVar9 >> 0x20);
  if (sVar2 == 0) {
    uVar4 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xa5e,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_ArchivePostReq");
    uVar10 = 2;
  }
  else {
    if ((((local_res18[0] == '\0') || (local_res18[0] == '\x01')) && (local_30 != 0)) &&
       (local_38 != 0)) {
      lVar5 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),local_30);
      if (lVar5 == 0) {
        uVar4 = 0x7ff6;
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xa6e,
                         L"[%s], %s; no such pc, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                         ,L"cache packet handler",L"HandleCacheGame_ArchivePostReq",local_28[0],
                         (int)local_res18[0],local_30,local_38);
        FUN_7ff674134520(param_1,"hqQqqE",0x55,local_28[0],CONCAT44(uVar4,(int)local_res18[0]),
                         local_30,local_38,0x58);
        return 1;
      }
      lVar1 = *(longlong *)(lVar5 + 0x120);
      if (lVar1 == 0) {
        uVar4 = 0x7ff6;
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xa75,
                         L"[%s], %s; no post box, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                         ,L"cache packet handler",L"HandleCacheGame_ArchivePostReq",local_28[0],
                         (int)local_res18[0],local_30,local_38);
        FUN_7ff674134520(param_1,"hqQqqE",0x55,local_28[0],CONCAT44(uVar4,(int)local_res18[0]),
                         local_30,local_38,2);
        FUN_7ff674081210(lVar5,L"CachePacketHandler.cpp",0xa77);
      }
      else {
        lVar6 = FUN_7ff67410c540(lVar1,local_res18[0],local_38);
        if (lVar6 == 0) {
          uVar4 = 0x7ff6;
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xa7d,
                           L"[%s], %s; no such post, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                           ,L"cache packet handler",L"HandleCacheGame_ArchivePostReq",local_28[0],
                           (int)local_res18[0],local_30,local_38);
          FUN_7ff674134520(param_1,"hqQqqE",0x55,local_28[0],CONCAT44(uVar4,(int)local_res18[0]),
                           local_30,local_38,0x59);
          uVar8 = 0xa7f;
        }
        else {
          iVar3 = FUN_7ff67410b860(lVar6);
          if (iVar3 == 0) {
            FUN_7ff67410c430(lVar1,local_res18[0],local_38);
            FUN_7ff674134520(param_1,"hqQqq",0x54,local_28[0],CONCAT44(uVar4,(int)local_res18[0]),
                             local_30,local_38);
            FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xa9d,
                             L"[%s], %s; sent archive post success ack, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                             ,L"cache packet handler",L"HandleCacheGame_ArchivePostReq",local_28[0],
                             (int)local_res18[0],local_30,local_38);
            FUN_7ff674081210(lVar6,L"CachePacketHandler.cpp",0xa9f);
            uVar8 = 0xaa0;
          }
          else {
            iVar7 = (int)local_res18[0];
            if (iVar3 == 2) {
              uVar10 = 0x7ff6;
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xa8b,
                               L"[%s], %s; invalid status, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                               ,L"cache packet handler",L"HandleCacheGame_ArchivePostReq",
                               local_28[0],iVar7,local_30,local_38);
              uVar4 = 0x5b;
            }
            else {
              uVar10 = 0x7ff6;
              if (iVar3 == 3) {
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xa87,
                                 L"[%s], %s; already archived, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                                 ,L"cache packet handler",L"HandleCacheGame_ArchivePostReq",
                                 local_28[0],iVar7,local_30,local_38);
                uVar4 = 0x5a;
              }
              else {
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xa8f,
                                 L"[%s], %s; archive post fail; db error, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                                 ,L"cache packet handler",L"HandleCacheGame_ArchivePostReq",
                                 local_28[0],iVar7,local_30,local_38);
                uVar4 = 2;
              }
            }
            FUN_7ff674134520(param_1,"hqQqqE",0x55,local_28[0],CONCAT44(uVar10,(int)local_res18[0]),
                             local_30,local_38,uVar4);
            FUN_7ff674081210(lVar6,L"CachePacketHandler.cpp",0xa94);
            uVar8 = 0xa95;
          }
        }
        FUN_7ff674081210(lVar5,L"CachePacketHandler.cpp",uVar8);
      }
      return 1;
    }
    uVar4 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xa67,
                     L"[%s], %s; invalid parameter, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X"
                     ,L"cache packet handler",L"HandleCacheGame_ArchivePostReq",local_28[0],
                     (int)local_res18[0],local_30,local_38);
    uVar10 = 0x57;
  }
  FUN_7ff674134520(param_1,"hqQqqE",0x55,local_28[0],CONCAT44(uVar4,(int)local_res18[0]),local_30,
                   local_38,uVar10);
  return 1;
}



// ===== sub_58440  HandleCacheGame_LoadGuildListReq  size=1127 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_LoadGuildListReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  int iVar5;
  undefined1 auStack_1e8 [32];
  wchar_t *local_1c8;
  wchar_t *local_1c0;
  undefined8 local_1b8;
  undefined8 local_1b0;
  undefined8 local_1a8;
  undefined4 local_1a0;
  short local_198 [2];
  undefined2 local_194 [6];
  undefined *local_188;
  undefined4 local_180;
  undefined8 local_178;
  undefined8 *local_170;
  undefined8 local_168;
  longlong local_158;
  longlong local_150;
  undefined8 local_148;
  undefined4 local_138 [2];
  undefined **local_130;
  short *local_128;
  undefined8 local_120;
  undefined8 local_118;
  undefined *local_110;
  undefined2 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined *local_f0;
  undefined8 local_e8;
  undefined8 local_e0;
  undefined4 local_b4;
  undefined4 local_50;
  ulonglong local_48;
  
  local_148 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_1e8;
  local_1c0 = L"HandleCacheGame_LoadGuildListReq";
  local_1c8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xaa6,L"[%s], %s; <BEGIN PACKET HANDLER>");
  iVar5 = 0;
  local_194[0] = 0;
  local_198[0] = 1;
  local_188 = &DAT_7ff6741c38f8;
  local_180 = 5000;
  local_178 = 0;
  local_168 = 0;
  local_170 = (undefined8 *)
              (**(code **)(*DAT_7ff67421fd50 + 0x18))
                        (DAT_7ff67421fd50,0x18,
                         L"E:\\DailyBuild01\\CacheDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                         ,0x3c);
  *local_170 = local_170;
  local_170[1] = local_170;
  local_158 = 0;
  local_150 = 0;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff67418cf68,local_194,&local_178);
  if (sVar2 == 0) {
    local_1c0 = L"HandleCacheGame_LoadGuildListReq";
    local_1c8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xaaf,L"[%s], %s; failed to decompose packet");
    local_198[0] = 2;
  }
  else {
    local_1a8 = CONCAT44(local_1a8._4_4_,(undefined4)local_168);
    local_1b0 = local_178;
    local_1b8 = CONCAT44(local_1b8._4_4_,local_180);
    local_1c0 = L"HandleCacheGame_LoadGuildListReq";
    local_1c8 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xab3,
                     L"[%s], %s; decomposed packet, searchCount:%d, searchKey:0x%I64X, loadedGuildCount:%d"
                    );
    cVar1 = (**(code **)(local_188 + 8))(&local_188,local_198);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_188 + 0x10))(&local_188,local_198), cVar1 != '\0')) {
      local_128 = (short *)0x0;
      local_130 = (undefined **)0x0;
      local_120 = 0;
      local_118 = 0;
      local_110 = &DAT_7ff6741df6a8;
      local_100 = 0;
      local_f8 = 0;
      local_e8 = 0;
      local_e0 = 0;
      local_f0 = &DAT_7ff67419e9b0;
      local_b4 = 0xffffffff;
      local_50 = 0xffffffff;
      local_138[0] = 0;
      local_108 = 0x5a;
      FUN_7ff674096fd0(&local_f0,"hiCqccsqqqcqcqcqsiiiiqhCihq;Cchiiiiii;;",2);
      local_130 = &local_110;
      FUN_7ff674132240(&local_130,&local_f0);
      if ((local_128 == (short *)0x0) || ((ushort)(4000U - *local_128) < 2)) {
        FUN_7ff674132240(&local_130,&local_f0);
      }
      FUN_7ff67413a200(&local_f0,&local_130);
      puVar3 = local_170;
      for (puVar4 = (undefined8 *)*local_170; puVar4 != puVar3; puVar4 = (undefined8 *)*puVar4) {
        if (puVar4[2] != 0) {
          cVar1 = FUN_7ff6740f1560(puVar4[2],local_138);
          if (cVar1 != '\0') {
            cVar1 = FUN_7ff6740f73d0(local_158 + (longlong)iVar5 * 0x30,local_138);
            if ((cVar1 != '\0') &&
               (cVar1 = FUN_7ff6740f76a0(local_150 + (longlong)iVar5 * 0x30,local_138),
               cVar1 != '\0')) {
              FUN_7ff6740cc4b0(local_138);
              puVar3 = local_170;
              goto LAB_7ff6740d86f9;
            }
          }
          local_1b8 = local_178;
          local_1c0 = L"HandleCacheGame_LoadGuildListReq";
          local_1c8 = L"cache packet handler";
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xabd,
                           L"[%s], %s; failed to compose load guild list ok packet, searchKey:0x%I64X"
                          );
          FUN_7ff674132010(&local_130);
          goto LAB_7ff6740d884a;
        }
LAB_7ff6740d86f9:
        iVar5 = iVar5 + 1;
      }
      FUN_7ff67413a4d0(&local_f0);
      if (local_130 != (undefined **)0x0) {
        (**(code **)(*local_130 + 8))(local_130,local_128);
      }
      FUN_7ff674134550(param_1,&local_130);
      local_1a8 = CONCAT44(local_1a8._4_4_,(undefined4)local_168);
      local_1b0 = local_178;
      local_1b8 = CONCAT44(local_1b8._4_4_,local_180);
      local_1c0 = L"HandleCacheGame_LoadGuildListReq";
      local_1c8 = L"cache packet handler";
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xac3,
                       L"[%s], %s; sent load guild list success ack, searchCount:%d, searchKey:0x%I64X, loadedGuildCount:%d"
                      );
      FUN_7ff674132010(&local_130);
      local_1c0 = L"HandleCacheGame_LoadGuildListReq";
      local_1c8 = L"cache packet handler";
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xac6,L"[%s], %s; <END PACKET HANDLER>");
      goto LAB_7ff6740d8871;
    }
  }
  FUN_7ff674134520(param_1,&DAT_7ff674192ed8,0x5b,(int)local_198[0]);
  local_1a0 = (undefined4)local_168;
  local_1a8 = local_178;
  local_1b0 = CONCAT44(local_1b0._4_4_,local_180);
  local_1b8 = CONCAT44(local_1b8._4_4_,(int)local_198[0]);
  local_1c0 = L"HandleCacheGame_LoadGuildListReq";
  local_1c8 = L"cache packet handler";
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xacb,
                   L"[%s], %s; sent load guild list failure ack, failReason:%d, searchCount:%d, searchKey:0x%I64X, loadedGuildCount:%d"
                  );
LAB_7ff6740d884a:
  local_1c0 = L"HandleCacheGame_LoadGuildListReq";
  local_1c8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xace,L"[%s], %s; <END PACKET HANDLER>");
LAB_7ff6740d8871:
  FUN_7ff6740f5200(&local_188);
  return 1;
}



// ===== sub_588B0  HandleCacheGame_LoadGuildMemberListReq  size=1097 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_LoadGuildMemberListReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_1a8 [32];
  wchar_t *local_188;
  wchar_t *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined4 local_168;
  short local_158 [2];
  undefined2 local_154 [2];
  longlong local_150;
  undefined8 local_148 [2];
  undefined4 local_138;
  undefined8 local_130;
  undefined4 local_128 [2];
  undefined **local_120;
  undefined8 local_118;
  undefined8 local_110;
  undefined8 local_108;
  undefined *local_100;
  undefined2 local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined *local_e0;
  undefined8 local_d8;
  undefined8 local_d0;
  undefined4 local_a4;
  undefined4 local_40;
  ulonglong local_38;
  
  local_130 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_1a8;
  local_180 = L"HandleCacheGame_LoadGuildMemberListReq";
  local_188 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xad4,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_154[0] = 0;
  local_158[0] = 1;
  FUN_7ff6740f5800(&local_150);
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff67418cf68,local_154,local_148);
  if (sVar2 == 0) {
    local_180 = L"HandleCacheGame_LoadGuildMemberListReq";
    local_188 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xadd,L"[%s], %s; failed to decompose packet");
LAB_7ff6740d8c2c:
    local_158[0] = 2;
  }
  else {
    local_170 = CONCAT44(local_170._4_4_,local_138);
    local_178 = local_148[0];
    local_180 = L"HandleCacheGame_LoadGuildMemberListReq";
    local_188 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xae1,
                     L"[%s], %s; decomposed packet, guildId:0x%I64X, loadedGuildMemberCount:%d");
    if (*(int *)(DAT_7ff6742205a0 + 0x730) == 1) {
      local_178 = CONCAT44(local_178._4_4_,1);
      local_180 = L"HandleCacheGame_LoadGuildMemberListReq";
      local_188 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xae5,
                       L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d");
      local_180 = (wchar_t *)CONCAT44(local_180._4_4_,*(undefined4 *)(DAT_7ff6742205a0 + 0x730));
      local_188 = L"HandleCacheGame_LoadGuildMemberListReq";
      FUN_7ff674131110(L"CachePacketHandler.cpp",0xae5,
                       L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",
                       L"cache packet handler");
      goto LAB_7ff6740d8c2c;
    }
    cVar1 = (**(code **)(local_150 + 8))(&local_150,local_158);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_150 + 0x10))(&local_150,local_158), cVar1 != '\0')) {
      local_118 = 0;
      local_120 = (undefined **)0x0;
      local_110 = 0;
      local_108 = 0;
      local_100 = &DAT_7ff6741df6a8;
      local_f0 = 0;
      local_e8 = 0;
      local_d8 = 0;
      local_d0 = 0;
      local_e0 = &DAT_7ff67419e9b0;
      local_a4 = 0xffffffff;
      local_40 = 0xffffffff;
      local_128[0] = 0;
      local_f8 = 0x5d;
      FUN_7ff674096fd0(&local_e0,"hiqCqchhhshch;",2);
      local_120 = &local_100;
      FUN_7ff674132240(&local_120,&local_e0);
      sVar2 = FUN_7ff674097190(local_128,1,local_148[0]);
      if (sVar2 == 0) {
        local_170 = CONCAT44(local_170._4_4_,local_138);
        local_178 = local_148[0];
        local_180 = L"HandleCacheGame_LoadGuildMemberListReq";
        local_188 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xaf2,
                         L"[%s], %s; failed to compose guild member list packet, guildId:0x%I64X, loadedGuildMemberCount:%d"
                        );
        local_158[0] = 2;
        FUN_7ff674132010(&local_120);
      }
      else {
        cVar1 = LoadGuildMemberListJob__ComposeResponsePacket(&local_150,local_128);
        if (cVar1 != '\0') {
          if (local_120 != (undefined **)0x0) {
            (**(code **)(*local_120 + 8))(local_120,local_118);
          }
          FUN_7ff674134550(param_1,&local_120);
          local_170 = CONCAT44(local_170._4_4_,local_138);
          local_178 = local_148[0];
          local_180 = L"HandleCacheGame_LoadGuildMemberListReq";
          local_188 = L"cache packet handler";
          FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xaff,
                           L"[%s], %s; sent load guild member list success ack, guildId:0x%I64X, loadedGuildMemberCount:%d"
                          );
          FUN_7ff674132010(&local_120);
          local_180 = L"HandleCacheGame_LoadGuildMemberListReq";
          local_188 = L"cache packet handler";
          FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xb02,L"[%s], %s; <END PACKET HANDLER>");
          goto LAB_7ff6740d8cc5;
        }
        local_170 = CONCAT44(local_170._4_4_,local_138);
        local_178 = local_148[0];
        local_180 = L"HandleCacheGame_LoadGuildMemberListReq";
        local_188 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xaf8,
                         L"[%s], %s; failed to compose guild member list packet, guildId:0x%I64X, loadedGuildMemberCount:%d"
                        );
        local_158[0] = 2;
        FUN_7ff674132010(&local_120);
      }
    }
  }
  local_188 = (wchar_t *)CONCAT44(local_188._4_4_,(int)local_158[0]);
  FUN_7ff674134520(param_1,&DAT_7ff67418d0c4,0x5e,local_148[0]);
  local_168 = local_138;
  local_170 = local_148[0];
  local_178 = CONCAT44(local_178._4_4_,(int)local_158[0]);
  local_180 = L"HandleCacheGame_LoadGuildMemberListReq";
  local_188 = L"cache packet handler";
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xb07,
                   L"[%s], %s; sent load guild member list failure ack, failReason:%d, guildId:0x%I64X, loadedGuildMemberCount:%d"
                  );
  local_180 = L"HandleCacheGame_LoadGuildMemberListReq";
  local_188 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xb09,L"[%s], %s; <END PACKET HANDLER>");
LAB_7ff6740d8cc5:
  FUN_7ff6740f58f0(&local_150);
  return 1;
}



// ===== sub_58D00  HandleCacheGame_LoadGuildContentsListReq  size=1005 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_LoadGuildContentsListReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_248 [32];
  wchar_t *local_228;
  wchar_t *local_220;
  undefined8 local_218;
  undefined8 local_210;
  int local_208;
  short local_1f8 [2];
  undefined2 local_1f4 [6];
  undefined *local_1e8;
  undefined8 local_1e0;
  undefined8 local_1d8;
  undefined *local_1d0;
  undefined8 local_1c8;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined8 local_1b0;
  undefined8 local_1a0;
  undefined8 local_198;
  undefined8 local_190;
  undefined8 local_188;
  undefined *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 local_148;
  undefined4 local_138 [2];
  undefined **local_130;
  undefined8 local_128;
  undefined8 local_120;
  undefined8 local_118;
  undefined *local_110;
  undefined2 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined *local_f0;
  undefined8 local_e8;
  undefined8 local_e0;
  undefined4 local_b4;
  undefined4 local_50;
  ulonglong local_48;
  
  local_148 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_248;
  local_220 = L"HandleCacheGame_LoadGuildContentsListReq";
  local_228 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xb0f,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_1f4[0] = 0;
  local_1f8[0] = 1;
  local_1e8 = &DAT_7ff67419ebd8;
  local_1e0 = 0;
  local_1d8 = 0;
  local_1d0 = &DAT_7ff6741c3a00;
  local_1c8 = 0;
  local_1c0 = 0;
  local_1b8 = 0;
  local_1b0 = 0;
  local_1a0 = 0;
  local_198 = 0;
  local_190 = 0;
  local_188 = 0;
  local_180 = &DAT_7ff6741c3a98;
  local_178 = 0;
  local_170 = 0;
  local_168 = 0;
  local_160 = 0;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff67418cf68,local_1f4,&local_1d8);
  if (sVar2 == 0) {
    local_220 = L"HandleCacheGame_LoadGuildContentsListReq";
    local_228 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xb18,L"[%s], %s; failed to decompose packet");
  }
  else {
    cVar1 = (**(code **)(local_1e8 + 8))(&local_1e8,local_1f8);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_1e8 + 0x10))(&local_1e8,local_1f8), cVar1 != '\0')) {
      local_128 = 0;
      local_130 = (undefined **)0x0;
      local_120 = 0;
      local_118 = 0;
      local_110 = &DAT_7ff6741df6a8;
      local_100 = 0;
      local_f8 = 0;
      local_e8 = 0;
      local_e0 = 0;
      local_f0 = &DAT_7ff67419e9b0;
      local_b4 = 0xffffffff;
      local_50 = 0xffffffff;
      local_138[0] = 0;
      local_108 = 0x60;
      FUN_7ff674096fd0(&local_f0,"hiqCqQQQiQqsqqqihiiCcqs;Cihi;Cici;;CqsqqQCc;Cc;Ci;Cihi;;",2);
      local_130 = &local_110;
      FUN_7ff674132240(&local_130,&local_f0);
      sVar2 = FUN_7ff674097190(local_138,1,local_1d8);
      if (sVar2 == 0) {
        local_210 = local_1d8;
        local_218 = local_1e0;
        local_220 = L"HandleCacheGame_LoadGuildContentsListReq";
        local_228 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xb24,
                         L"[%s], %s; failed to compose load guild contents list ok packet, gameTid:0x%I64X, guildId:0x%I64X"
                        );
      }
      else {
        cVar1 = FUN_7ff6740f7af0(&local_1d0,local_138);
        if ((cVar1 != '\0') &&
           (cVar1 = LoadGuildUniformListJob__ComposeResponsePacket(&local_180,local_138),
           cVar1 != '\0')) {
          if (local_130 != (undefined **)0x0) {
            (**(code **)(*local_130 + 8))(local_130,local_128);
          }
          FUN_7ff674134550(param_1,&local_130);
          local_210 = local_1d8;
          local_218 = local_1e0;
          local_220 = L"HandleCacheGame_LoadGuildContentsListReq";
          local_228 = L"cache packet handler";
          FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xb31,
                           L"[%s], %s; sent load guild contents list success ack, gameTid:0x%I64X, guildId:0x%I64X"
                          );
          FUN_7ff674132010(&local_130);
          goto LAB_7ff6740d9080;
        }
        local_210 = local_1d8;
        local_218 = local_1e0;
        local_220 = L"HandleCacheGame_LoadGuildContentsListReq";
        local_228 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xb2a,
                         L"[%s], %s; failed to compose load guild contents list ok packet, gameTid:0x%I64X, guildId:0x%I64X"
                        );
      }
      local_1f8[0] = 2;
      FUN_7ff674132010(&local_130);
    }
    local_228 = (wchar_t *)CONCAT44(local_228._4_4_,(int)local_1f8[0]);
    FUN_7ff674134520(param_1,&DAT_7ff67418d0c4,0x61,local_1d8);
    local_208 = (int)local_1f8[0];
    local_210 = local_1d8;
    local_218 = local_1e0;
    local_220 = L"HandleCacheGame_LoadGuildContentsListReq";
    local_228 = L"cache packet handler";
    FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xb38,
                     L"[%s], %s; sent load guild contents list failure ack, gameTid:0x%I64X, guildId:0x%I64X, failReason:%d"
                    );
  }
LAB_7ff6740d9080:
  local_220 = L"HandleCacheGame_LoadGuildContentsListReq";
  local_228 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xb3b,L"[%s], %s; <END PACKET HANDLER>");
  local_1e8 = &DAT_7ff67419ebd8;
  FUN_7ff6740f9380(&local_180);
  FUN_7ff6740f78c0(&local_1d0);
  return 1;
}



// ===== sub_590F0  HandleCacheGame_LoadSeasonContentsGuildRankingRewardListReq  size=298 =====

undefined8
HandleCacheGame_LoadSeasonContentsGuildRankingRewardListReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 local_res8;
  undefined8 local_res10;
  undefined2 local_res18 [4];
  undefined8 uVar2;
  undefined *local_68;
  undefined1 local_60;
  undefined4 local_5e;
  undefined4 local_58;
  undefined8 local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined8 local_28;
  
  uVar2 = 0xfffffffffffffffe;
  local_res8 = param_1;
  local_res10 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xb41,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",
                   L"HandleCacheGame_LoadSeasonContentsGuildRankingRewardListReq",0xfffffffffffffffe
                  );
  local_res18[0] = 1;
  local_68 = &DAT_7ff6741c3bb8;
  local_60 = 0;
  local_5e = 0;
  local_58 = 1000;
  local_50 = 0;
  local_48 = 0;
  local_40 = 0;
  local_38 = 0;
  local_28 = 0;
  cVar1 = LoadSeasonContentsGuildRankingRewardListJob__Initialize(&local_68,&local_res10);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_68 + 8))(&local_68,local_res18);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_68 + 0x10))(&local_68,local_res18);
      if (cVar1 != '\0') {
        LoadSeasonContentsGuildRankingRewardListJob__ReplySuccess(&local_68,&local_res8);
        goto LAB_7ff6740d91d6;
      }
    }
    LoadSeasonContentsGuildRankingRewardListJob__ReplyFailure(&local_68,&local_res8,local_res18);
  }
LAB_7ff6740d91d6:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xb4f,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",
                   L"HandleCacheGame_LoadSeasonContentsGuildRankingRewardListReq",uVar2);
  FUN_7ff6740fe640(&local_68);
  return 1;
}



// ===== sub_59220  HandleCacheGame_LoadSeasonContentsGuildRankingLogListReq  size=300 =====

undefined8
HandleCacheGame_LoadSeasonContentsGuildRankingLogListReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 local_res8;
  undefined8 local_res10;
  undefined2 local_res18 [8];
  undefined8 uVar2;
  undefined *local_50;
  undefined2 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  
  uVar2 = 0xfffffffffffffffe;
  local_res8 = param_1;
  local_res10 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xb55,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",
                   L"HandleCacheGame_LoadSeasonContentsGuildRankingLogListReq",0xfffffffffffffffe);
  local_res18[0] = 1;
  local_50 = &DAT_7ff6741c3bd0;
  local_48 = 0;
  local_40 = 0;
  local_38 = 0;
  local_30 = 0;
  local_28 = 0;
  cVar1 = LoadSeasonContentsGuildRankingLogListJob__Initialize(&local_50,&local_res10);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_50 + 8))(&local_50,local_res18);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_50 + 0x10))(&local_50,local_res18);
      if (cVar1 != '\0') {
        LoadSeasonContentsGuildRankingLogListJob__ReplySuccess(&local_50,&local_res8);
        goto LAB_7ff6740d9312;
      }
    }
    LoadSeasonContentsGuildRankingLogListJob__ReplyFailure(&local_res8,local_res18);
  }
LAB_7ff6740d9312:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xb63,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",
                   L"HandleCacheGame_LoadSeasonContentsGuildRankingLogListReq",uVar2);
  FUN_7ff6740fef90(&local_50);
  return 1;
}



// ===== sub_59350  HandleCacheGame_UpdateSeasonContentsGuildCombatRecordReq  size=375 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8
HandleCacheGame_UpdateSeasonContentsGuildCombatRecordReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined1 auStack_4a8 [32];
  wchar_t *local_488;
  wchar_t *local_480;
  undefined2 local_478 [4];
  undefined8 local_470;
  undefined8 local_468;
  undefined8 local_460;
  undefined *local_458;
  undefined8 local_450;
  undefined1 local_448;
  undefined8 local_444;
  undefined8 local_43c;
  undefined8 local_434;
  undefined4 local_42c;
  undefined1 local_428;
  undefined1 local_420 [1000];
  undefined8 local_38;
  undefined8 local_30;
  ulonglong local_28;
  
  local_460 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_4a8;
  local_480 = L"HandleCacheGame_UpdateSeasonContentsGuildCombatRecordReq";
  local_488 = L"cache packet handler";
  local_470 = param_1;
  local_468 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xb69,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_478[0] = 1;
  local_458 = &DAT_7ff67419ed28;
  local_450 = 0;
  local_448 = 0;
  local_428 = 0;
  local_38 = 0;
  local_30 = 0;
  local_444 = 0;
  local_43c = 0;
  local_434 = 0;
  local_42c = 0;
  FUN_7ff67415857c(local_420,0,1000);
  cVar1 = UpdateSeasonContentsGuildCombatRecordJob__Initialize(&local_458,&local_468);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_458 + 8))(&local_458,local_478);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_458 + 0x10))(&local_458,local_478);
      if (cVar1 != '\0') {
        UpdateSeasonContentsGuildCombatRecordJob__ReplySuccess(&local_458,&local_470);
        goto LAB_7ff6740d947d;
      }
    }
    UpdateSeasonContentsGuildCombatRecordJob__ReplyFailure(&local_458,&local_470,local_478);
  }
LAB_7ff6740d947d:
  local_480 = L"HandleCacheGame_UpdateSeasonContentsGuildCombatRecordReq";
  local_488 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xb77,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_594D0  HandleCacheGame_TakeRankingRewardForGuildReq  size=344 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_TakeRankingRewardForGuildReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined1 auStack_138 [32];
  wchar_t *local_118;
  wchar_t *local_110;
  undefined2 local_108 [4];
  undefined8 local_100;
  undefined8 local_f8;
  undefined8 local_f0;
  undefined *local_e8;
  undefined8 local_e0;
  undefined1 local_d8;
  undefined4 local_d6;
  undefined8 local_d0;
  undefined1 local_c8 [144];
  undefined8 local_38;
  ulonglong local_28;
  
  local_f0 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_138;
  local_110 = L"HandleCacheGame_TakeRankingRewardForGuildReq";
  local_118 = L"cache packet handler";
  local_100 = param_1;
  local_f8 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xb7d,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_108[0] = 1;
  local_e8 = &DAT_7ff67419ed40;
  local_e0 = 0;
  local_d8 = 0;
  local_d6 = 0;
  local_d0 = 0;
  local_38 = 0;
  FUN_7ff67415857c(local_c8,0,0x90);
  cVar1 = TakeRankingRewardForGuildJob__Initialize(&local_e8,&local_f8);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_e8 + 8))(&local_e8,local_108);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_e8 + 0x10))(&local_e8,local_108);
      if (cVar1 != '\0') {
        TakeRankingRewardForGuildJob__ReplySuccess(&local_e8,&local_100);
        goto LAB_7ff6740d95e1;
      }
    }
    TakeRankingRewardForGuildJob__ReplyFailure(&local_e8,&local_100,local_108);
  }
LAB_7ff6740d95e1:
  local_110 = L"HandleCacheGame_TakeRankingRewardForGuildReq";
  local_118 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xb8b,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_59630  HandleCacheGame_UpdateGuildFlagBearerReq  size=279 =====

undefined8 HandleCacheGame_UpdateGuildFlagBearerReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 local_res8;
  undefined8 local_res10;
  undefined2 local_res18 [4];
  undefined8 uVar2;
  undefined *local_58;
  undefined8 local_50;
  undefined8 local_48;
  undefined1 local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined4 local_28;
  undefined8 local_20;
  
  uVar2 = 0xfffffffffffffffe;
  local_res8 = param_1;
  local_res10 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xb91,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_UpdateGuildFlagBearerReq",
                   0xfffffffffffffffe);
  local_res18[0] = 1;
  local_58 = &DAT_7ff67419eb90;
  local_50 = 0;
  local_48 = 0;
  local_40 = 0;
  local_38 = 0;
  local_30 = 0;
  local_28 = 0;
  local_20 = 0;
  cVar1 = UpdateGuildFlagBearerJob__Initialize(&local_58,&local_res10);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_58 + 8))(&local_58,local_res18);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_58 + 0x10))(&local_58,local_res18);
      if (cVar1 != '\0') {
        UpdateGuildFlagBearerJob__ReplySuccess(&local_58,&local_res8);
        goto LAB_7ff6740d970c;
      }
    }
    UpdateGuildFlagBearerJob__ReplyFailure(&local_58,&local_res8,local_res18);
  }
LAB_7ff6740d970c:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xb9f,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_UpdateGuildFlagBearerReq",uVar2);
  return 1;
}



// ===== sub_59750  HandleCacheGame_CreateGuildReq  size=1365 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_CreateGuildReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_2d8 [32];
  wchar_t *local_2b8;
  wchar_t *local_2b0;
  char *local_2a8;
  char *local_2a0;
  undefined8 local_298;
  undefined8 *local_290;
  undefined8 *local_288;
  undefined8 *local_280;
  undefined8 *local_278;
  undefined8 *local_270;
  undefined4 *local_268;
  undefined4 *local_260;
  undefined4 local_258;
  undefined4 local_250;
  short local_248 [2];
  undefined2 local_244 [2];
  undefined8 local_240;
  undefined *local_238;
  char *local_230;
  undefined8 local_228;
  char local_220;
  char local_21f;
  undefined8 local_21e [8];
  undefined8 local_1d8 [37];
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0 [8];
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined8 local_48;
  undefined2 local_40;
  ulonglong local_38;
  
  local_240 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_2d8;
  local_2b0 = L"HandleCacheGame_CreateGuildReq";
  local_2b8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xba5,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_244[0] = 0;
  local_248[0] = 1;
  local_238 = &DAT_7ff67419eba8;
  local_230 = (char *)0x0;
  FUN_7ff67415857c(&local_228,0,0x1a8);
  local_80 = 0;
  local_78 = 0;
  local_70 = 0;
  local_68 = 0;
  local_60 = 0;
  local_58 = 0;
  local_50 = 0;
  local_48 = 0;
  local_40 = 0;
  local_260 = local_a0;
  local_268 = &local_a4;
  local_270 = (undefined8 *)&local_a8;
  local_278 = (undefined8 *)&local_ac;
  local_280 = (undefined8 *)0x21;
  local_288 = &local_80;
  local_290 = local_1d8;
  local_298 = 0x21;
  local_2a0 = (char *)local_21e;
  local_2a8 = &local_21f;
  local_2b0 = (wchar_t *)&local_220;
  local_2b8 = (wchar_t *)&local_228;
  sVar2 = FUN_7ff674132ab0(param_2,"hqqccsqsiiii",local_244,&local_230);
  if (sVar2 == 0) {
    local_2b0 = L"HandleCacheGame_CreateGuildReq";
    local_2b8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",3000,L"[%s], %s; failed to decompose packet");
    local_248[0] = 2;
  }
  else {
    local_258 = local_a0[0];
    local_260 = (undefined4 *)CONCAT44(local_260._4_4_,local_a4);
    local_268 = (undefined4 *)CONCAT44(local_268._4_4_,local_a8);
    local_270 = (undefined8 *)CONCAT44(local_270._4_4_,local_ac);
    local_278 = &local_80;
    local_280 = (undefined8 *)local_1d8[0];
    local_288 = local_21e;
    local_290 = (undefined8 *)CONCAT44(local_290._4_4_,(int)local_21f);
    local_298 = CONCAT44(local_298._4_4_,(int)local_220);
    local_2a0 = (char *)local_228;
    local_2a8 = local_230;
    local_2b0 = L"HandleCacheGame_CreateGuildReq";
    local_2b8 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xbbc,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, guildType:%d, faction:%d, guildName:%s, guildLeaderPcId:0x%I64X, guildLeaderName:%s, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d"
                    );
    if (*(int *)(DAT_7ff6742205a0 + 0x730) == 1) {
      local_2a8 = (char *)CONCAT44(local_2a8._4_4_,1);
      local_2b0 = L"HandleCacheGame_CreateGuildReq";
      local_2b8 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xbc0,
                       L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d");
      local_2b0 = (wchar_t *)CONCAT44(local_2b0._4_4_,*(undefined4 *)(DAT_7ff6742205a0 + 0x730));
      local_2b8 = L"HandleCacheGame_CreateGuildReq";
      FUN_7ff674131110(L"CachePacketHandler.cpp",0xbc0,
                       L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",
                       L"cache packet handler");
      local_248[0] = 2;
    }
    else {
      cVar1 = (**(code **)(local_238 + 8))(&local_238,local_248);
      if ((cVar1 != '\0') &&
         (cVar1 = (**(code **)(local_238 + 0x10))(&local_238,local_248), cVar1 != '\0')) {
        local_290 = &local_80;
        local_298 = local_1d8[0];
        local_2a0 = (char *)local_21e;
        local_2a8 = (char *)CONCAT44(local_2a8._4_4_,(int)local_21f);
        local_2b0 = (wchar_t *)CONCAT44(local_2b0._4_4_,(int)local_220);
        local_2b8 = (wchar_t *)local_228;
        FUN_7ff674134520(param_1,"hqqccsqs",0x72,local_230);
        local_258 = local_a0[0];
        local_260 = (undefined4 *)CONCAT44(local_260._4_4_,local_a4);
        local_268 = (undefined4 *)CONCAT44(local_268._4_4_,local_a8);
        local_270 = (undefined8 *)CONCAT44(local_270._4_4_,local_ac);
        local_278 = &local_80;
        local_280 = (undefined8 *)local_1d8[0];
        local_288 = local_21e;
        local_290 = (undefined8 *)CONCAT44(local_290._4_4_,(int)local_21f);
        local_298 = CONCAT44(local_298._4_4_,(int)local_220);
        local_2a0 = (char *)local_228;
        local_2a8 = local_230;
        local_2b0 = L"HandleCacheGame_CreateGuildReq";
        local_2b8 = L"cache packet handler";
        FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xbc9,
                         L"[%s], %s; sent create guild success ack, gameTid:0x%I64X, guildId:0x%I64X, guildType:%d, faction:%d, guildName:%s, guildLeaderPcId:0x%I64X, guildLeaderName:%s, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d"
                        );
        local_2b0 = L"HandleCacheGame_CreateGuildReq";
        local_2b8 = L"cache packet handler";
        FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xbcb,L"[%s], %s; <END PACKET HANDLER>");
        return 1;
      }
    }
  }
  local_290 = &local_80;
  local_298 = local_1d8[0];
  local_2a0 = (char *)local_21e;
  local_2b0 = (wchar_t *)CONCAT44(local_2b0._4_4_,(int)local_220);
  local_2b8 = (wchar_t *)local_228;
  local_288._0_4_ = (int)local_248[0];
  local_2a8._0_4_ = (int)local_21f;
  FUN_7ff674134520(param_1,"hqqccsqsE",0x73,local_230);
  local_250 = local_a0[0];
  local_258 = local_a4;
  local_260 = (undefined4 *)CONCAT44(local_260._4_4_,local_a8);
  local_268 = (undefined4 *)CONCAT44(local_268._4_4_,local_ac);
  local_270 = &local_80;
  local_278 = (undefined8 *)local_1d8[0];
  local_280 = local_21e;
  local_288 = (undefined8 *)CONCAT44(local_288._4_4_,(int)local_21f);
  local_290 = (undefined8 *)CONCAT44(local_290._4_4_,(int)local_220);
  local_298 = local_228;
  local_2a0 = local_230;
  local_2a8 = (char *)CONCAT44(local_2a8._4_4_,(int)local_248[0]);
  local_2b0 = L"HandleCacheGame_CreateGuildReq";
  local_2b8 = L"cache packet handler";
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xbd0,
                   L"[%s], %s; sent create guild failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, guildType:%d, faction:%d, guildName:%s, guildLeaderPcId:0x%I64X, guildLeaderName:%s, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d"
                  );
  local_2b0 = L"HandleCacheGame_CreateGuildReq";
  local_2b8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xbd2,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_59CB0  HandleCacheGame_DeleteGuildReq  size=693 =====

undefined8 HandleCacheGame_DeleteGuildReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [4];
  undefined2 local_res20 [4];
  undefined8 in_stack_ffffffffffffff88;
  undefined8 uVar3;
  undefined4 uVar4;
  undefined *local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38 [2];
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xbd8,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_DeleteGuildReq");
  local_res20[0] = 0;
  local_res18[0] = 1;
  local_50 = &DAT_7ff6741c3958;
  local_48 = 0;
  local_40 = 0;
  local_38[0] = 0;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff674179784,local_res20,&local_48,&local_40,local_38);
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xbe3,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_DeleteGuildReq");
    local_res18[0] = 2;
  }
  else {
    uVar3 = local_48;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xbe7,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X",
                     L"cache packet handler",L"HandleCacheGame_DeleteGuildReq",local_48,local_40,
                     local_38[0]);
    uVar4 = (undefined4)((ulonglong)uVar3 >> 0x20);
    cVar1 = (**(code **)(local_50 + 8))(&local_50,local_res18);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_50 + 0x10))(&local_50,local_res18), cVar1 != '\0')) {
      FUN_7ff674134520(param_1,&DAT_7ff674179784,0x75,local_48,local_40,local_38[0]);
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xbed,
                       L"[%s], %s; sent delete guild success ack, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X"
                       ,L"cache packet handler",L"HandleCacheGame_DeleteGuildReq",local_48,local_40,
                       local_38[0]);
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xbef,L"[%s], %s; <END PACKET HANDLER>",
                       L"cache packet handler",L"HandleCacheGame_DeleteGuildReq");
      return 1;
    }
  }
  FUN_7ff674134520(param_1,"hqqqE",0x76,local_48,local_40,local_38[0],
                   CONCAT44(uVar4,(int)local_res18[0]));
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xbf4,
                   L"[%s], %s; sent delete guild failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X"
                   ,L"cache packet handler",L"HandleCacheGame_DeleteGuildReq",(int)local_res18[0],
                   local_48,local_40,local_38[0]);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xbf6,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_DeleteGuildReq");
  return 1;
}



// ===== sub_59F70  HandleCacheGame_JoinGuildReq  size=925 =====

undefined8 HandleCacheGame_JoinGuildReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  int iVar3;
  short local_res18 [4];
  undefined2 local_res20 [4];
  undefined2 *puVar4;
  undefined8 uVar5;
  undefined4 uVar6;
  longlong lVar7;
  undefined8 uVar8;
  undefined4 uVar9;
  undefined8 in_stack_ffffffffffffff88;
  undefined8 uVar10;
  undefined4 uVar11;
  undefined8 in_stack_ffffffffffffff90;
  undefined4 uVar13;
  undefined8 uVar12;
  undefined *local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined2 local_30;
  
  uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar13 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xbfc,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_JoinGuildReq");
  local_res20[0] = 0;
  local_res18[0] = 1;
  local_50 = &DAT_7ff67419ebc0;
  local_48 = 0;
  local_40 = 0;
  local_38 = 0;
  local_30 = 0;
  lVar7 = (longlong)&local_30 + 1;
  puVar4 = &local_30;
  sVar2 = FUN_7ff674132ab0(param_2,"hqqqcQ",local_res20,&local_48,&local_40,&local_38,puVar4,lVar7);
  uVar6 = (undefined4)((ulonglong)puVar4 >> 0x20);
  uVar9 = (undefined4)((ulonglong)lVar7 >> 0x20);
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xc09,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_JoinGuildReq");
    local_res18[0] = 2;
  }
  else {
    iVar3 = (int)local_30._1_1_;
    uVar12 = CONCAT44(uVar13,(int)(char)local_30);
    uVar5 = local_48;
    uVar8 = local_40;
    uVar10 = local_38;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xc0d,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d, joinType:%d"
                     ,L"cache packet handler",L"HandleCacheGame_JoinGuildReq",local_48,local_40,
                     local_38,uVar12,iVar3);
    uVar6 = (undefined4)((ulonglong)uVar5 >> 0x20);
    if (*(int *)(DAT_7ff6742205a0 + 0x730) == 1) {
      uVar5 = CONCAT44(uVar6,1);
      uVar13 = 0x7ff6;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xc11,
                       L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",
                       L"cache packet handler",L"HandleCacheGame_JoinGuildReq",uVar5,uVar8,uVar10,
                       uVar12,iVar3);
      uVar6 = (undefined4)((ulonglong)uVar5 >> 0x20);
      uVar9 = (undefined4)((ulonglong)uVar8 >> 0x20);
      uVar11 = (undefined4)((ulonglong)uVar10 >> 0x20);
      FUN_7ff674131110(L"CachePacketHandler.cpp",0xc11,
                       L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",
                       L"cache packet handler",L"HandleCacheGame_JoinGuildReq",
                       CONCAT44(uVar13,*(undefined4 *)(DAT_7ff6742205a0 + 0x730)));
      local_res18[0] = 2;
    }
    else {
      cVar1 = (**(code **)(local_50 + 8))(&local_50,local_res18);
      uVar9 = (undefined4)((ulonglong)uVar8 >> 0x20);
      uVar11 = (undefined4)((ulonglong)uVar10 >> 0x20);
      uVar13 = (undefined4)((ulonglong)uVar12 >> 0x20);
      if ((cVar1 != '\0') &&
         (cVar1 = (**(code **)(local_50 + 0x10))(&local_50,local_res18), cVar1 != '\0')) {
        FUN_7ff674134520(param_1,"hqqqcQ",0x78,local_48,local_40,local_38,
                         CONCAT44(uVar6,(int)(char)local_30),CONCAT44(uVar9,(int)local_30._1_1_));
        FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xc1a,
                         L"[%s], %s; sent join guild success ack, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d, joinType:%d"
                         ,L"cache packet handler",L"HandleCacheGame_JoinGuildReq",local_48,local_40,
                         local_38,CONCAT44(uVar13,(int)(char)local_30),(int)local_30._1_1_);
        FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xc1c,L"[%s], %s; <END PACKET HANDLER>",
                         L"cache packet handler",L"HandleCacheGame_JoinGuildReq");
        return 1;
      }
    }
  }
  FUN_7ff674134520(param_1,"hqqqcQE",0x79,local_48,local_40,local_38,
                   CONCAT44(uVar6,(int)(char)local_30),CONCAT44(uVar9,(int)local_30._1_1_),
                   CONCAT44(uVar11,(int)local_res18[0]));
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xc21,
                   L"[%s], %s; sent join guild failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d, joinType:%d"
                   ,L"cache packet handler",L"HandleCacheGame_JoinGuildReq",(int)local_res18[0],
                   local_48,local_40,local_38,(int)(char)local_30,(int)local_30._1_1_);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xc23,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_JoinGuildReq");
  return 1;
}



// ===== sub_5A6E0  HandleCacheGame_DelegateGuildLeaderReq  size=753 =====

undefined8 HandleCacheGame_DelegateGuildLeaderReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [4];
  undefined2 local_res20 [4];
  undefined8 in_stack_ffffffffffffff80;
  undefined8 uVar3;
  undefined4 uVar4;
  undefined *local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined8 local_30;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffff80 >> 0x20);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xc50,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_DelegateGuildLeaderReq");
  local_res20[0] = 0;
  local_res18[0] = 1;
  local_50 = &DAT_7ff6741c3988;
  local_48 = 0;
  local_40 = 0;
  local_38 = 0;
  local_30 = 0;
  sVar2 = FUN_7ff674132ab0(param_2,"hqqqq",local_res20,&local_48,&local_40,&local_38,&local_30);
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xc5c,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_DelegateGuildLeaderReq");
    local_res18[0] = 2;
  }
  else {
    uVar3 = local_40;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xc60,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, oldLeaderPcId:0x%I64X, newLeaderPcId:0x%I64X"
                     ,L"cache packet handler",L"HandleCacheGame_DelegateGuildLeaderReq",local_48,
                     local_40,local_38,local_30);
    uVar4 = (undefined4)((ulonglong)uVar3 >> 0x20);
    cVar1 = (**(code **)(local_50 + 8))(&local_50,local_res18);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_50 + 0x10))(&local_50,local_res18), cVar1 != '\0')) {
      FUN_7ff674134520(param_1,"hqqqq",0x7e,local_48,local_40,local_38,local_30);
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xc66,
                       L"[%s], %s; sent delegate guild leader success ack, gameTid:0x%I64X, guildId:0x%I64X, oldLeaderPcId:0x%I64X, newLeaderPcId:0x%I64X"
                       ,L"cache packet handler",L"HandleCacheGame_DelegateGuildLeaderReq",local_48,
                       local_40,local_38,local_30);
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xc68,L"[%s], %s; <END PACKET HANDLER>",
                       L"cache packet handler",L"HandleCacheGame_DelegateGuildLeaderReq");
      return 1;
    }
  }
  FUN_7ff674134520(param_1,"hqqqqE",0x7f,local_48,local_40,local_38,local_30,
                   CONCAT44(uVar4,(int)local_res18[0]));
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xc6d,
                   L"[%s], %s; sent delegate guild leader failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, oldLeaderPcId:0x%I64X, newLeaderPcId:0x%I64X"
                   ,L"cache packet handler",L"HandleCacheGame_DelegateGuildLeaderReq",
                   (int)local_res18[0],local_48,local_40,local_38,local_30);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xc6f,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_DelegateGuildLeaderReq");
  return 1;
}



// ===== sub_5B190  HandleCacheGame_UpdateGuildNotificationMessageReq  size=760 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_UpdateGuildNotificationMessageReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_1a8 [32];
  wchar_t *local_188;
  wchar_t *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined1 *local_168;
  undefined1 *local_160;
  short local_158 [2];
  undefined2 local_154 [2];
  undefined8 local_150;
  undefined *local_148;
  undefined8 local_140;
  undefined8 local_138;
  undefined1 local_130 [248];
  ulonglong local_38;
  
  local_150 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_1a8;
  local_180 = L"HandleCacheGame_UpdateGuildNotificationMessageReq";
  local_188 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xcbf,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_154[0] = 0;
  local_158[0] = 1;
  local_148 = &DAT_7ff6741c39b8;
  local_140 = 0;
  local_138 = 0;
  FUN_7ff67415857c(local_130,0,0xf2);
  local_178 = 0x79;
  local_180 = (wchar_t *)local_130;
  local_188 = (wchar_t *)&local_138;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff674195464,local_154,&local_140);
  if (sVar2 == 0) {
    local_180 = L"HandleCacheGame_UpdateGuildNotificationMessageReq";
    local_188 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xcca,L"[%s], %s; failed to decompose packet");
    local_158[0] = 2;
  }
  else {
    local_168 = local_130;
    local_170 = local_138;
    local_178 = local_140;
    local_180 = L"HandleCacheGame_UpdateGuildNotificationMessageReq";
    local_188 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xcce,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, notificationMessage:%s"
                    );
    cVar1 = (**(code **)(local_148 + 8))(&local_148,local_158);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_148 + 0x10))(&local_148,local_158), cVar1 != '\0')) {
      local_188 = (wchar_t *)local_138;
      FUN_7ff674134520(param_1,&DAT_7ff674179fdc,0x84,local_140);
      local_168 = local_130;
      local_170 = local_138;
      local_178 = local_140;
      local_180 = L"HandleCacheGame_UpdateGuildNotificationMessageReq";
      local_188 = L"cache packet handler";
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xcd4,
                       L"[%s], %s; sent update guild notification message success ack, gameTid:0x%I64X, guildId:0x%I64X, notificationMessage:%s"
                      );
      local_180 = L"HandleCacheGame_UpdateGuildNotificationMessageReq";
      local_188 = L"cache packet handler";
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xcd6,L"[%s], %s; <END PACKET HANDLER>");
      return 1;
    }
  }
  local_180 = (wchar_t *)CONCAT44(local_180._4_4_,(int)local_158[0]);
  local_188 = (wchar_t *)local_138;
  FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x85,local_140);
  local_160 = local_130;
  local_168 = (undefined1 *)local_138;
  local_170 = local_140;
  local_178 = CONCAT44(local_178._4_4_,(int)local_158[0]);
  local_180 = L"HandleCacheGame_UpdateGuildNotificationMessageReq";
  local_188 = L"cache packet handler";
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xcdb,
                   L"[%s], %s; sent update guild notification message failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, notificationMessage:%s"
                  );
  local_180 = L"HandleCacheGame_UpdateGuildNotificationMessageReq";
  local_188 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xcdd,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_5B490  HandleCacheGame_UpdateGuildGradeAuthorityReq  size=823 =====

undefined8 HandleCacheGame_UpdateGuildGradeAuthorityReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [4];
  undefined2 local_res20 [4];
  undefined4 uVar3;
  longlong lVar4;
  undefined8 uVar5;
  undefined4 uVar6;
  undefined8 *puVar7;
  undefined8 uVar8;
  undefined4 uVar9;
  longlong lVar10;
  undefined8 uVar11;
  undefined4 uVar12;
  undefined *local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined8 local_30;
  
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xce3,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_UpdateGuildGradeAuthorityReq");
  local_res20[0] = 0;
  local_res18[0] = 1;
  local_50 = &DAT_7ff6741c39d0;
  local_48 = 0;
  local_40 = 0;
  local_38 = 0;
  local_30 = 0;
  lVar10 = (longlong)&local_30 + 4;
  puVar7 = &local_30;
  lVar4 = (longlong)&local_38 + 4;
  sVar2 = FUN_7ff674132ab0(param_2,"hqqiiii",local_res20,&local_48,&local_40,&local_38,lVar4,puVar7,
                           lVar10);
  uVar6 = (undefined4)((ulonglong)lVar4 >> 0x20);
  uVar9 = (undefined4)((ulonglong)puVar7 >> 0x20);
  uVar12 = (undefined4)((ulonglong)lVar10 >> 0x20);
  if (sVar2 == 0) {
    uVar3 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xcf1,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_UpdateGuildGradeAuthorityReq");
    local_res18[0] = 2;
  }
  else {
    uVar11 = CONCAT44(uVar12,(undefined4)local_38);
    uVar3 = 0x7ff6;
    uVar5 = local_48;
    uVar8 = local_40;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xcf5,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d"
                     ,L"cache packet handler",L"HandleCacheGame_UpdateGuildGradeAuthorityReq",
                     local_48,local_40,uVar11,local_38._4_4_,(undefined4)local_30,local_30._4_4_);
    uVar6 = (undefined4)((ulonglong)uVar5 >> 0x20);
    uVar9 = (undefined4)((ulonglong)uVar8 >> 0x20);
    uVar12 = (undefined4)((ulonglong)uVar11 >> 0x20);
    cVar1 = (**(code **)(local_50 + 8))(&local_50,local_res18);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_50 + 0x10))(&local_50,local_res18), cVar1 != '\0')) {
      FUN_7ff674134520(param_1,"hqqiiii",0x87,local_48,local_40,CONCAT44(uVar3,(undefined4)local_38)
                       ,CONCAT44(uVar6,local_38._4_4_),CONCAT44(uVar9,(undefined4)local_30),
                       CONCAT44(uVar12,local_30._4_4_));
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xcfb,
                       L"[%s], %s; sent update guild grade authority success ack, gameTid:0x%I64X, guildId:0x%I64X, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d"
                       ,L"cache packet handler",L"HandleCacheGame_UpdateGuildGradeAuthorityReq",
                       local_48,local_40,local_38 & 0xffffffff,local_38._4_4_,(undefined4)local_30,
                       local_30._4_4_);
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xcfd,L"[%s], %s; <END PACKET HANDLER>",
                       L"cache packet handler",L"HandleCacheGame_UpdateGuildGradeAuthorityReq");
      return 1;
    }
  }
  FUN_7ff674134520(param_1,"hqqiiiiE",0x88,local_48,local_40,CONCAT44(uVar3,(undefined4)local_38),
                   CONCAT44(uVar6,local_38._4_4_),CONCAT44(uVar9,(undefined4)local_30),
                   CONCAT44(uVar12,local_30._4_4_),(int)local_res18[0]);
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xd02,
                   L"[%s], %s; sent update guild grade authority failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d"
                   ,L"cache packet handler",L"HandleCacheGame_UpdateGuildGradeAuthorityReq",
                   (int)local_res18[0],local_48,local_40,(undefined4)local_38,local_38._4_4_,
                   (undefined4)local_30,local_30._4_4_);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xd04,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_UpdateGuildGradeAuthorityReq");
  return 1;
}



// ===== sub_5B7D0  HandleCacheGame_UpdateGuildMemberGradeReq  size=750 =====

undefined8 HandleCacheGame_UpdateGuildMemberGradeReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [4];
  undefined2 local_res20 [4];
  char *pcVar3;
  undefined8 uVar4;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffff80;
  undefined8 uVar6;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffff90;
  undefined4 uVar9;
  undefined8 uVar8;
  undefined *local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  char local_30 [8];
  
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffff80 >> 0x20);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xd0a,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_UpdateGuildMemberGradeReq");
  local_res20[0] = 0;
  local_res18[0] = 1;
  local_50 = &DAT_7ff6741c39e8;
  local_48 = 0;
  local_40 = 0;
  local_38 = 0;
  local_30[0] = '\0';
  pcVar3 = local_30;
  sVar2 = FUN_7ff674132ab0(param_2,"hqqqQ",local_res20,&local_48,&local_40,&local_38,pcVar3);
  uVar5 = (undefined4)((ulonglong)pcVar3 >> 0x20);
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xd16,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_UpdateGuildMemberGradeReq");
    local_res18[0] = 2;
  }
  else {
    uVar8 = CONCAT44(uVar9,(int)local_30[0]);
    uVar4 = local_48;
    uVar6 = local_40;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xd1a,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d"
                     ,L"cache packet handler",L"HandleCacheGame_UpdateGuildMemberGradeReq",local_48,
                     local_40,local_38,uVar8);
    uVar5 = (undefined4)((ulonglong)uVar4 >> 0x20);
    uVar9 = (undefined4)((ulonglong)uVar8 >> 0x20);
    uVar7 = (undefined4)((ulonglong)uVar6 >> 0x20);
    cVar1 = (**(code **)(local_50 + 8))(&local_50,local_res18);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_50 + 0x10))(&local_50,local_res18), cVar1 != '\0')) {
      FUN_7ff674134520(param_1,"hqqqQ",0x8a,local_48,local_40,local_38,
                       CONCAT44(uVar5,(int)local_30[0]));
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xd20,
                       L"[%s], %s; sent update guild member grade success ack, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d"
                       ,L"cache packet handler",L"HandleCacheGame_UpdateGuildMemberGradeReq",
                       local_48,local_40,local_38,CONCAT44(uVar9,(int)local_30[0]));
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xd22,L"[%s], %s; <END PACKET HANDLER>",
                       L"cache packet handler",L"HandleCacheGame_UpdateGuildMemberGradeReq");
      return 1;
    }
  }
  FUN_7ff674134520(param_1,"hqqqQE",0x8b,local_48,local_40,local_38,CONCAT44(uVar5,(int)local_30[0])
                   ,CONCAT44(uVar7,(int)local_res18[0]));
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xd27,
                   L"[%s], %s; sent update guild member grade failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d"
                   ,L"cache packet handler",L"HandleCacheGame_UpdateGuildMemberGradeReq",
                   (int)local_res18[0],local_48,local_40,local_38,(int)local_30[0]);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xd29,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_UpdateGuildMemberGradeReq");
  return 1;
}



// ===== sub_5BAC0  HandleCacheGame_DepositInGuildBankReq  size=1894 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_DepositInGuildBankReq(longlong param_1,undefined8 param_2)

{
  longlong lVar1;
  short *psVar2;
  undefined8 *puVar3;
  char cVar4;
  short sVar5;
  undefined8 *puVar6;
  undefined8 uVar7;
  int iVar8;
  int iVar9;
  undefined1 auStack_328 [32];
  undefined8 *****local_308;
  wchar_t *local_300;
  undefined8 local_2f8;
  undefined8 *local_2f0;
  undefined8 *****local_2e8;
  wchar_t *local_2e0;
  undefined8 local_2d8;
  char local_2c8 [4];
  short local_2c4 [2];
  undefined8 local_2c0;
  undefined *local_2b8;
  undefined4 local_2b0;
  undefined8 *local_2a8;
  longlong local_2a0;
  undefined8 local_298;
  undefined8 *local_290;
  undefined8 *****local_288;
  wchar_t local_280 [36];
  undefined8 local_238;
  undefined1 local_230 [4];
  undefined1 auStack_22c [4];
  undefined8 ****local_228 [14];
  int local_1b8;
  undefined *local_1a8;
  undefined8 local_1a0;
  undefined4 local_198;
  longlong local_190;
  undefined4 local_188;
  undefined *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined4 local_168;
  undefined4 local_14c;
  undefined2 local_148;
  undefined4 local_144;
  undefined4 local_138 [2];
  undefined **local_130;
  undefined8 local_128;
  undefined8 local_120;
  undefined8 local_118;
  undefined *local_110;
  undefined2 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined *local_f0;
  undefined8 local_e8;
  undefined8 local_e0;
  undefined4 local_b4;
  undefined4 local_50;
  ulonglong local_48;
  
  local_2c0 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_328;
  local_300 = L"HandleCacheGame_DepositInGuildBankReq";
  local_308 = (undefined8 *****)0x7ff674187eb8;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xd2f,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_2c8[0] = '\0';
  puVar6 = *(undefined8 **)(param_1 + 0xf0);
  if (puVar6 == (undefined8 *)0x0) {
    local_178 = 0;
    local_170 = 0;
    local_168 = 0;
    local_180 = &DAT_7ff67419ea30;
    local_14c = 0xffffffff;
    local_1a0 = 0;
    local_198 = 0;
    local_190 = 0;
    local_188 = 0;
    local_1a8 = &DAT_7ff6741df6c0;
    local_148 = 0;
    local_144 = 0;
    puVar6 = (undefined8 *)FUN_7ff674134750(param_1,&local_1a8);
    local_1a8 = &DAT_7ff6741f2320;
    if (local_190 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))
                (DAT_7ff67421fd50,local_190,L"source\\PacketUtil.cpp",0x12e);
      local_190 = 0;
    }
  }
  cVar4 = FragmentPacketConcatenater__Add___failed__add_failed(puVar6,param_2,local_2c8);
  if (cVar4 == '\0') {
    local_300 = L"HandleCacheGame_DepositInGuildBankReq";
    local_308 = (undefined8 *****)0x7ff674187eb8;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xd3b,L"[%s], %s; invalid packet from peer");
    (**(code **)*puVar6)(puVar6);
    local_300 = L"HandleCacheGame_DepositInGuildBankReq";
    local_308 = (undefined8 *****)0x7ff674187eb8;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xd3d,L"[%s], %s; <END PACKET HANDLER>");
  }
  else if (local_2c8[0] == '\0') {
    local_300 = L"HandleCacheGame_DepositInGuildBankReq";
    local_308 = (undefined8 *****)0x7ff674187eb8;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xd43,L"[%s], %s; <END PACKET HANDLER>");
  }
  else {
    local_2c4[0] = 1;
    local_2b8 = &DAT_7ff6741cf0a0;
    local_2b0 = 2;
    local_2a8 = (undefined8 *)0x0;
    local_2a8 = (undefined8 *)
                (**(code **)(*DAT_7ff67421fd50 + 0x18))
                          (DAT_7ff67421fd50,0x28,L"PropertyTransactionJobContext.cpp");
    if (local_2a8 == (undefined8 *)0x0) {
      local_2a8 = (undefined8 *)0x0;
    }
    else {
      *(undefined4 *)((longlong)local_2a8 + 0xc) = 1;
      *(undefined4 *)(local_2a8 + 1) = 10;
      local_2a8[2] = 0;
      *local_2a8 = &DAT_7ff6741c6ae0;
      local_2a8[3] = 0;
      *(undefined4 *)(local_2a8 + 4) = 0;
      *(undefined2 *)((longlong)local_2a8 + 0x24) = 1;
    }
    local_2b8 = &DAT_7ff6741cf0d0;
    local_298 = 0;
    local_290 = (undefined8 *)0x0;
    local_288 = (undefined8 *****)0x0;
    local_238 = 0;
    local_1b8 = 0;
    local_280[0] = L'\0';
    local_280[1] = L'\0';
    local_280[2] = L'\0';
    local_280[3] = L'\0';
    local_280[4] = L'\0';
    local_280[5] = L'\0';
    local_280[6] = L'\0';
    local_280[7] = L'\0';
    local_280[8] = L'\0';
    local_280[9] = L'\0';
    local_280[10] = L'\0';
    local_280[0xb] = L'\0';
    local_280[0xc] = L'\0';
    local_280[0xd] = L'\0';
    local_280[0xe] = L'\0';
    local_280[0xf] = L'\0';
    local_280[0x10] = L'\0';
    local_280[0x11] = L'\0';
    local_280[0x12] = L'\0';
    local_280[0x13] = L'\0';
    local_280[0x14] = L'\0';
    local_280[0x15] = L'\0';
    local_280[0x16] = L'\0';
    local_280[0x17] = L'\0';
    local_280[0x18] = L'\0';
    local_280[0x19] = L'\0';
    local_280[0x1a] = L'\0';
    local_280[0x1b] = L'\0';
    local_280[0x1c] = L'\0';
    local_280[0x1d] = L'\0';
    local_280[0x1e] = L'\0';
    local_280[0x1f] = L'\0';
    local_280[0x20] = 0;
    FUN_7ff67415857c(local_230,0,0x78);
    local_2a0 = param_1;
    (**(code **)(puVar6[5] + 8))(puVar6 + 5,"hiqqqsqCQqqcbhbhss;Cihi;",2);
    local_2f0 = &local_238;
    local_2f8 = 0x21;
    local_300 = local_280;
    local_308 = &local_288;
    cVar4 = FUN_7ff67413acb0(puVar6,5,&local_298,&local_290);
    puVar3 = local_2a8;
    if (cVar4 == '\0') {
      local_300 = L"HandleCacheGame_DepositInGuildBankReq";
      local_308 = (undefined8 *****)0x7ff674187eb8;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xd4e,L"[%s], %s; failed to decompose packet");
    }
    else if ((local_2a8 == (undefined8 *)0x0) || (local_2a8[3] != 0)) {
LAB_7ff6740dc125:
      local_2d8 = local_238;
      local_2e0 = local_280;
      local_2e8 = local_288;
      local_2f0 = local_290;
      local_2f8 = local_298;
      local_300 = L"HandleCacheGame_DepositInGuildBankReq";
      local_308 = (undefined8 *****)0x7ff674187eb8;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xd54,
                       L"[%s], %s; failed to decompose sync params in packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, depositQuota:%I64d"
                      );
    }
    else {
      sVar5 = FUN_7ff67413a9a0(puVar6 + 5,(ulonglong)*(uint *)(puVar6 + 8) + puVar6[1],
                               *(int *)(puVar6 + 2) - *(uint *)(puVar6 + 8));
      if (0 < sVar5) {
        uVar7 = (**(code **)(*DAT_7ff67421fd50 + 0x20))
                          (DAT_7ff67421fd50,(longlong)sVar5 * 0x70,L"PropertyTransaction.cpp",0x14f)
        ;
        puVar3[3] = uVar7;
        iVar9 = (int)sVar5;
        *(int *)(puVar3 + 4) = iVar9;
        iVar8 = 0;
        if (0 < iVar9) {
          do {
            cVar4 = FUN_7ff67410ce70((longlong)iVar8 * 0x70 + puVar3[3],iVar8 + 1,puVar6);
            if (cVar4 == '\0') goto LAB_7ff6740dc125;
            *(int *)((longlong)puVar6 + 0x3c) =
                 *(int *)((longlong)puVar6 + (longlong)*(int *)((longlong)puVar6 + 0x5c) * 4 + 0x50)
                 + 1;
            psVar2 = (short *)((longlong)puVar6 +
                              (longlong)*(int *)((longlong)puVar6 + 0x5c) * 2 + 0x48);
            *psVar2 = *psVar2 + -1;
            iVar8 = iVar8 + 1;
          } while (iVar8 < iVar9);
        }
      }
      FUN_7ff67413a910(puVar6 + 5);
      *(undefined1 *)((longlong)puVar3 + 0x24) = 1;
      sVar5 = FUN_7ff67413a9a0(puVar6 + 5,(ulonglong)*(uint *)(puVar6 + 8) + puVar6[1],
                               *(int *)(puVar6 + 2) - *(uint *)(puVar6 + 8));
      local_1b8 = (int)sVar5;
      iVar8 = 0;
      if (0 < local_1b8) {
        do {
          lVar1 = (longlong)iVar8 * 0xc;
          local_308 = (undefined8 *****)((longlong)local_228 + lVar1);
          cVar4 = FUN_7ff67413acb0(puVar6,3,local_230 + lVar1,auStack_22c + lVar1);
          if (cVar4 == '\0') {
            local_2d8 = local_238;
            local_2e0 = local_280;
            local_2e8 = local_288;
            local_2f0 = local_290;
            local_2f8 = local_298;
            local_300 = L"HandleCacheGame_DepositInGuildBankReq";
            local_308 = (undefined8 *****)0x7ff674187eb8;
            FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xd5c,
                             L"[%s], %s; failed to decompose deposit items in packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, depositQuota:%I64d"
                            );
            goto LAB_7ff6740dc1a1;
          }
          *(int *)((longlong)puVar6 + 0x3c) =
               *(int *)((longlong)puVar6 + (longlong)*(int *)((longlong)puVar6 + 0x5c) * 4 + 0x50) +
               1;
          psVar2 = (short *)((longlong)puVar6 +
                            (longlong)*(int *)((longlong)puVar6 + 0x5c) * 2 + 0x48);
          *psVar2 = *psVar2 + -1;
          iVar8 = iVar8 + 1;
        } while (iVar8 < local_1b8);
      }
      FUN_7ff67413a910(puVar6 + 5);
      cVar4 = (**(code **)(local_2b8 + 8))(&local_2b8,local_2c4);
      if ((cVar4 == '\0') ||
         (cVar4 = (**(code **)(local_2b8 + 0x10))(&local_2b8,local_2c4), cVar4 == '\0')) {
        local_128 = 0;
        local_130 = (undefined **)0x0;
        local_120 = 0;
        local_118 = 0;
        local_110 = &DAT_7ff6741df6a8;
        local_100 = 0;
        local_f8 = 0;
        local_e8 = 0;
        local_e0 = 0;
        local_f0 = &DAT_7ff67419e9b0;
        local_b4 = 0xffffffff;
        local_50 = 0xffffffff;
        local_138[0] = 0;
        local_108 = 0x8e;
        FUN_7ff674096fd0(&local_f0,"hiqqqsECQqqcbQ;",2);
        local_130 = &local_110;
        FUN_7ff674132240(&local_130,&local_f0);
        local_2f8 = CONCAT44(local_2f8._4_4_,(int)local_2c4[0]);
        local_300 = local_280;
        local_308 = local_288;
        sVar5 = FUN_7ff674097190(local_138,5,local_298,local_290);
        if ((sVar5 != 0) &&
           ((local_2a8 != (undefined8 *)0x0 &&
            (cVar4 = FUN_7ff67410d340(local_2a8,local_138), cVar4 != '\0')))) {
          if (local_130 != (undefined **)0x0) {
            (**(code **)(*local_130 + 8))(local_130,local_128);
          }
          FUN_7ff674134550(param_1,&local_130);
        }
        FUN_7ff674132010(&local_130);
      }
    }
LAB_7ff6740dc1a1:
    (**(code **)*puVar6)(puVar6);
    local_300 = L"HandleCacheGame_DepositInGuildBankReq";
    local_308 = (undefined8 *****)0x7ff674187eb8;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xd7b,L"[%s], %s; <END PACKET HANDLER>");
    local_2b8 = &DAT_7ff6741cf0a0;
    if (local_2a8 != (undefined8 *)0x0) {
      FUN_7ff674081210(local_2a8,L"PropertyTransactionJobContext.cpp",0x42);
    }
  }
  return 1;
}



// ===== sub_5C520  HandleCacheGame_WithdrawFromGuildBankByManagerReq  size=697 =====

undefined8 HandleCacheGame_WithdrawFromGuildBankByManagerReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [4];
  undefined2 local_res20 [4];
  undefined4 uVar3;
  short *psVar4;
  undefined8 *puVar5;
  undefined *local_60;
  undefined4 local_58;
  short *local_50;
  undefined8 *local_48;
  undefined4 local_40;
  short local_3c [2];
  undefined8 local_38 [2];
  
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xda4,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_WithdrawFromGuildBankByManagerReq");
  local_res20[0] = 0;
  local_res18[0] = 1;
  local_60 = &DAT_7ff67419ec08;
  local_58 = 10;
  local_50 = (short *)0x0;
  local_48 = (undefined8 *)0x0;
  local_40 = 0;
  local_3c[0] = 0;
  local_38[0] = 0;
  puVar5 = local_38;
  psVar4 = local_3c;
  sVar2 = FUN_7ff674132ab0(param_2,"hqqihq",local_res20,&local_50,&local_48,&local_40,psVar4,puVar5)
  ;
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xdb1,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_WithdrawFromGuildBankByManagerReq");
  }
  else {
    uVar3 = 0x7ff6;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xdb4,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d"
                     ,L"cache packet handler",L"HandleCacheGame_WithdrawFromGuildBankByManagerReq",
                     local_50,local_48,local_40,(int)local_3c[0],local_38[0]);
    cVar1 = (**(code **)(local_60 + 8))(&local_60,local_res18);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_60 + 0x10))(&local_60,local_res18);
      if (cVar1 != '\0') {
        FUN_7ff674134520(param_1,&DAT_7ff674179fdc,0x93,local_50,local_48);
        psVar4 = local_50;
        puVar5 = local_48;
        FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xdb8,
                         L"[%s], %s; sent withdraw from guild bank by manager success ack, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d"
                         ,L"cache packet handler",
                         L"HandleCacheGame_WithdrawFromGuildBankByManagerReq",local_50,local_48,
                         local_40,(int)local_3c[0],local_38[0]);
        goto LAB_7ff6740dc794;
      }
    }
    FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x94,local_50,local_48,
                     CONCAT44(uVar3,(int)local_res18[0]));
    psVar4 = local_50;
    puVar5 = local_48;
    FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xdbc,
                     L"[%s], %s; sent withdraw from guild bank by manager failure ack, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d, failReason:%d"
                     ,L"cache packet handler",L"HandleCacheGame_WithdrawFromGuildBankByManagerReq",
                     local_50,local_48,local_40,(int)local_3c[0],local_38[0],(int)local_res18[0]);
  }
LAB_7ff6740dc794:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xdc0,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_WithdrawFromGuildBankByManagerReq",
                   psVar4,puVar5);
  return 1;
}



// ===== sub_5D100  HandleCacheGame_AssentGuildCraftReq  size=670 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_AssentGuildCraftReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_138 [32];
  wchar_t *local_118;
  wchar_t *local_110;
  undefined2 *local_108;
  undefined8 local_100;
  undefined8 *local_f8;
  short local_e8 [4];
  undefined *local_e0;
  char *local_d8;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined8 local_c0;
  undefined *local_b8;
  undefined8 local_b0;
  undefined8 local_a8;
  undefined8 local_a0;
  undefined2 local_98 [36];
  undefined8 local_50;
  undefined2 local_48;
  ulonglong local_38;
  
  local_c0 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_138;
  local_110 = L"HandleCacheGame_AssentGuildCraftReq";
  local_118 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xe2e,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_e8[0] = 1;
  local_b8 = &DAT_7ff6741c3ae0;
  local_b0 = 0;
  local_a8 = 0;
  local_a0 = 0;
  local_50 = 0;
  local_48 = 0;
  local_98[0] = 0;
  local_d8 = "hqqqsqcc";
  local_d0 = 8;
  local_cc = 1;
  local_e0 = &DAT_7ff67419e9f0;
  local_c8 = 2;
  local_f8 = &local_50;
  local_100 = 0x21;
  local_108 = local_98;
  local_110 = (wchar_t *)&local_a0;
  local_118 = (wchar_t *)&local_a8;
  sVar2 = FUN_7ff674132b50(param_2,&local_e0,5,&local_b0);
  if (sVar2 == 0) {
    local_110 = L"HandleCacheGame_AssentGuildCraftReq";
    local_118 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xe3c,
                     L"[%s], %s; failed to decompose assent guild craft");
  }
  else {
    local_118 = (wchar_t *)((longlong)&local_48 + 1);
    sVar2 = FUN_7ff674132b50(param_2,&local_e0,2,&local_48);
    if (sVar2 == 0) {
      local_110 = L"HandleCacheGame_AssentGuildCraftReq";
      local_118 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xe41,
                       L"[%s], %s; failed to decompose assent guild craft");
      local_e8[0] = 0x78;
    }
    else {
      cVar1 = (**(code **)(local_b8 + 8))(&local_b8,local_e8);
      if ((cVar1 != '\0') &&
         (cVar1 = (**(code **)(local_b8 + 0x10))(&local_b8,local_e8), cVar1 != '\0')) {
        local_100 = local_50;
        local_108 = local_98;
        local_110 = (wchar_t *)local_a0;
        local_118 = (wchar_t *)local_a8;
        FUN_7ff674134520(param_1,"hqqqsq",0x99,local_b0);
        goto LAB_7ff6740dd34d;
      }
    }
    local_f8 = (undefined8 *)CONCAT44(local_f8._4_4_,(int)local_e8[0]);
    local_100 = local_50;
    local_108 = local_98;
    local_110 = (wchar_t *)local_a0;
    local_118 = (wchar_t *)local_a8;
    FUN_7ff674134520(param_1,"hqqqsqE",0x9a,local_b0);
  }
LAB_7ff6740dd34d:
  local_110 = L"HandleCacheGame_AssentGuildCraftReq";
  local_118 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xe50,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_5E450  HandleCacheGame_MakeGuildCraftReq  size=682 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_MakeGuildCraftReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_138 [32];
  wchar_t *local_118;
  wchar_t *local_110;
  undefined8 *local_108;
  undefined8 *local_100;
  short local_f8 [4];
  undefined *local_f0;
  char *local_e8;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined8 local_d0;
  undefined *local_c8;
  undefined8 local_c0;
  undefined2 local_b8 [36];
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined2 local_58 [2];
  undefined4 local_54;
  undefined8 *local_50;
  undefined8 *local_48;
  ulonglong local_38;
  
  local_d0 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_138;
  local_110 = L"HandleCacheGame_MakeGuildCraftReq";
  local_118 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xf02,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_f8[0] = 1;
  local_c8 = &DAT_7ff6741c3af8;
  local_c0 = 0;
  local_70 = 0;
  local_68 = 0;
  local_60 = 0;
  local_58[0] = 0;
  local_54 = 0;
  local_50 = (undefined8 *)0x0;
  local_48 = (undefined8 *)0x0;
  local_b8[0] = 0;
  local_e8 = "hqsqqiihi";
  local_e0 = 9;
  local_dc = 1;
  local_f0 = &DAT_7ff67419e9f0;
  local_d8 = 2;
  local_100 = &local_68;
  local_108 = &local_70;
  local_110 = (wchar_t *)0x21;
  local_118 = local_b8;
  sVar2 = FUN_7ff674132b50(param_2,&local_f0,4,&local_c0);
  if (sVar2 == 0) {
    local_110 = L"HandleCacheGame_MakeGuildCraftReq";
    local_118 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xf0f,L"[%s], %s; failed to decompose packet");
  }
  else {
    local_108 = (undefined8 *)&local_54;
    local_110 = local_58;
    local_118 = (wchar_t *)((longlong)&local_60 + 4);
    sVar2 = FUN_7ff674132b50(param_2,&local_f0,4,&local_60);
    if (sVar2 == 0) {
      local_110 = L"HandleCacheGame_MakeGuildCraftReq";
      local_118 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xf19,L"[%s], %s; failed to decompose packet");
      local_f8[0] = 0x7d;
    }
    else {
      cVar1 = (**(code **)(local_c8 + 8))(&local_c8,local_f8);
      if ((cVar1 != '\0') &&
         (cVar1 = (**(code **)(local_c8 + 0x10))(&local_c8,local_f8), cVar1 != '\0')) {
        local_100 = local_48;
        local_108 = local_50;
        local_110 = (wchar_t *)local_70;
        local_118 = local_b8;
        FUN_7ff674134520(param_1,"hqsqqq",0xa2,local_c0);
        goto LAB_7ff6740de6a9;
      }
    }
    local_108 = (undefined8 *)CONCAT44(local_108._4_4_,(int)local_f8[0]);
    local_110 = (wchar_t *)local_70;
    local_118 = local_b8;
    FUN_7ff674134520(param_1,"hqsqE",0xa3,local_c0);
  }
LAB_7ff6740de6a9:
  local_110 = L"HandleCacheGame_MakeGuildCraftReq";
  local_118 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xf28,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_5E700  HandleCacheGame_FinishGuildCraftReq  size=437 =====

undefined8 HandleCacheGame_FinishGuildCraftReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [8];
  undefined8 *puVar3;
  undefined4 uVar4;
  undefined8 uVar5;
  undefined *local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined *local_50;
  undefined *local_48;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  
  uVar5 = 0xfffffffffffffffe;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xf2e,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_FinishGuildCraftReq",0xfffffffffffffffe
                  );
  local_res18[0] = 1;
  local_70 = &DAT_7ff6741c3b10;
  local_68 = 0;
  local_60 = 0;
  local_58 = 0;
  local_48 = &DAT_7ff674179784;
  local_40 = 4;
  local_3c = 1;
  local_50 = &DAT_7ff67419e9f0;
  local_38 = 2;
  puVar3 = &local_58;
  sVar2 = FUN_7ff674132b50(param_2,&local_50,3,&local_68,&local_60,puVar3);
  uVar4 = (undefined4)((ulonglong)puVar3 >> 0x20);
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xf3a,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_FinishGuildCraftReq",uVar5);
  }
  else {
    cVar1 = (**(code **)(local_70 + 8))(&local_70,local_res18);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_70 + 0x10))(&local_70,local_res18);
      if (cVar1 != '\0') {
        FUN_7ff674134520(param_1,&DAT_7ff674179fdc,0xa5,local_68,local_60);
        goto LAB_7ff6740de870;
      }
    }
    FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0xa6,local_68,local_60,
                     CONCAT44(uVar4,(int)local_res18[0]));
  }
LAB_7ff6740de870:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xf48,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_FinishGuildCraftReq",uVar5);
  return 1;
}



// ===== sub_5EF60  HandleCacheGame_AbandonGuildCraftReq  size=513 =====

undefined8 HandleCacheGame_AbandonGuildCraftReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [8];
  undefined2 *puVar3;
  undefined4 uVar4;
  undefined *local_80;
  char *local_78;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined *local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined2 local_38;
  
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",3999,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_AbandonGuildCraftReq");
  local_res18[0] = 1;
  local_60 = &DAT_7ff6741c3ac8;
  local_58 = 0;
  local_50 = 0;
  local_48 = 0;
  local_40 = 0;
  local_38 = 0;
  local_78 = "hqqqqQQ";
  local_70 = 7;
  local_6c = 1;
  local_80 = &DAT_7ff67419e9f0;
  local_68 = 2;
  puVar3 = &local_38;
  sVar2 = FUN_7ff674132b50(param_2,&local_80,6,&local_58,&local_50,&local_48,&local_40,puVar3,
                           (longlong)&local_38 + 1);
  uVar4 = (undefined4)((ulonglong)puVar3 >> 0x20);
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xfae,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_AbandonGuildCraftReq");
  }
  else {
    cVar1 = (**(code **)(local_60 + 8))(&local_60,local_res18);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_60 + 0x10))(&local_60,local_res18);
      if (cVar1 != '\0') {
        FUN_7ff674134520(param_1,"hqqqq",0xab,local_58,local_50,local_48,local_40);
        goto LAB_7ff6740df11c;
      }
    }
    FUN_7ff674134520(param_1,"hqqqqE",0xac,local_58,local_50,local_48,local_40,
                     CONCAT44(uVar4,(int)local_res18[0]));
  }
LAB_7ff6740df11c:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xfbc,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_AbandonGuildCraftReq");
  return 1;
}



// ===== sub_5F170  HandleCacheGame_ContractGuildUniformReq  size=488 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_ContractGuildUniformReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined1 auStack_1f8 [32];
  wchar_t *local_1d8;
  wchar_t *local_1d0;
  undefined2 local_1c8 [4];
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined8 local_1b0;
  undefined *local_1a8;
  undefined8 local_1a0;
  undefined8 local_198;
  undefined8 local_190;
  undefined8 local_188;
  undefined8 local_180;
  undefined8 local_178;
  undefined4 local_170;
  undefined8 local_16c;
  undefined8 local_164;
  undefined8 local_15c;
  undefined4 local_154;
  undefined1 local_150 [112];
  undefined1 local_e0 [132];
  undefined4 local_5c;
  longlong local_58;
  undefined4 local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined4 local_38;
  ulonglong local_28;
  
  local_1b0 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_1f8;
  local_1d0 = L"HandleCacheGame_ContractGuildUniformReq";
  local_1d8 = L"cache packet handler";
  local_1c0 = param_1;
  local_1b8 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xfc2,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_1c8[0] = 1;
  local_1a8 = &DAT_7ff6741c3b28;
  local_1a0 = 0;
  local_198 = 0;
  local_190 = 0;
  local_5c = 0;
  local_58 = 0;
  local_50 = 0;
  local_48 = 0;
  local_40 = 0;
  local_38 = 8;
  local_188 = 0;
  local_180 = 0;
  local_178 = 0;
  local_170 = 0;
  local_16c = 0;
  local_164 = 0;
  local_15c = 0;
  local_154 = 0;
  FUN_7ff67415857c(local_150,0,0x70);
  FUN_7ff67415857c(local_e0,0,0x82);
  cVar1 = ContractGuildUniformJob__Initialize(&local_1a8,&local_1b8);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_1a8 + 8))(&local_1a8,local_1c8);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_1a8 + 0x10))(&local_1a8,local_1c8);
      if (cVar1 != '\0') {
        ContractGuildUniformJob__ReplySuccess(&local_1a8,&local_1c0);
        goto LAB_7ff6740df2db;
      }
    }
    ContractGuildUniformJob__ReplyFailure(&local_1a8,&local_1c0,local_1c8);
  }
LAB_7ff6740df2db:
  local_1d0 = L"HandleCacheGame_ContractGuildUniformReq";
  local_1d8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xfd0,L"[%s], %s; <END PACKET HANDLER>");
  local_1a8 = &DAT_7ff6741c3b28;
  if (local_58 != 0) {
    (**(code **)(*DAT_7ff67421fd50 + 0x38))(DAT_7ff67421fd50,local_58,L"JobContext.cpp",0xc47);
  }
  return 1;
}



// ===== sub_5F360  HandleCacheGame_DonateGuildUniformMaterialReq  size=871 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_DonateGuildUniformMaterialReq(longlong param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 *puVar2;
  undefined1 auStack_1c8 [32];
  wchar_t *local_1a8;
  wchar_t *local_1a0;
  char local_198 [4];
  undefined2 local_194 [2];
  longlong local_190;
  undefined8 *local_188;
  undefined8 local_180;
  undefined *local_178;
  undefined8 local_170;
  undefined4 local_168;
  longlong local_160;
  undefined4 local_158;
  undefined *local_150;
  undefined8 local_148;
  undefined8 local_140;
  undefined4 local_138;
  undefined4 local_11c;
  undefined2 local_118;
  undefined4 local_114;
  undefined *local_108;
  undefined4 local_100;
  undefined8 *local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined4 local_d0;
  undefined1 local_cc [120];
  undefined4 local_54;
  longlong local_50;
  ulonglong local_48;
  
  local_180 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_1c8;
  local_1a0 = L"HandleCacheGame_DonateGuildUniformMaterialReq";
  local_1a8 = L"cache packet handler";
  local_190 = param_1;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xfd6,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_198[0] = '\0';
  puVar2 = *(undefined8 **)(param_1 + 0xf0);
  local_188 = puVar2;
  if (puVar2 == (undefined8 *)0x0) {
    local_148 = 0;
    local_140 = 0;
    local_138 = 0;
    local_150 = &DAT_7ff67419ea30;
    local_11c = 0xffffffff;
    local_170 = 0;
    local_168 = 0;
    local_160 = 0;
    local_158 = 0;
    local_178 = &DAT_7ff6741df6c0;
    local_118 = 0;
    local_114 = 0;
    puVar2 = (undefined8 *)FUN_7ff674134750(param_1,&local_178);
    local_178 = &DAT_7ff6741f2320;
    local_188 = puVar2;
    if (local_160 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))
                (DAT_7ff67421fd50,local_160,L"source\\PacketUtil.cpp",0x12e);
    }
  }
  cVar1 = FragmentPacketConcatenater__Add___failed__add_failed(puVar2,param_2,local_198);
  if (cVar1 == '\0') {
    local_1a0 = L"HandleCacheGame_DonateGuildUniformMaterialReq";
    local_1a8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xfe2,L"[%s], %s; invalid packet from peer");
    (**(code **)*puVar2)(puVar2);
    local_1a0 = L"HandleCacheGame_DonateGuildUniformMaterialReq";
    local_1a8 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xfe5,L"[%s], %s; <END PACKET HANDLER>");
    return 1;
  }
  if (local_198[0] == '\0') {
    local_1a0 = L"HandleCacheGame_DonateGuildUniformMaterialReq";
    local_1a8 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xfeb,L"[%s], %s; <END PACKET HANDLER>");
    return 1;
  }
  local_194[0] = 1;
  local_108 = &DAT_7ff6741cf0a0;
  local_100 = 9;
  local_f8 = (undefined8 *)0x0;
  local_f8 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x28,L"PropertyTransactionJobContext.cpp");
  if (local_f8 == (undefined8 *)0x0) {
    local_f8 = (undefined8 *)0x0;
  }
  else {
    *(undefined4 *)((longlong)local_f8 + 0xc) = 1;
    *(undefined4 *)(local_f8 + 1) = 10;
    local_f8[2] = 0;
    *local_f8 = &DAT_7ff6741c6ae0;
    local_f8[3] = 0;
    *(undefined4 *)(local_f8 + 4) = 0;
    *(undefined2 *)((longlong)local_f8 + 0x24) = 1;
  }
  local_108 = &DAT_7ff6741cf148;
  local_f0 = 0;
  local_e8 = 0;
  local_e0 = 0;
  local_d8 = 0;
  local_d0 = 0;
  local_54 = 0;
  local_50 = 0;
  FUN_7ff67415857c(local_cc,0,0x78);
  cVar1 = DonateGuildUniformMaterialJob__Initialize(&local_108,&local_190,&local_188);
  if ((cVar1 != '\0') &&
     ((cVar1 = (**(code **)(local_108 + 8))(&local_108,local_194), cVar1 == '\0' ||
      (cVar1 = (**(code **)(local_108 + 0x10))(&local_108,local_194), cVar1 == '\0')))) {
    DonateGuildUniformMaterialJob__ReplyFailure(&local_108,&local_190,local_194);
  }
  if (puVar2 != (undefined8 *)0x0) {
    (**(code **)*puVar2)(puVar2);
  }
  local_1a0 = L"HandleCacheGame_DonateGuildUniformMaterialReq";
  local_1a8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xffc,L"[%s], %s; <END PACKET HANDLER>");
  local_108 = &DAT_7ff6741cf148;
  if (local_50 != 0) {
    FUN_7ff674081210(local_50,L"PropertyTransactionJobContext.cpp",0x30d);
    local_50 = 0;
  }
  local_108 = &DAT_7ff6741cf0a0;
  if (local_f8 != (undefined8 *)0x0) {
    FUN_7ff674081210(local_f8,L"PropertyTransactionJobContext.cpp",0x42);
  }
  return 1;
}



// ===== sub_5F6D0  HandleCacheGame_AbandonGuildUniformReq  size=290 =====

undefined8 HandleCacheGame_AbandonGuildUniformReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 local_res8;
  undefined8 local_res10;
  undefined2 local_res18 [8];
  undefined8 uVar2;
  undefined *local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  undefined8 local_20;
  
  uVar2 = 0xfffffffffffffffe;
  local_res8 = param_1;
  local_res10 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1002,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_AbandonGuildUniformReq",
                   0xfffffffffffffffe);
  local_res18[0] = 1;
  local_40 = &DAT_7ff67419ec20;
  local_38 = 0;
  local_30 = 0;
  local_28 = 0;
  local_20 = 0;
  cVar1 = AbandonGuildUniformJob__Initialize(&local_40,&local_res10);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_40 + 8))(&local_40,local_res18);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_40 + 0x10))(&local_40,local_res18);
      if (cVar1 != '\0') {
        AbandonGuildUniformJob__ReplySuccess(&local_40,&local_res8);
        goto LAB_7ff6740df7c2;
      }
    }
    AbandonGuildUniformJob__ReplyFailure(&local_40,&local_res8,local_res18);
  }
LAB_7ff6740df7c2:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1010,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_AbandonGuildUniformReq",uVar2);
  return 1;
}



// ===== sub_5F800  HandleCacheGame_MakeGuildUniformReq  size=299 =====

undefined8 HandleCacheGame_MakeGuildUniformReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 local_res8;
  undefined8 local_res10;
  undefined2 local_res18 [8];
  undefined8 uVar2;
  undefined *local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined4 local_30;
  undefined8 local_28;
  undefined8 local_20;
  
  uVar2 = 0xfffffffffffffffe;
  local_res8 = param_1;
  local_res10 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1016,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_MakeGuildUniformReq",0xfffffffffffffffe
                  );
  local_res18[0] = 1;
  local_50 = &DAT_7ff67419ec38;
  local_48 = 0;
  local_40 = 0;
  local_38 = 0;
  local_30 = 0;
  local_28 = 0;
  local_20 = 0;
  cVar1 = MakeGuildUniformJob__Initialize(&local_50,&local_res10);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_50 + 8))(&local_50,local_res18);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_50 + 0x10))(&local_50,local_res18);
      if (cVar1 != '\0') {
        MakeGuildUniformJob__ReplySuccess(&local_50,&local_res8);
        goto LAB_7ff6740df8fb;
      }
    }
    MakeGuildUniformJob__ReplyFailure(&local_50,&local_res8,local_res18);
  }
LAB_7ff6740df8fb:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1024,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_MakeGuildUniformReq",uVar2);
  return 1;
}



// ===== sub_5F930  HandleCacheGame_FinishGuildUniformReq  size=285 =====

undefined8 HandleCacheGame_FinishGuildUniformReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 local_res8;
  undefined8 local_res10;
  undefined2 local_res18 [8];
  undefined8 uVar2;
  undefined *local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  
  uVar2 = 0xfffffffffffffffe;
  local_res8 = param_1;
  local_res10 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x102a,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_FinishGuildUniformReq",
                   0xfffffffffffffffe);
  local_res18[0] = 1;
  local_40 = &DAT_7ff67419ec50;
  local_38 = 0;
  local_30 = 0;
  local_28 = 0;
  cVar1 = FinishGuildUniformJob__Initialize(&local_40,&local_res10);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_40 + 8))(&local_40,local_res18);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_40 + 0x10))(&local_40,local_res18);
      if (cVar1 != '\0') {
        FinishGuildUniformJob__ReplySuccess(&local_40,&local_res8);
        goto LAB_7ff6740dfa1d;
      }
    }
    FinishGuildUniformJob__ReplyFailure(&local_40,&local_res8,local_res18);
  }
LAB_7ff6740dfa1d:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1038,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_FinishGuildUniformReq",uVar2);
  return 1;
}



// ===== sub_5FA50  HandleCacheGame_RegisterGuildUniformReq  size=290 =====

undefined8 HandleCacheGame_RegisterGuildUniformReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 local_res8;
  undefined8 local_res10;
  undefined2 local_res18 [8];
  undefined8 uVar2;
  undefined *local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  undefined2 local_20;
  
  uVar2 = 0xfffffffffffffffe;
  local_res8 = param_1;
  local_res10 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x103e,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_RegisterGuildUniformReq",
                   0xfffffffffffffffe);
  local_res18[0] = 1;
  local_40 = &DAT_7ff67419ec68;
  local_38 = 0;
  local_30 = 0;
  local_28 = 0;
  local_20 = 0;
  cVar1 = RegisterGuildUniformJob__Initialize(&local_40,&local_res10);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_40 + 8))(&local_40,local_res18);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_40 + 0x10))(&local_40,local_res18);
      if (cVar1 != '\0') {
        RegisterGuildUniformJob__ReplySuccess(&local_40,&local_res8);
        goto LAB_7ff6740dfb42;
      }
    }
    RegisterGuildUniformJob__ReplyFailure(&local_40,&local_res8,local_res18);
  }
LAB_7ff6740dfb42:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x104c,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_RegisterGuildUniformReq",uVar2);
  return 1;
}



// ===== sub_5FB80  HandleCacheGame_PutOnGuildUniformReq  size=294 =====

undefined8 HandleCacheGame_PutOnGuildUniformReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 local_res8;
  undefined8 local_res10;
  undefined2 local_res18 [8];
  undefined8 uVar2;
  undefined *local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined4 local_30;
  undefined8 local_28;
  
  uVar2 = 0xfffffffffffffffe;
  local_res8 = param_1;
  local_res10 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1052,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_PutOnGuildUniformReq",
                   0xfffffffffffffffe);
  local_res18[0] = 1;
  local_50 = &DAT_7ff67419ec80;
  local_48 = 0;
  local_40 = 0;
  local_38 = 0;
  local_30 = 0;
  local_28 = 0;
  cVar1 = PutOnGuildUniformJob__Initialize(&local_50,&local_res10);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_50 + 8))(&local_50,local_res18);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_50 + 0x10))(&local_50,local_res18);
      if (cVar1 != '\0') {
        PutOnGuildUniformJob__ReplySuccess(&local_50,&local_res8);
        goto LAB_7ff6740dfc76;
      }
    }
    PutOnGuildUniformJob__ReplyFailure(&local_50,&local_res8,local_res18);
  }
LAB_7ff6740dfc76:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1060,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_PutOnGuildUniformReq",uVar2);
  return 1;
}



// ===== sub_5FCB0  HandleCacheGame_RegisterGuildUniformWithDeletionReq  size=299 =====

undefined8
HandleCacheGame_RegisterGuildUniformWithDeletionReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 local_res8;
  undefined8 local_res10;
  undefined2 local_res18 [8];
  undefined8 uVar2;
  undefined *local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined4 local_28;
  undefined8 local_20;
  
  uVar2 = 0xfffffffffffffffe;
  local_res8 = param_1;
  local_res10 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1066,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_RegisterGuildUniformWithDeletionReq",
                   0xfffffffffffffffe);
  local_res18[0] = 1;
  local_50 = &DAT_7ff67419ec98;
  local_48 = 0;
  local_40 = 0;
  local_38 = 0;
  local_30 = 0;
  local_28 = 0;
  local_20 = 0;
  cVar1 = RegisterGuildUniformWithDeletionJob__Initialize(&local_50,&local_res10);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_50 + 8))(&local_50,local_res18);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_50 + 0x10))(&local_50,local_res18);
      if (cVar1 != '\0') {
        RegisterGuildUniformWithDeletionJob__ReplySuccess(&local_50,&local_res8);
        goto LAB_7ff6740dfdab;
      }
    }
    RegisterGuildUniformWithDeletionJob__ReplyFailure(&local_50,&local_res8,local_res18);
  }
LAB_7ff6740dfdab:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1074,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_RegisterGuildUniformWithDeletionReq",
                   uVar2);
  return 1;
}



// ===== sub_5FDE0  HandleCacheGame_IncreaseGuildUniformRegistrationQuotaReq  size=850 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8
HandleCacheGame_IncreaseGuildUniformRegistrationQuotaReq(longlong param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 *puVar2;
  undefined1 auStack_158 [32];
  wchar_t *local_138;
  wchar_t *local_130;
  char local_128 [4];
  undefined2 local_124 [2];
  longlong local_120;
  undefined8 *local_118 [2];
  undefined *local_108;
  undefined4 local_100;
  undefined8 *local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined8 local_e0;
  undefined4 local_d8;
  undefined2 local_d4;
  longlong local_d0;
  undefined8 local_c8;
  undefined *local_b8;
  undefined8 local_b0;
  undefined4 local_a8;
  longlong local_a0;
  undefined4 local_98;
  undefined *local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined4 local_78;
  undefined4 local_5c;
  undefined2 local_58;
  undefined4 local_54;
  ulonglong local_48;
  
  local_c8 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_158;
  local_130 = L"HandleCacheGame_IncreaseGuildUniformRegistrationQuotaReq";
  local_138 = L"cache packet handler";
  local_120 = param_1;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x107a,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_128[0] = '\0';
  puVar2 = *(undefined8 **)(param_1 + 0xf0);
  local_118[0] = puVar2;
  if (puVar2 == (undefined8 *)0x0) {
    local_88 = 0;
    local_80 = 0;
    local_78 = 0;
    local_90 = &DAT_7ff67419ea30;
    local_5c = 0xffffffff;
    local_b0 = 0;
    local_a8 = 0;
    local_a0 = 0;
    local_98 = 0;
    local_b8 = &DAT_7ff6741df6c0;
    local_58 = 0;
    local_54 = 0;
    puVar2 = (undefined8 *)FUN_7ff674134750(param_1,&local_b8);
    local_b8 = &DAT_7ff6741f2320;
    local_118[0] = puVar2;
    if (local_a0 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))
                (DAT_7ff67421fd50,local_a0,L"source\\PacketUtil.cpp",0x12e);
    }
  }
  cVar1 = FragmentPacketConcatenater__Add___failed__add_failed(puVar2,param_2,local_128);
  if (cVar1 == '\0') {
    local_130 = L"HandleCacheGame_IncreaseGuildUniformRegistrationQuotaReq";
    local_138 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1086,L"[%s], %s; invalid packet from peer");
    (**(code **)*puVar2)(puVar2);
    local_130 = L"HandleCacheGame_IncreaseGuildUniformRegistrationQuotaReq";
    local_138 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1089,L"[%s], %s; <END PACKET HANDLER>");
    return 1;
  }
  if (local_128[0] == '\0') {
    local_130 = L"HandleCacheGame_IncreaseGuildUniformRegistrationQuotaReq";
    local_138 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x108f,L"[%s], %s; <END PACKET HANDLER>");
    return 1;
  }
  local_124[0] = 1;
  local_108 = &DAT_7ff6741cf0a0;
  local_100 = 0xb;
  local_f8 = (undefined8 *)0x0;
  local_f8 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x28,L"PropertyTransactionJobContext.cpp");
  if (local_f8 == (undefined8 *)0x0) {
    local_f8 = (undefined8 *)0x0;
  }
  else {
    *(undefined4 *)((longlong)local_f8 + 0xc) = 1;
    *(undefined4 *)(local_f8 + 1) = 10;
    local_f8[2] = 0;
    *local_f8 = &DAT_7ff6741c6ae0;
    local_f8[3] = 0;
    *(undefined4 *)(local_f8 + 4) = 0;
    *(undefined2 *)((longlong)local_f8 + 0x24) = 1;
  }
  local_108 = &DAT_7ff6741cf160;
  local_f0 = 0;
  local_e8 = 0;
  local_e0 = 0;
  local_d8 = 0;
  local_d4 = 0;
  local_d0 = 0;
  cVar1 = IncreaseGuildUniformRegistrationQuotaJob__Initialize(&local_108,&local_120,local_118);
  if ((cVar1 != '\0') &&
     ((cVar1 = (**(code **)(local_108 + 8))(&local_108,local_124), cVar1 == '\0' ||
      (cVar1 = (**(code **)(local_108 + 0x10))(&local_108,local_124), cVar1 == '\0')))) {
    IncreaseGuildUniformRegistrationQuotaJob__ReplyFailure(&local_108,&local_120,local_124);
  }
  if (puVar2 != (undefined8 *)0x0) {
    (**(code **)*puVar2)(puVar2);
  }
  local_130 = L"HandleCacheGame_IncreaseGuildUniformRegistrationQuotaReq";
  local_138 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x10a0,L"[%s], %s; <END PACKET HANDLER>");
  local_108 = &DAT_7ff6741cf160;
  if (local_d0 != 0) {
    FUN_7ff674081210(local_d0,L"PropertyTransactionJobContext.cpp",0x3ad);
    local_d0 = 0;
  }
  local_108 = &DAT_7ff6741cf0a0;
  if (local_f8 != (undefined8 *)0x0) {
    FUN_7ff674081210(local_f8,L"PropertyTransactionJobContext.cpp",0x42);
  }
  return 1;
}



// ===== sub_60140  HandleCacheGame_TryWarehouseItemAcquisitionReq  size=1040 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_TryWarehouseItemAcquisitionReq(longlong param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  char cVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  int iVar5;
  undefined1 auStack_148 [32];
  wchar_t *local_128;
  wchar_t *local_120;
  undefined8 local_118;
  char local_108 [4];
  short local_104 [2];
  undefined *local_100;
  undefined4 local_f8;
  undefined8 *local_f0;
  wchar_t *local_e8;
  wchar_t local_e0 [4];
  longlong local_d8;
  undefined8 local_d0;
  undefined8 local_c8;
  undefined *local_b8;
  undefined8 local_b0;
  undefined4 local_a8;
  longlong local_a0;
  undefined4 local_98;
  undefined *local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined4 local_78;
  undefined4 local_5c;
  undefined2 local_58;
  undefined4 local_54;
  ulonglong local_48;
  
  local_c8 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_148;
  local_120 = L"HandleCacheGame_TryWarehouseItemAcquisitionReq";
  local_128 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x10a6,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_108[0] = '\0';
  puVar3 = *(undefined8 **)(param_1 + 0xf0);
  iVar5 = 0;
  if (puVar3 == (undefined8 *)0x0) {
    local_88 = 0;
    local_80 = 0;
    local_78 = 0;
    local_90 = &DAT_7ff67419ea30;
    local_5c = 0xffffffff;
    local_b0 = 0;
    local_a8 = 0;
    local_a0 = 0;
    local_98 = 0;
    local_b8 = &DAT_7ff6741df6c0;
    local_58 = 0;
    local_54 = 0;
    puVar3 = (undefined8 *)FUN_7ff674134750(param_1,&local_b8);
    local_b8 = &DAT_7ff6741f2320;
    if (local_a0 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))
                (DAT_7ff67421fd50,local_a0,L"source\\PacketUtil.cpp",0x12e);
      local_a0 = 0;
    }
  }
  cVar2 = FragmentPacketConcatenater__Add___failed__add_failed(puVar3,param_2,local_108);
  if (cVar2 == '\0') {
    local_120 = L"HandleCacheGame_TryWarehouseItemAcquisitionReq";
    local_128 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x10b2,L"[%s], %s; invalid packet from peer");
    (**(code **)*puVar3)(puVar3);
    local_120 = L"HandleCacheGame_TryWarehouseItemAcquisitionReq";
    local_128 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x10b4,L"[%s], %s; <END PACKET HANDLER>");
    return 1;
  }
  if (local_108[0] == '\0') {
    local_120 = L"HandleCacheGame_TryWarehouseItemAcquisitionReq";
    local_128 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x10ba,L"[%s], %s; <END PACKET HANDLER>");
    return 1;
  }
  local_104[0] = 1;
  local_100 = &DAT_7ff6741cf0a0;
  local_f8 = 1;
  local_f0 = (undefined8 *)0x0;
  local_f0 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x28,L"PropertyTransactionJobContext.cpp");
  if (local_f0 == (undefined8 *)0x0) {
    local_f0 = (undefined8 *)0x0;
  }
  else {
    *(undefined4 *)((longlong)local_f0 + 0xc) = 1;
    *(undefined4 *)(local_f0 + 1) = 10;
    local_f0[2] = 0;
    *local_f0 = &DAT_7ff6741c6ae0;
    local_f0[3] = 0;
    *(undefined4 *)(local_f0 + 4) = 0;
    *(undefined2 *)((longlong)local_f0 + 0x24) = 1;
  }
  local_e8 = (wchar_t *)0x0;
  local_e0[0] = L'\0';
  local_e0[1] = L'\0';
  local_e0[2] = L'\0';
  local_e0[3] = L'\0';
  local_100 = &DAT_7ff6741cf0b8;
  local_d0 = 0;
  local_d8 = param_1;
  (**(code **)(puVar3[5] + 8))(puVar3 + 5,"hiqqqQqqcbhbhss",2);
  local_128 = local_e0;
  cVar2 = FUN_7ff67413acb0(puVar3,3,&local_d0,&local_e8);
  puVar1 = local_f0;
  if (cVar2 == '\0') {
    local_120 = L"HandleCacheGame_TryWarehouseItemAcquisitionReq";
    local_128 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x10c4,L"[%s], %s; failed to decompose packet");
  }
  else if ((local_f0 == (undefined8 *)0x0) || (local_f0[3] != 0)) {
LAB_7ff6740e04a0:
    local_118 = local_d0;
    local_120 = L"HandleCacheGame_TryWarehouseItemAcquisitionReq";
    local_128 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x10c9,
                     L"[%s], %s; failed to decompose sync param, gameTid:0x%I64X");
  }
  else {
    uVar4 = (**(code **)(*DAT_7ff67421fd50 + 0x20))
                      (DAT_7ff67421fd50,0x70,L"PropertyTransaction.cpp",0x14f);
    puVar1[3] = uVar4;
    *(undefined4 *)(puVar1 + 4) = 1;
    do {
      cVar2 = FUN_7ff67410ce70((longlong)iVar5 * 0x70 + puVar1[3],iVar5 + 1,puVar3);
      if (cVar2 == '\0') goto LAB_7ff6740e04a0;
      iVar5 = iVar5 + 1;
    } while (iVar5 < 1);
    *(undefined1 *)((longlong)puVar1 + 0x24) = 1;
    cVar2 = (**(code **)(local_100 + 8))(&local_100,local_104);
    if ((cVar2 == '\0') ||
       (cVar2 = (**(code **)(local_100 + 0x10))(&local_100,local_104), cVar2 == '\0')) {
      local_120 = (wchar_t *)CONCAT44(local_120._4_4_,(int)local_104[0]);
      local_128 = local_e8;
      FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0xca,local_d0);
    }
  }
  (**(code **)*puVar3)(puVar3);
  local_120 = L"HandleCacheGame_TryWarehouseItemAcquisitionReq";
  local_128 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x10d8,L"[%s], %s; <END PACKET HANDLER>");
  local_100 = &DAT_7ff6741cf0a0;
  if (local_f0 != (undefined8 *)0x0) {
    FUN_7ff674081210(local_f0,L"PropertyTransactionJobContext.cpp",0x42);
  }
  return 1;
}



// ===== sub_60550  HandleCacheGame_FinishWarehouseItemAcquisitionNotify  size=1095 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_FinishWarehouseItemAcquisitionNotify(longlong param_1,undefined8 param_2)

{
  short *psVar1;
  char cVar2;
  short sVar3;
  undefined8 *puVar4;
  int iVar5;
  longlong lVar6;
  longlong lVar7;
  undefined1 auStack_158 [32];
  wchar_t *local_138;
  wchar_t *local_130;
  int local_128;
  undefined8 local_120;
  undefined8 local_118;
  longlong local_110;
  int local_108;
  char local_f8 [4];
  undefined2 local_f4 [2];
  undefined *local_f0;
  undefined8 local_e8;
  undefined8 local_e0;
  longlong local_d8;
  int local_d0;
  undefined8 local_c8;
  undefined *local_b8;
  undefined8 local_b0;
  undefined4 local_a8;
  longlong local_a0;
  undefined4 local_98;
  undefined *local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined4 local_78;
  undefined4 local_5c;
  undefined2 local_58;
  undefined4 local_54;
  ulonglong local_48;
  
  local_c8 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_158;
  local_130 = L"HandleCacheGame_FinishWarehouseItemAcquisitionNotify";
  local_138 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x10de,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_f8[0] = '\0';
  puVar4 = *(undefined8 **)(param_1 + 0xf0);
  if (puVar4 == (undefined8 *)0x0) {
    local_88 = 0;
    local_80 = 0;
    local_78 = 0;
    local_90 = &DAT_7ff67419ea30;
    local_5c = 0xffffffff;
    local_b0 = 0;
    local_a8 = 0;
    local_a0 = 0;
    local_98 = 0;
    local_b8 = &DAT_7ff6741df6c0;
    local_58 = 0;
    local_54 = 0;
    puVar4 = (undefined8 *)FUN_7ff674134750(param_1,&local_b8);
    local_b8 = &DAT_7ff6741f2320;
    if (local_a0 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))
                (DAT_7ff67421fd50,local_a0,L"source\\PacketUtil.cpp",0x12e);
      local_a0 = 0;
    }
  }
  cVar2 = FragmentPacketConcatenater__Add___failed__add_failed(puVar4,param_2,local_f8);
  if (cVar2 == '\0') {
    local_130 = L"HandleCacheGame_FinishWarehouseItemAcquisitionNotify";
    local_138 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x10ea,L"[%s], %s; invalid packet from peer");
    (**(code **)*puVar4)(puVar4);
    local_130 = L"HandleCacheGame_FinishWarehouseItemAcquisitionNotify";
    local_138 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x10ec,L"[%s], %s; <END PACKET HANDLER>");
  }
  else if (local_f8[0] == '\0') {
    local_130 = L"HandleCacheGame_FinishWarehouseItemAcquisitionNotify";
    local_138 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x10f2,L"[%s], %s; <END PACKET HANDLER>");
  }
  else {
    local_f4[0] = 1;
    local_f0 = &DAT_7ff6741c38c8;
    local_e8 = 0;
    local_e0 = 0;
    local_d8 = 0;
    local_d0 = 0;
    (**(code **)(puVar4[5] + 8))(puVar4 + 5,"hiqqCqQ;",2);
    cVar2 = FUN_7ff67413acb0(puVar4,2,&local_e8,&local_e0);
    if (cVar2 == '\0') {
      local_130 = L"HandleCacheGame_FinishWarehouseItemAcquisitionNotify";
      local_138 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x10fc,L"[%s], %s; failed to decompose packet");
      (**(code **)*puVar4)(puVar4);
      local_130 = L"HandleCacheGame_FinishWarehouseItemAcquisitionNotify";
      local_138 = L"cache packet handler";
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x10fe,L"[%s], %s; <END PACKET HANDLER>");
    }
    else {
      sVar3 = FUN_7ff67413a9a0(puVar4 + 5,(ulonglong)*(uint *)(puVar4 + 8) + puVar4[1],
                               *(int *)(puVar4 + 2) - *(uint *)(puVar4 + 8));
      if (0 < sVar3) {
        local_d8 = (**(code **)(*DAT_7ff67421fd50 + 0x20))
                             (DAT_7ff67421fd50,(longlong)sVar3 << 4,L"CachePacketHandler.cpp",0x1104
                             );
        local_d0 = (int)sVar3;
        iVar5 = 0;
        lVar7 = 0;
        if (0 < local_d0) {
          lVar6 = 0;
          do {
            cVar2 = FUN_7ff67413acb0(puVar4,2,(longlong)iVar5 * 0x10 + local_d8,local_f8);
            if (cVar2 == '\0') {
              local_108 = local_d0;
              local_110 = local_d8;
              local_118 = local_e0;
              local_120 = local_e8;
              local_130 = L"HandleCacheGame_FinishWarehouseItemAcquisitionNotify";
              local_138 = L"cache packet handler";
              local_128 = iVar5;
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1109,
                               L"[%s], %s; failed to decompose db id list in packet, index:%d, gameTid:0x%I64X, pcId:0x%I64X, resultList:0x%p, resultCount:%d"
                              );
              goto LAB_7ff6740e0915;
            }
            *(bool *)(lVar6 + 8 + local_d8) = local_f8[0] == '\x01';
            *(int *)((longlong)puVar4 + 0x3c) =
                 *(int *)((longlong)puVar4 + (longlong)*(int *)((longlong)puVar4 + 0x5c) * 4 + 0x50)
                 + 1;
            psVar1 = (short *)((longlong)puVar4 +
                              (longlong)*(int *)((longlong)puVar4 + 0x5c) * 2 + 0x48);
            *psVar1 = *psVar1 + -1;
            iVar5 = iVar5 + 1;
            lVar7 = lVar7 + 1;
            lVar6 = lVar6 + 0x10;
          } while (lVar7 < sVar3);
        }
      }
      FUN_7ff67413a910(puVar4 + 5);
      cVar2 = (**(code **)(local_f0 + 8))(&local_f0,local_f4);
      if (cVar2 != '\0') {
        (**(code **)(local_f0 + 0x10))(&local_f0,local_f4);
      }
LAB_7ff6740e0915:
      if (local_d8 != 0) {
        (**(code **)(*DAT_7ff67421fd50 + 0x38))
                  (DAT_7ff67421fd50,local_d8,L"CachePacketHandler.cpp",0x1116);
        local_d8 = 0;
      }
      (**(code **)*puVar4)(puVar4);
      local_130 = L"HandleCacheGame_FinishWarehouseItemAcquisitionNotify";
      local_138 = L"cache packet handler";
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1119,L"[%s], %s; <END PACKET HANDLER>");
    }
  }
  return 1;
}



// ===== sub_609A0  HandleCacheGame_LoadUncompletedWarehouseItemAcquisitionReq  size=1240 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8
HandleCacheGame_LoadUncompletedWarehouseItemAcquisitionReq(longlong param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  char cVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  longlong lVar6;
  longlong lVar7;
  undefined1 auStack_1e8 [32];
  wchar_t **local_1c8;
  wchar_t *local_1c0;
  wchar_t *local_1b8;
  wchar_t *local_1b0;
  wchar_t *local_1a8;
  int local_1a0;
  short local_198 [4];
  undefined *local_190;
  wchar_t *local_188;
  wchar_t *local_180;
  longlong local_178;
  int local_170;
  undefined8 local_168;
  undefined *local_160;
  undefined *local_158;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined8 local_140;
  undefined4 local_138 [2];
  undefined **local_130;
  short *local_128;
  undefined8 local_120;
  undefined8 local_118;
  undefined *local_110;
  undefined2 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined *local_f0;
  undefined8 local_e8;
  undefined8 local_e0;
  undefined8 auStack_d8 [3];
  int aiStack_c0 [10];
  int aiStack_98 [18];
  int local_50;
  ulonglong local_48;
  
  local_140 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_1e8;
  local_1c0 = L"HandleCacheGame_LoadUncompletedWarehouseItemAcquisitionReq";
  local_1c8 = (wchar_t **)0x7ff674187eb8;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1139,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_198[0] = 1;
  local_190 = &DAT_7ff6741c38e0;
  local_188 = (wchar_t *)0x0;
  local_180 = (wchar_t *)0x0;
  local_178 = 0;
  local_170 = 0;
  local_158 = &DAT_7ff674179fdc;
  local_150 = 3;
  local_14c = 1;
  local_160 = &DAT_7ff67419e9f0;
  local_148 = 2;
  local_1c8 = &local_180;
  sVar3 = FUN_7ff674132b50(param_2,&local_160,2,&local_188);
  if (sVar3 == 0) {
    local_1c0 = L"HandleCacheGame_LoadUncompletedWarehouseItemAcquisitionReq";
    local_1c8 = (wchar_t **)0x7ff674187eb8;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1141,L"[%s], %s; failed to decompose packet");
  }
  else {
    cVar2 = (**(code **)(local_190 + 8))(&local_190,local_198);
    if ((cVar2 != '\0') &&
       (cVar2 = (**(code **)(local_190 + 0x10))(&local_190,local_198), cVar2 != '\0')) {
      local_128 = (short *)0x0;
      local_130 = (undefined **)0x0;
      local_120 = 0;
      local_118 = 0;
      local_110 = &DAT_7ff6741df6a8;
      local_100 = 0;
      local_f8 = 0;
      local_e8 = 0;
      local_e0 = 0;
      local_f0 = &DAT_7ff67419e9b0;
      aiStack_c0[3] = -1;
      local_50 = -1;
      local_138[0] = 0;
      local_108 = 0xcd;
      FUN_7ff674096fd0(&local_f0,"hiqqCqQ;",2);
      local_130 = &local_110;
      FUN_7ff674132240(&local_130,&local_f0);
      sVar3 = FUN_7ff674097190(local_138,2,local_188,local_180);
      if (sVar3 != 0) {
        if ((local_128 == (short *)0x0) || ((ushort)(4000U - *local_128) < 2)) {
          FUN_7ff674132240(&local_130,&local_f0);
        }
        FUN_7ff67413a200(&local_f0,&local_130);
        if ((local_178 != 0) && (iVar5 = 0, 0 < local_170)) {
          lVar6 = 0;
          lVar7 = local_178;
          iVar4 = local_170;
          do {
            puVar1 = *(undefined8 **)(lVar6 + lVar7);
            if (puVar1 != (undefined8 *)0x0) {
              sVar3 = FUN_7ff674097190(local_138,2,*puVar1,*(char *)((longlong)puVar1 + 9) != '\0');
              if (sVar3 == 0) {
                local_1a0 = local_170;
                local_1a8 = local_180;
                local_1b0 = local_188;
                local_1b8 = (wchar_t *)CONCAT44(local_1b8._4_4_,iVar5);
                local_1c0 = L"HandleCacheGame_LoadUncompletedWarehouseItemAcquisitionReq";
                local_1c8 = (wchar_t **)0x7ff674187eb8;
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x115a,
                                 L"== CRASH == [%s], %s; failed to compose log in packet, index:%d, gameTid:0x%I64X, pcId:0x%I64X, logCount:%d"
                                );
                local_1a8 = (wchar_t *)CONCAT44(local_1a8._4_4_,local_170);
                local_1b0 = local_180;
                local_1b8 = local_188;
                local_1c0 = (wchar_t *)CONCAT44(local_1c0._4_4_,iVar5);
                local_1c8 = (wchar_t **)0x7ff674198470;
                FUN_7ff674131110(L"CachePacketHandler.cpp",0x115a,
                                 L"== CRASH == [%s], %s; failed to compose log in packet, index:%d, gameTid:0x%I64X, pcId:0x%I64X, logCount:%d"
                                 ,L"cache packet handler");
                goto LAB_7ff6740e0de5;
              }
              if (local_50 < 0) {
                local_e0 = CONCAT44(aiStack_c0[aiStack_c0[3]] + 1,(undefined4)local_e0);
              }
              else {
                aiStack_98[(longlong)local_50 * 8] = aiStack_c0[aiStack_c0[3]] + 1;
              }
              *(short *)auStack_d8[aiStack_c0[3]] = *(short *)auStack_d8[aiStack_c0[3]] + 1;
              lVar7 = local_178;
              iVar4 = local_170;
            }
            iVar5 = iVar5 + 1;
            lVar6 = lVar6 + 8;
          } while (iVar5 < iVar4);
        }
        FUN_7ff67413a4d0(&local_f0);
        if (local_130 != (undefined **)0x0) {
          (**(code **)(*local_130 + 8))(local_130,local_128);
        }
        FUN_7ff674143c80(local_120,*(undefined8 *)(param_1 + 0x108),*(undefined8 *)(param_1 + 0x120)
                        );
        local_168 = local_120;
        (*(code *)0x7ffddd12d780)(param_1 + 0x18);
        FUN_7ff6741349a0(param_1,&local_168);
        (*(code *)0x7ffddd12d880)(param_1 + 0x18);
        FUN_7ff674132010(&local_130);
        goto LAB_7ff6740e0e1b;
      }
      local_1a8 = (wchar_t *)CONCAT44(local_1a8._4_4_,local_170);
      local_1b0 = local_180;
      local_1b8 = local_188;
      local_1c0 = L"HandleCacheGame_LoadUncompletedWarehouseItemAcquisitionReq";
      local_1c8 = (wchar_t **)0x7ff674187eb8;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x114f,
                       L"== CRASH == [%s], %s; failed to compose packet, gameTid:0x%I64X, pcId:0x%I64X, logCount:%d"
                      );
      local_1b0 = (wchar_t *)CONCAT44(local_1b0._4_4_,local_170);
      local_1b8 = local_180;
      local_1c0 = local_188;
      local_1c8 = (wchar_t **)0x7ff674198470;
      FUN_7ff674131110(L"CachePacketHandler.cpp",0x114f,
                       L"== CRASH == [%s], %s; failed to compose packet, gameTid:0x%I64X, pcId:0x%I64X, logCount:%d"
                       ,L"cache packet handler");
LAB_7ff6740e0de5:
      FUN_7ff674132010(&local_130);
    }
    local_1c0 = (wchar_t *)CONCAT44(local_1c0._4_4_,(int)local_198[0]);
    local_1c8 = (wchar_t **)local_180;
    FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0xce,local_188);
  }
LAB_7ff6740e0e1b:
  local_1c0 = L"HandleCacheGame_LoadUncompletedWarehouseItemAcquisitionReq";
  local_1c8 = (wchar_t **)0x7ff674187eb8;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x116f,L"[%s], %s; <END PACKET HANDLER>");
  FUN_7ff6740f4fc0(&local_190);
  return 1;
}



// ===== sub_60E80  HandleCacheGame_MakeMileageDepositReq  size=1531 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_MakeMileageDepositReq(longlong param_1,undefined8 param_2)

{
  short *psVar1;
  undefined8 *puVar2;
  char cVar3;
  short sVar4;
  undefined8 *puVar5;
  int iVar6;
  undefined8 uVar7;
  int iVar8;
  undefined1 auStack_2f8 [32];
  wchar_t *local_2d8;
  wchar_t *local_2d0;
  short *local_2c8;
  undefined8 *local_2c0;
  undefined8 *local_2b8;
  undefined8 *local_2b0;
  uint local_2a8;
  uint local_2a0;
  uint local_298;
  uint local_290;
  uint local_288;
  uint local_280;
  uint local_278;
  uint local_270;
  uint local_268;
  uint local_260;
  int local_258;
  undefined8 local_250;
  undefined8 local_248;
  undefined8 local_240;
  char local_238 [4];
  short local_234 [2];
  undefined8 local_230;
  undefined *local_228;
  undefined4 local_220;
  undefined8 *local_218;
  longlong local_210;
  short *local_208;
  undefined8 *local_200;
  wchar_t local_1f8 [4];
  undefined8 local_1f0;
  undefined8 local_1e8;
  short local_1e0 [4];
  undefined8 local_1d8;
  undefined8 local_1d0;
  undefined8 local_1c8;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined *local_1a8;
  undefined8 local_1a0;
  undefined4 local_198;
  longlong local_190;
  undefined4 local_188;
  undefined *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined4 local_168;
  undefined4 local_14c;
  undefined2 local_148;
  undefined4 local_144;
  undefined1 local_138 [8];
  longlong *local_130;
  undefined8 local_128;
  undefined1 local_f0 [168];
  ulonglong local_48;
  
  local_230 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_2f8;
  local_2d0 = L"HandleCacheGame_MakeMileageDepositReq";
  local_2d8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1175,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_238[0] = '\0';
  puVar5 = *(undefined8 **)(param_1 + 0xf0);
  if (puVar5 == (undefined8 *)0x0) {
    local_178 = 0;
    local_170 = 0;
    local_168 = 0;
    local_180 = &DAT_7ff67419ea30;
    local_14c = 0xffffffff;
    local_1a0 = 0;
    local_198 = 0;
    local_190 = 0;
    local_188 = 0;
    local_1a8 = &DAT_7ff6741df6c0;
    local_148 = 0;
    local_144 = 0;
    puVar5 = (undefined8 *)FUN_7ff674134750(param_1,&local_1a8);
    local_1a8 = &DAT_7ff6741f2320;
    if (local_190 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))
                (DAT_7ff67421fd50,local_190,L"source\\PacketUtil.cpp",0x12e);
      local_190 = 0;
    }
  }
  cVar3 = FragmentPacketConcatenater__Add___failed__add_failed(puVar5,param_2,local_238);
  if (cVar3 == '\0') {
    local_2d0 = L"HandleCacheGame_MakeMileageDepositReq";
    local_2d8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1181,L"[%s], %s; invalid packet from peer");
    (**(code **)*puVar5)(puVar5);
    uVar7 = 0x1183;
  }
  else {
    if (local_238[0] != '\0') {
      local_234[0] = 1;
      local_228 = &DAT_7ff6741cf0a0;
      local_220 = 0xe;
      local_218 = (undefined8 *)0x0;
      local_218 = (undefined8 *)
                  (**(code **)(*DAT_7ff67421fd50 + 0x18))
                            (DAT_7ff67421fd50,0x28,L"PropertyTransactionJobContext.cpp",0x3c);
      if (local_218 == (undefined8 *)0x0) {
        local_218 = (undefined8 *)0x0;
      }
      else {
        *(undefined4 *)((longlong)local_218 + 0xc) = 1;
        *(undefined4 *)(local_218 + 1) = 10;
        local_218[2] = 0;
        *local_218 = &DAT_7ff6741c6ae0;
        local_218[3] = 0;
        *(undefined4 *)(local_218 + 4) = 0;
        *(undefined2 *)((longlong)local_218 + 0x24) = 1;
      }
      local_228 = &DAT_7ff6741cf1a8;
      local_208 = (short *)0x0;
      local_200 = (undefined8 *)0x0;
      local_1f8[0] = L'\0';
      local_1f0 = 0;
      local_1e8 = 0;
      local_1e0[0] = 0;
      local_1d8 = 0;
      local_1d0 = 0;
      local_1c8 = 0;
      local_1c0 = 0;
      local_1b8 = 0;
      local_210 = param_1;
      (**(code **)(puVar5[5] + 8))(puVar5 + 5,"hiqqhohqqqCQqqcbhbhss;",2);
      local_2b0 = &local_1d8;
      local_2b8 = &local_1c8;
      local_2c0 = &local_1d0;
      local_2c8 = local_1e0;
      local_2d0 = (wchar_t *)&local_1f0;
      local_2d8 = local_1f8;
      cVar3 = FUN_7ff67413acb0(puVar5,8,&local_208,&local_200);
      puVar2 = local_218;
      if (cVar3 == '\0') {
        local_2d0 = L"HandleCacheGame_MakeMileageDepositReq";
        local_2d8 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x119c,L"[%s], %s; failed to decompose packet")
        ;
      }
      else if ((local_218 == (undefined8 *)0x0) || (local_218[3] != 0)) {
LAB_7ff6740e12f5:
        local_258 = (int)local_1e0[0];
        local_240 = local_1c8;
        local_248 = local_1d0;
        local_250 = local_1d8;
        local_260 = (uint)local_1e8._7_1_;
        local_268 = (uint)local_1e8._6_1_;
        local_270 = (uint)local_1e8._5_1_;
        local_278 = (uint)local_1e8._4_1_;
        local_280 = (uint)local_1e8._3_1_;
        local_288 = (uint)local_1e8._2_1_;
        local_290 = (uint)local_1e8._1_1_;
        local_298 = (uint)(byte)local_1e8;
        local_2a0 = (uint)local_1f0._6_2_;
        local_2a8 = (uint)local_1f0._4_2_;
        local_2b0 = (undefined8 *)CONCAT44(local_2b0._4_4_,(undefined4)local_1f0);
        local_2b8 = (undefined8 *)CONCAT44(local_2b8._4_4_,(int)local_1f8[0]);
        local_2c0 = local_200;
        local_2c8 = local_208;
        local_2d0 = L"HandleCacheGame_MakeMileageDepositReq";
        local_2d8 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x11a2,
                         L"[%s], %s; failed to decompose sync in packet, gameTid:0x%I64X, pcId:0x%I64X, worldId:%d, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, planId:%d, expirationTime:%I64d, base:%I64d, bonus:%I64d"
                        );
      }
      else {
        sVar4 = FUN_7ff67413a9a0(puVar5 + 5,(ulonglong)*(uint *)(puVar5 + 8) + puVar5[1],
                                 *(int *)(puVar5 + 2) - *(uint *)(puVar5 + 8));
        if (0 < sVar4) {
          uVar7 = (**(code **)(*DAT_7ff67421fd50 + 0x20))
                            (DAT_7ff67421fd50,(longlong)sVar4 * 0x70,L"PropertyTransaction.cpp",
                             0x14f);
          puVar2[3] = uVar7;
          iVar8 = (int)sVar4;
          *(int *)(puVar2 + 4) = iVar8;
          iVar6 = 0;
          if (0 < iVar8) {
            do {
              cVar3 = FUN_7ff67410ce70((longlong)iVar6 * 0x70 + puVar2[3],iVar6 + 1,puVar5);
              if (cVar3 == '\0') goto LAB_7ff6740e12f5;
              *(int *)((longlong)puVar5 + 0x3c) =
                   *(int *)((longlong)puVar5 +
                           (longlong)*(int *)((longlong)puVar5 + 0x5c) * 4 + 0x50) + 1;
              psVar1 = (short *)((longlong)puVar5 +
                                (longlong)*(int *)((longlong)puVar5 + 0x5c) * 2 + 0x48);
              *psVar1 = *psVar1 + -1;
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar8);
          }
        }
        FUN_7ff67413a910(puVar5 + 5);
        *(undefined1 *)((longlong)puVar2 + 0x24) = 1;
        cVar3 = (**(code **)(local_228 + 8))(&local_228,local_234);
        if ((cVar3 == '\0') ||
           (cVar3 = (**(code **)(local_228 + 0x10))(&local_228,local_234), cVar3 == '\0')) {
          FUN_7ff674120390(local_138,0xf2,"hiqECQqqcbQ;");
          FUN_7ff674132240(&local_130,local_f0);
          sVar4 = FUN_7ff674097190(local_138,2,local_208,(int)local_234[0]);
          if ((sVar4 != 0) &&
             ((local_218 != (undefined8 *)0x0 &&
              (cVar3 = FUN_7ff67410d340(local_218,local_138), cVar3 != '\0')))) {
            if (local_130 != (longlong *)0x0) {
              (**(code **)(*local_130 + 8))(local_130,local_128);
            }
            FUN_7ff674134550(param_1,&local_130);
          }
          FUN_7ff674132010(&local_130);
        }
      }
      (**(code **)*puVar5)(puVar5);
      local_2d0 = L"HandleCacheGame_MakeMileageDepositReq";
      local_2d8 = L"cache packet handler";
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x11be,L"[%s], %s; <END PACKET HANDLER>");
      local_228 = &DAT_7ff6741cf0a0;
      if (local_218 == (undefined8 *)0x0) {
        return 1;
      }
      FUN_7ff674081210(local_218,L"PropertyTransactionJobContext.cpp",0x42);
      return 1;
    }
    uVar7 = 0x1189;
  }
  local_2d0 = L"HandleCacheGame_MakeMileageDepositReq";
  local_2d8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",uVar7,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_61480  HandleCacheGame_FinishMileageDepositNotify  size=229 =====

undefined8 HandleCacheGame_FinishMileageDepositNotify(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 local_res10;
  undefined2 local_res18 [4];
  undefined8 uVar2;
  undefined *local_20;
  undefined8 local_18;
  undefined8 local_10;
  
  uVar2 = 0xfffffffffffffffe;
  local_res10 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x11c4,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_FinishMileageDepositNotify",
                   0xfffffffffffffffe);
  local_res18[0] = 1;
  local_20 = &DAT_7ff67419ecc8;
  local_18 = 0;
  local_10 = 0;
  cVar1 = UpdateMileageDepositStateToTheDepositSuccessJob__Initialize(&local_20,&local_res10);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_20 + 8))(&local_20,local_res18);
    if (cVar1 != '\0') {
      (**(code **)(local_20 + 0x10))(&local_20,local_res18);
    }
  }
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x11cf,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_FinishMileageDepositNotify",uVar2);
  return 1;
}



// ===== sub_61570  HandleCacheGame_FailMileageDepositNotify  size=228 =====

undefined8 HandleCacheGame_FailMileageDepositNotify(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 local_res10;
  undefined2 local_res18 [4];
  undefined8 uVar2;
  undefined *local_20;
  undefined8 local_18;
  undefined4 local_10;
  
  uVar2 = 0xfffffffffffffffe;
  local_res10 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x11d5,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_FailMileageDepositNotify",
                   0xfffffffffffffffe);
  local_res18[0] = 1;
  local_20 = &DAT_7ff67419ece0;
  local_18 = 0;
  local_10 = 0;
  cVar1 = UpdateMileageDepositStateToTheDepositFailJob__Initialize(&local_20,&local_res10);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_20 + 8))(&local_20,local_res18);
    if (cVar1 != '\0') {
      (**(code **)(local_20 + 0x10))(&local_20,local_res18);
    }
  }
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x11e0,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_FailMileageDepositNotify",uVar2);
  return 1;
}



// ===== sub_61660  HandleCacheGame_LoadCharacterMileageDepositRetryListReq  size=1077 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8
HandleCacheGame_LoadCharacterMileageDepositRetryListReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  longlong *plVar3;
  longlong *plVar4;
  undefined1 auStack_1d8 [32];
  wchar_t *local_1b8;
  wchar_t *local_1b0;
  undefined8 local_1a8;
  undefined8 local_1a0;
  int local_198;
  short local_188 [4];
  undefined8 local_180;
  undefined2 local_178 [4];
  undefined *local_170;
  undefined8 local_168;
  longlong *local_160;
  longlong *local_158;
  undefined8 local_150;
  undefined8 local_140;
  undefined4 local_138 [2];
  undefined **local_130;
  short *local_128;
  undefined8 local_120;
  undefined8 local_118;
  undefined *local_110;
  undefined2 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined *local_f0;
  undefined8 local_e8;
  undefined8 local_e0;
  undefined8 local_d8 [3];
  int aiStack_c0 [10];
  int aiStack_98 [18];
  int local_50;
  ulonglong local_48;
  
  local_140 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_1d8;
  local_1b0 = L"HandleCacheGame_LoadCharacterMileageDepositRetryListReq";
  local_1b8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x11e6,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_178[0] = 0;
  local_180 = 0;
  local_188[0] = 1;
  local_170 = &DAT_7ff6741c3b40;
  local_168 = 0;
  local_160 = (longlong *)0x0;
  local_158 = (longlong *)0x0;
  local_150 = 0;
  local_1b8 = (wchar_t *)&local_168;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff674179fdc,local_178,&local_180);
  if (sVar2 == 0) {
    local_1b0 = L"HandleCacheGame_LoadCharacterMileageDepositRetryListReq";
    local_1b8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x11f2,L"[%s], %s; failed to decompose packet");
  }
  else {
    cVar1 = (**(code **)(local_170 + 8))(&local_170,local_188);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_170 + 0x10))(&local_170,local_188), cVar1 != '\0')) {
      local_128 = (short *)0x0;
      local_130 = (undefined **)0x0;
      local_120 = 0;
      local_118 = 0;
      local_110 = &DAT_7ff6741df6a8;
      local_100 = 0;
      local_f8 = 0;
      local_e8 = 0;
      local_e0 = 0;
      local_f0 = &DAT_7ff67419e9b0;
      aiStack_c0[3] = -1;
      local_50 = -1;
      local_138[0] = 0;
      local_108 = 0xf6;
      FUN_7ff674096fd0(&local_f0,"hiqCqqhohqqqq;",2);
      local_130 = &local_110;
      FUN_7ff674132240(&local_130,&local_f0);
      sVar2 = FUN_7ff674097190(local_138,1,local_180);
      if (sVar2 != 0) {
        if ((local_128 == (short *)0x0) || ((ushort)(4000U - *local_128) < 2)) {
          FUN_7ff674132240(&local_130,&local_f0);
        }
        FUN_7ff67413a200(&local_f0,&local_130);
        plVar3 = local_158;
        for (plVar4 = local_160; plVar4 != plVar3; plVar4 = plVar4 + 1) {
          if (*plVar4 != 0) {
            cVar1 = FUN_7ff6740fdfe0(*plVar4,local_138);
            if (cVar1 == '\0') {
              local_1a0 = local_168;
              local_1a8 = local_180;
              local_1b0 = L"HandleCacheGame_LoadCharacterMileageDepositRetryListReq";
              local_1b8 = L"cache packet handler";
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1209,
                               L"[%s], %s; failed to compose retrieve mileage deposit retry list ok packet, gameTid:0x%I64X, pcId:0x%I64X"
                              );
              goto LAB_7ff6740e19c5;
            }
            if (local_50 < 0) {
              local_e0 = CONCAT44(aiStack_c0[aiStack_c0[3]] + 1,(undefined4)local_e0);
            }
            else {
              aiStack_98[(longlong)local_50 * 8] = aiStack_c0[aiStack_c0[3]] + 1;
            }
            *(short *)local_d8[aiStack_c0[3]] = *(short *)local_d8[aiStack_c0[3]] + 1;
            plVar3 = local_158;
          }
        }
        FUN_7ff67413a4d0(&local_f0);
        if (local_130 != (undefined **)0x0) {
          (**(code **)(*local_130 + 8))(local_130,local_128);
        }
        FUN_7ff674134550(param_1,&local_130);
        local_1a0 = local_168;
        local_1a8 = local_180;
        local_1b0 = L"HandleCacheGame_LoadCharacterMileageDepositRetryListReq";
        local_1b8 = L"cache packet handler";
        FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x1212,
                         L"[%s], %s; sent retrieve mileage deposit retry list success ack, gameTid:0x%I64X, pcId:0x%I64X"
                        );
        FUN_7ff674132010(&local_130);
        goto LAB_7ff6740e1a38;
      }
      local_1a0 = local_168;
      local_1a8 = local_180;
      local_1b0 = L"HandleCacheGame_LoadCharacterMileageDepositRetryListReq";
      local_1b8 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1201,
                       L"[%s], %s; failed to compose retrieve mileage deposit retry list ok packet, gameTid:0x%I64X, pcId:0x%I64X"
                      );
LAB_7ff6740e19c5:
      local_188[0] = 2;
      FUN_7ff674132010(&local_130);
    }
    local_1b8 = (wchar_t *)CONCAT44(local_1b8._4_4_,(int)local_188[0]);
    FUN_7ff674134520(param_1,&DAT_7ff67418d0c4,0xf7,local_180);
    local_198 = (int)local_188[0];
    local_1a0 = local_168;
    local_1a8 = local_180;
    local_1b0 = L"HandleCacheGame_LoadCharacterMileageDepositRetryListReq";
    local_1b8 = L"cache packet handler";
    FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x121b,
                     L"[%s], %s; sent retrieve mileage deposit retry list failure ack, gameTid:0x%I64X, pcId:0x%I64X, failReason:%d"
                    );
  }
LAB_7ff6740e1a38:
  local_1b0 = L"HandleCacheGame_LoadCharacterMileageDepositRetryListReq";
  local_1b8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x121e,L"[%s], %s; <END PACKET HANDLER>");
  FUN_7ff6740fde20(&local_170);
  return 1;
}



// ===== sub_61AA0  HandleCacheGame_LoadMileageDepositRetryListReq  size=747 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_LoadMileageDepositRetryListReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_1a8 [32];
  wchar_t *local_188;
  wchar_t *local_180;
  longlong local_178;
  short local_168 [2];
  undefined2 local_164 [2];
  undefined *local_160;
  longlong local_158;
  longlong local_150;
  undefined8 local_148;
  undefined8 local_138;
  undefined4 local_128 [2];
  undefined **local_120;
  undefined8 local_118;
  undefined8 local_110;
  undefined8 local_108;
  undefined *local_100;
  undefined2 local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined *local_e0;
  undefined8 local_d8;
  undefined8 local_d0;
  undefined4 local_a4;
  undefined4 local_40;
  ulonglong local_38;
  
  local_138 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_1a8;
  local_180 = L"HandleCacheGame_LoadMileageDepositRetryListReq";
  local_188 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1224,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_164[0] = 0;
  local_168[0] = 1;
  local_160 = &DAT_7ff6741c3b58;
  local_158 = 0;
  local_150 = 0;
  local_148 = 0;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff6741885fc,local_164);
  if (sVar2 == 0) {
    local_180 = L"HandleCacheGame_LoadMileageDepositRetryListReq";
    local_188 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x122c,L"[%s], %s; failed to decompose packet");
  }
  else {
    cVar1 = (**(code **)(local_160 + 8))(&local_160,local_168);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_160 + 0x10))(&local_160,local_168), cVar1 != '\0')) {
      local_118 = 0;
      local_120 = (undefined **)0x0;
      local_110 = 0;
      local_108 = 0;
      local_100 = &DAT_7ff6741df6a8;
      local_f0 = 0;
      local_e8 = 0;
      local_d8 = 0;
      local_d0 = 0;
      local_e0 = &DAT_7ff67419e9b0;
      local_a4 = 0xffffffff;
      local_40 = 0xffffffff;
      local_128[0] = 0;
      local_f8 = 0xf9;
      FUN_7ff674096fd0(&local_e0,"hiCqqhohqqqqs;",2);
      local_120 = &local_100;
      FUN_7ff674132240(&local_120,&local_e0);
      cVar1 = FUN_7ff6740fe170(&local_160,local_128);
      if (cVar1 != '\0') {
        if (local_120 != (undefined **)0x0) {
          (**(code **)(*local_120 + 8))(local_120,local_118);
        }
        FUN_7ff674134550(param_1,&local_120);
        local_178 = local_150 - local_158 >> 3;
        local_180 = L"HandleCacheGame_LoadMileageDepositRetryListReq";
        local_188 = L"cache packet handler";
        FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x1241,
                         L"[%s], %s; sent load mileage deposit retry list success ack, retryListCount:%d"
                        );
        FUN_7ff674132010(&local_120);
        goto LAB_7ff6740e1d30;
      }
      local_180 = L"HandleCacheGame_LoadMileageDepositRetryListReq";
      local_188 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1239,
                       L"[%s], %s; failed to compose load mileage deposit retry list ok packet");
      local_168[0] = 2;
      FUN_7ff674132010(&local_120);
    }
    FUN_7ff674134520(param_1,&DAT_7ff6741884c8,0xfa,(int)local_168[0]);
    local_178 = CONCAT44(local_178._4_4_,(int)local_168[0]);
    local_180 = L"HandleCacheGame_LoadMileageDepositRetryListReq";
    local_188 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1248,
                     L"[%s], %s; sent load mileage deposit retry list failure ack, failReason:%d");
  }
LAB_7ff6740e1d30:
  local_180 = L"HandleCacheGame_LoadMileageDepositRetryListReq";
  local_188 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x124b,L"[%s], %s; <END PACKET HANDLER>");
  FUN_7ff6740fe0c0(&local_160);
  return 1;
}



// ===== sub_61D90  HandleCacheGame_RetrievePcDataReq  size=594 =====

undefined8 HandleCacheGame_RetrievePcDataReq(longlong param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  char local_res18 [8];
  undefined2 local_res20 [4];
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  undefined8 *local_20;
  
  local_28 = 0xfffffffffffffffe;
  local_res20[0] = 0;
  local_30 = 0;
  local_38 = 0;
  local_res18[0] = '\0';
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff674198eb4,local_res20,local_res18,&local_38,&local_30);
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x125e,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_RetrievePcDataReq");
  }
  else {
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x38,L"CachePacketHandler.cpp",0x1262);
    local_20 = puVar3;
    if (puVar3 == (undefined8 *)0x0) {
      puVar3 = (undefined8 *)0x0;
    }
    else {
      *(undefined4 *)((longlong)puVar3 + 0xc) = 1;
      *(undefined4 *)(puVar3 + 1) = 10;
      puVar3[2] = 0;
      *puVar3 = &DAT_7ff67417a4d0;
      puVar3[3] = param_1;
      puVar3[4] = local_30;
      puVar3[5] = local_38;
      *(char *)(puVar3 + 6) = local_res18[0];
      if (param_1 != 0) {
        FUN_7ff674081130(param_1,L"CacheCallback.cpp",0x6b);
      }
    }
    cVar1 = FUN_7ff674122850(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),local_38,local_38,puVar3);
    if (cVar1 == '\0') {
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1265,
                       L"[%s], %s; failed to add select cache operation, gameTid:0x%I64X, pcId:0x%I64X, type:%d"
                       ,L"cache packet handler",L"HandleCacheGame_RetrievePcDataReq",local_30,
                       local_38,2);
      FUN_7ff674134520(param_1,"hQqqE",0xd1,(int)local_res18[0],local_38,local_30,2);
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x1271,
                       L"[%s], %s; sent retrieve pc data failure ack, gameTid:0x%I64X, pcId:0x%I64X, selectReason:%d, failReason:%d"
                       ,L"cache packet handler",L"HandleCacheGame_RetrievePcDataReq",local_30,
                       local_38,(int)local_res18[0],2);
      if (puVar3 == (undefined8 *)0x0) {
        return 1;
      }
      uVar4 = 0x1274;
    }
    else {
      uVar4 = 0x126b;
    }
    FUN_7ff674081210(puVar3,L"CachePacketHandler.cpp",uVar4);
  }
  return 1;
}



// ===== sub_61FF0  HandleCacheGame_TradeItemReq  size=2359 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_TradeItemReq(undefined8 param_1,longlong param_2)

{
  char *pcVar1;
  char cVar2;
  short sVar3;
  longlong lVar4;
  undefined8 *puVar5;
  longlong lVar6;
  undefined1 auStack_308 [32];
  wchar_t *local_2e8;
  wchar_t **local_2e0;
  wchar_t **local_2d8;
  wchar_t *local_2d0;
  wchar_t *local_2c8;
  int local_2c0;
  int local_2b8;
  wchar_t *local_2b0;
  wchar_t *local_2a8;
  wchar_t *local_298;
  char local_290 [8];
  wchar_t *local_288;
  wchar_t *local_280;
  int local_278;
  char acStack_270 [8];
  wchar_t *apwStack_268 [31];
  int local_170;
  char acStack_168 [8];
  wchar_t *apwStack_160 [31];
  undefined *local_68;
  char *local_60;
  undefined4 local_58;
  int local_54;
  uint local_50;
  short asStack_48 [4];
  int aiStack_40 [4];
  ulonglong local_30;
  
  local_30 = DAT_7ff674217020 ^ (ulonglong)auStack_308;
  FUN_7ff67415857c(&local_298,0,0x230);
  local_68 = &DAT_7ff67419ea30;
  local_2d8 = &local_280;
  local_2e0 = &local_288;
  local_2e8 = (wchar_t *)local_290;
  local_60 = "hqqqqCcihq;Ccihq;";
  local_58 = 0x11;
  local_54 = 1;
  local_50 = 2;
  aiStack_40[3] = -1;
  sVar3 = FUN_7ff674132b50(param_2,&local_68,4,&local_298);
  if (sVar3 == 0) {
    local_2e0 = (wchar_t **)0x7ff674198fd8;
    local_2e8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1281,
                     L"== CRASH == [%s], %s; failed to decompose packet");
    local_2e8 = L"HandleCacheGame_TradeItemReq";
    FUN_7ff674131110(L"CachePacketHandler.cpp",0x1281,
                     L"== CRASH == [%s], %s; failed to decompose packet",L"cache packet handler");
  }
  else {
    if (param_2 == 0) {
      FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
      FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
      FUN_7ff67413c000("source\\PacketUtil.cpp",0xf1,&DAT_7ff674178378);
    }
    FUN_7ff67413a9a0(&local_68,(ulonglong)local_50 + 2 + (longlong)*(short **)(param_2 + 8),
                     (ushort)(**(short **)(param_2 + 8) - 2) - local_50);
    lVar6 = (longlong)aiStack_40[3];
    local_54 = aiStack_40[lVar6] + 1;
    sVar3 = asStack_48[lVar6] + -1;
    asStack_48[lVar6] = sVar3;
    while (-1 < sVar3) {
      lVar6 = (longlong)local_278;
      lVar4 = lVar6 * 0x20;
      pcVar1 = acStack_270 + lVar4;
      local_2d8 = apwStack_268 + lVar6 * 4 + 1;
      local_2e0 = apwStack_268 + lVar6 * 4;
      local_2e8 = (wchar_t *)(acStack_270 + lVar4 + 4);
      sVar3 = FUN_7ff674132b50(param_2,&local_68,4,pcVar1);
      if (sVar3 == 0) {
        local_2c8 = local_280;
        local_2d0 = local_288;
        local_2d8 = (wchar_t **)local_298;
        local_2e0 = (wchar_t **)0x7ff674198fd8;
        local_2e8 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x128c,
                         L"== CRASH == [%s], %s; failed to decompose packet, tid:0x%I64X, offerer:0x%I64X, accepter:0x%I64X"
                        );
        local_2d0 = local_280;
        local_2d8 = (wchar_t **)local_288;
        local_2e0 = (wchar_t **)local_298;
        local_2e8 = L"HandleCacheGame_TradeItemReq";
        FUN_7ff674131110(L"CachePacketHandler.cpp",0x128c,
                         L"== CRASH == [%s], %s; failed to decompose packet, tid:0x%I64X, offerer:0x%I64X, accepter:0x%I64X"
                         ,L"cache packet handler");
        return 1;
      }
      cVar2 = *pcVar1;
      if (cVar2 == '\x03') {
        acStack_270[lVar4 + 1] = '\x02';
      }
      else if (cVar2 == '\x04') {
        acStack_270[lVar4 + 1] = '\x03';
      }
      else if (cVar2 == '\x05') {
        acStack_270[lVar4 + 1] = '\x06';
      }
      else if (cVar2 == '\v') {
        acStack_270[lVar4 + 1] = '\x05';
      }
      else {
        if (cVar2 != '\x0f') {
          local_2a8 = apwStack_268[lVar6 * 4 + 1];
          local_2b8 = (int)*(short *)(apwStack_268 + lVar6 * 4);
          local_2c0 = *(int *)(acStack_270 + lVar4 + 4);
          local_2b0 = (wchar_t *)CONCAT44(local_2b0._4_4_,(int)*pcVar1);
          local_2c8 = local_280;
          local_2d0 = local_288;
          local_2d8 = (wchar_t **)local_298;
          local_2e0 = (wchar_t **)0x7ff674198fd8;
          local_2e8 = L"cache packet handler";
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x129c,
                           L"== CRASH == [%s], %s; invalid category, tid:0x%I64X, offerer:0x%I64X, accepter:0x%I64X, itemDataId:%d, itemLevel:%d, cacheId:%d, itemInstanceId:0x%I64X"
                          );
          local_2b0 = apwStack_268[lVar6 * 4 + 1];
          local_2c0 = (int)*(short *)(apwStack_268 + lVar6 * 4);
          local_2b8 = (int)*pcVar1;
          local_2c8 = (wchar_t *)CONCAT44(local_2c8._4_4_,*(undefined4 *)(acStack_270 + lVar4 + 4));
          local_2d0 = local_280;
          local_2d8 = (wchar_t **)local_288;
          local_2e0 = (wchar_t **)local_298;
          local_2e8 = L"HandleCacheGame_TradeItemReq";
          FUN_7ff674131110(L"CachePacketHandler.cpp",0x129c,
                           L"== CRASH == [%s], %s; invalid category, tid:0x%I64X, offerer:0x%I64X, accepter:0x%I64X, itemDataId:%d, itemLevel:%d, cacheId:%d, itemInstanceId:0x%I64X"
                           ,L"cache packet handler");
          local_2e8 = (wchar_t *)CONCAT44(local_2e8._4_4_,0xa0);
          goto LAB_7ff6740e28e5;
        }
        acStack_270[lVar4 + 1] = '\x04';
      }
      lVar6 = (longlong)aiStack_40[3];
      local_278 = local_278 + 1;
      local_54 = aiStack_40[lVar6] + 1;
      sVar3 = asStack_48[lVar6] + -1;
      asStack_48[lVar6] = sVar3;
    }
    if ((aiStack_40[3] < 0) || (local_60[aiStack_40[aiStack_40[3]]] != 'C')) {
      FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
      FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
      FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
    }
    (**(code **)(local_68 + 0x38))(&local_68);
    aiStack_40[3] = aiStack_40[3] + -1;
    FUN_7ff67413a9a0(&local_68,(ulonglong)local_50 + 2 + (longlong)*(short **)(param_2 + 8),
                     (ushort)(**(short **)(param_2 + 8) - 2) - local_50);
    lVar6 = (longlong)aiStack_40[3];
    local_54 = aiStack_40[lVar6] + 1;
    sVar3 = asStack_48[lVar6] + -1;
    asStack_48[lVar6] = sVar3;
    while (-1 < sVar3) {
      lVar6 = (longlong)local_170;
      lVar4 = lVar6 * 0x20;
      pcVar1 = acStack_168 + lVar4;
      local_2d8 = apwStack_160 + lVar6 * 4 + 1;
      local_2e0 = apwStack_160 + lVar6 * 4;
      local_2e8 = (wchar_t *)(acStack_168 + lVar4 + 4);
      sVar3 = FUN_7ff674132b50(param_2,&local_68,4,pcVar1);
      if (sVar3 == 0) {
        local_2c8 = local_280;
        local_2d0 = local_288;
        local_2d8 = (wchar_t **)local_298;
        local_2e0 = (wchar_t **)0x7ff674198fd8;
        local_2e8 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x12ac,
                         L"== CRASH == [%s], %s; failed to decompose packet, tid:0x%I64X, offerer:0x%I64X, accepter:0x%I64X"
                        );
        local_2d0 = local_280;
        local_2d8 = (wchar_t **)local_288;
        local_2e0 = (wchar_t **)local_298;
        local_2e8 = L"HandleCacheGame_TradeItemReq";
        FUN_7ff674131110(L"CachePacketHandler.cpp",0x12ac,
                         L"== CRASH == [%s], %s; failed to decompose packet, tid:0x%I64X, offerer:0x%I64X, accepter:0x%I64X"
                         ,L"cache packet handler");
        return 1;
      }
      cVar2 = *pcVar1;
      if (cVar2 == '\x03') {
        acStack_168[lVar4 + 1] = '\x02';
      }
      else if (cVar2 == '\x04') {
        acStack_168[lVar4 + 1] = '\x03';
      }
      else if (cVar2 == '\x05') {
        acStack_168[lVar4 + 1] = '\x06';
      }
      else if (cVar2 == '\v') {
        acStack_168[lVar4 + 1] = '\x05';
      }
      else {
        if (cVar2 != '\x0f') {
          local_2a8 = apwStack_160[lVar6 * 4 + 1];
          local_2b8 = (int)*(short *)(apwStack_160 + lVar6 * 4);
          local_2c0 = *(int *)(acStack_168 + lVar4 + 4);
          local_2b0 = (wchar_t *)CONCAT44(local_2b0._4_4_,(int)*pcVar1);
          local_2c8 = local_280;
          local_2d0 = local_288;
          local_2d8 = (wchar_t **)local_298;
          local_2e0 = (wchar_t **)0x7ff674198fd8;
          local_2e8 = L"cache packet handler";
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x12bc,
                           L"== CRASH == [%s], %s; invalid category, tid:0x%I64X, offerer:0x%I64X, accepter:0x%I64X, itemDataId:%d, itemLevel:%d, cacheId:%d, itemInstanceId:0x%I64X"
                          );
          local_2b0 = apwStack_160[lVar6 * 4 + 1];
          local_2c0 = (int)*(short *)(apwStack_160 + lVar6 * 4);
          local_2b8 = (int)*pcVar1;
          local_2c8 = (wchar_t *)CONCAT44(local_2c8._4_4_,*(undefined4 *)(acStack_168 + lVar4 + 4));
          local_2d0 = local_280;
          local_2d8 = (wchar_t **)local_288;
          local_2e0 = (wchar_t **)local_298;
          local_2e8 = L"HandleCacheGame_TradeItemReq";
          FUN_7ff674131110(L"CachePacketHandler.cpp",0x12bc,
                           L"== CRASH == [%s], %s; invalid category, tid:0x%I64X, offerer:0x%I64X, accepter:0x%I64X, itemDataId:%d, itemLevel:%d, cacheId:%d, itemInstanceId:0x%I64X"
                           ,L"cache packet handler");
          local_2e8 = (wchar_t *)CONCAT44(local_2e8._4_4_,0xa0);
          goto LAB_7ff6740e28e5;
        }
        acStack_168[lVar4 + 1] = '\x04';
      }
      lVar6 = (longlong)aiStack_40[3];
      local_170 = local_170 + 1;
      local_54 = aiStack_40[lVar6] + 1;
      sVar3 = asStack_48[lVar6] + -1;
      asStack_48[lVar6] = sVar3;
    }
    if ((aiStack_40[3] < 0) || (local_60[aiStack_40[aiStack_40[3]]] != 'C')) {
      FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
      FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
      FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
    }
    (**(code **)(local_68 + 0x38))(&local_68);
    aiStack_40[3] = aiStack_40[3] + -1;
    puVar5 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x288,L"CachePacketHandler.cpp",0x12c6);
    if (puVar5 == (undefined8 *)0x0) {
      local_2c8 = local_280;
      local_2d0 = local_288;
      local_2d8 = (wchar_t **)local_298;
      local_2e0 = (wchar_t **)0x7ff674198fd8;
      local_2e8 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x12c9,
                       L"[%s], %s; allocate trade context failed, tid:0x%I64X, offerer:0x%I64X, accepter:0x%I64X"
                      );
      local_2e8 = (wchar_t *)CONCAT44(local_2e8._4_4_,2);
LAB_7ff6740e28e5:
      FUN_7ff674134520(param_1,&DAT_7ff67418d0c4,0xd4,local_298);
    }
    else {
      *(undefined4 *)((longlong)puVar5 + 0xc) = 1;
      *(undefined4 *)(puVar5 + 1) = 10;
      puVar5[2] = 0;
      *puVar5 = &DAT_7ff67419f1c0;
      (*(code *)0x7ffddd1f9ee0)(puVar5 + 3);
      FUN_7ff674158576(puVar5 + 8,&local_298,0x230);
      lVar6 = DAT_7ff6742205a0;
      puVar5[0x4e] = 0;
      puVar5[0x4f] = 0;
      *(undefined2 *)(puVar5 + 0x50) = 0;
      cVar2 = FUN_7ff6741229c0(*(undefined8 *)(lVar6 + 0x8a0),local_288,local_280,puVar5);
      if (cVar2 == '\0') {
        local_2e8 = (wchar_t *)CONCAT44(local_2e8._4_4_,0xa1);
        FUN_7ff674134520(param_1,&DAT_7ff67418d0c4,0xd4,local_298);
        FUN_7ff674081210(puVar5,L"CachePacketHandler.cpp",0x12d3);
      }
      else {
        FUN_7ff674081210(puVar5,L"CachePacketHandler.cpp",0x12d7);
      }
    }
  }
  return 1;
}



// ===== sub_62930  HandleCacheGame_ChangeCharacterAppearanceReq  size=2124 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_ChangeCharacterAppearanceReq(longlong param_1,longlong param_2)

{
  char cVar1;
  short sVar2;
  short sVar3;
  longlong lVar4;
  int iVar5;
  longlong lVar6;
  undefined8 uVar7;
  undefined1 auStack_2b8 [32];
  wchar_t *local_298;
  wchar_t *local_290;
  longlong local_288;
  longlong local_280;
  longlong local_278;
  longlong local_270;
  int local_268;
  int local_260;
  int local_258;
  undefined4 local_248 [2];
  undefined8 local_240;
  undefined2 *local_238;
  longlong local_230;
  longlong local_228;
  longlong local_220 [3];
  longlong local_208;
  longlong local_200;
  longlong local_1f8;
  char local_1f0 [92];
  char local_194 [92];
  undefined *local_138;
  char *local_130;
  undefined4 local_128;
  int local_124;
  uint local_120;
  short asStack_118 [4];
  int aiStack_110 [6];
  undefined *local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined8 auStack_e0 [3];
  int aiStack_c8 [10];
  int aiStack_a0 [18];
  int local_58;
  ulonglong local_48;
  
  local_220[1] = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_2b8;
  local_290 = L"HandleCacheGame_ChangeCharacterAppearanceReq";
  local_298 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x12dd,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_208 = 0;
  local_200 = 0;
  local_1f8 = 0;
  FUN_7ff67415857c(local_1f0,0,0x5c);
  FUN_7ff67415857c(local_194,0,0x5c);
  lVar4 = 0;
  local_130 = "hqqqCc;";
  local_128 = 7;
  local_124 = 1;
  sVar3 = 2;
  local_120 = 2;
  local_138 = &DAT_7ff67419ea30;
  aiStack_110[3] = -1;
  local_290 = (wchar_t *)&local_1f8;
  local_298 = (wchar_t *)&local_200;
  sVar2 = FUN_7ff674132b50(param_2,&local_138,3,&local_208);
  if (sVar2 == 0) {
    local_290 = L"HandleCacheGame_ChangeCharacterAppearanceReq";
    local_298 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x12ea,L"[%s], %s; failed to decompose packet");
    sVar3 = 2;
  }
  else if ((local_200 < 1) || (local_1f8 < 1)) {
    local_278 = local_1f8;
    local_280 = local_200;
    local_288 = local_208;
    local_290 = L"HandleCacheGame_ChangeCharacterAppearanceReq";
    local_298 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x12f2,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X"
                    );
    sVar3 = 0xa3;
  }
  else {
    lVar4 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),local_1f8);
    if (lVar4 == 0) {
      if (param_2 == 0) {
        FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
        FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
        FUN_7ff67413c000("source\\PacketUtil.cpp",0xf1,&DAT_7ff674178378);
      }
      sVar2 = FUN_7ff67413a9a0(&local_138,
                               (longlong)*(short **)(param_2 + 8) + (ulonglong)local_120 + 2,
                               (ushort)(**(short **)(param_2 + 8) - 2) - local_120);
      if (sVar2 == 0x5c) {
        iVar5 = 0;
        do {
          sVar2 = FUN_7ff674132b50(param_2,&local_138,1,local_194 + iVar5);
          if (sVar2 == 0) {
            local_278 = local_1f8;
            local_280 = local_200;
            local_288 = local_208;
            local_290 = L"HandleCacheGame_ChangeCharacterAppearanceReq";
            local_298 = L"cache packet handler";
            FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1308,
                             L"[%s], %s; failed to decompose packet, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X"
                            );
            goto LAB_7ff6740e3097;
          }
          local_124 = aiStack_110[aiStack_110[3]] + 1;
          asStack_118[aiStack_110[3]] = asStack_118[aiStack_110[3]] + -1;
          iVar5 = iVar5 + 1;
        } while (iVar5 < 0x5c);
        if ((aiStack_110[3] < 0) || (local_130[aiStack_110[aiStack_110[3]]] != 'C')) {
          FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
          FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
          FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
        }
        (**(code **)(local_138 + 0x38))(&local_138);
        aiStack_110[3] = aiStack_110[3] + -1;
        local_248[0] = 0;
        cVar1 = CacheDB__ChangeCharacterAppearance(local_248,&local_208);
        if (cVar1 != '\0') {
          lVar4 = 0;
          iVar5 = 1;
          do {
            local_258 = (int)local_194[lVar4];
            local_268 = (int)local_1f0[lVar4];
            local_270 = CONCAT44(local_270._4_4_,iVar5);
            local_278 = local_1f8;
            local_280 = local_200;
            local_288 = local_208;
            local_290 = L"HandleCacheGame_ChangeCharacterAppearanceReq";
            local_298 = L"cache packet handler";
            local_260 = iVar5;
            FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x131a,
                             L"[%s], %s; appearance data, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, old-appearance%d:%d, new-appearance%d:%d"
                            );
            iVar5 = iVar5 + 1;
            lVar4 = lVar4 + 1;
          } while (lVar4 < 0x5c);
          local_238 = (undefined2 *)0x0;
          local_240 = 0;
          local_230 = 0;
          local_228 = 0;
          local_f8 = &DAT_7ff67417a430;
          local_f0 = 0;
          local_e8 = 0;
          FUN_7ff674096fd0(&local_f8,"hqqqCc;",0);
          local_f8 = &DAT_7ff67419e9b0;
          aiStack_c8[3] = -1;
          local_58 = -1;
          lVar4 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
          local_238 = (undefined2 *)(lVar4 + 0x20);
          *local_238 = 2;
          local_288 = local_1f8;
          local_290 = (wchar_t *)local_200;
          local_298 = (wchar_t *)local_208;
          local_230 = lVar4;
          local_228 = lVar4;
          sVar3 = FUN_7ff6741323c0(&local_240,&local_f8,4,0xd6);
          if (sVar3 == 0) {
LAB_7ff6740e2fa4:
            local_278 = local_1f8;
            local_280 = local_200;
            local_288 = local_208;
            local_290 = L"HandleCacheGame_ChangeCharacterAppearanceReq";
            local_298 = L"cache packet handler";
            FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1325,
                             L"[%s], %s; failed to compose change character appearance success packet, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X"
                            );
          }
          else {
            FUN_7ff67413a200(&local_f8,&local_240);
            lVar6 = 0;
            do {
              sVar3 = FUN_7ff6741323c0(&local_240,&local_f8,1,(int)local_1f0[lVar6]);
              if (sVar3 == 0) goto LAB_7ff6740e2fa4;
              if (local_58 < 0) {
                local_e8 = CONCAT44(aiStack_c8[aiStack_c8[3]] + 1,(undefined4)local_e8);
              }
              else {
                aiStack_a0[(longlong)local_58 * 8] = aiStack_c8[aiStack_c8[3]] + 1;
              }
              *(short *)auStack_e0[aiStack_c8[3]] = *(short *)auStack_e0[aiStack_c8[3]] + 1;
              lVar6 = lVar6 + 1;
            } while (lVar6 < 0x5c);
            FUN_7ff67413a4d0(&local_f8);
            FUN_7ff674143c80(lVar4,*(undefined8 *)(param_1 + 0x108),*(undefined8 *)(param_1 + 0x120)
                            );
            local_220[0] = lVar4;
            (*(code *)0x7ffddd12d780)(param_1 + 0x18);
            FUN_7ff6741349a0(param_1,local_220);
            (*(code *)0x7ffddd12d880)(param_1 + 0x18);
            local_278 = local_1f8;
            local_280 = local_200;
            local_288 = local_208;
            local_290 = L"HandleCacheGame_ChangeCharacterAppearanceReq";
            local_298 = L"cache packet handler";
            FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x1329,
                             L"[%s], %s; sent change character appearance success ack, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X"
                            );
          }
          FUN_7ff674132010(&local_240);
          uVar7 = 0x132d;
          goto LAB_7ff6740e3138;
        }
        local_270 = local_1f8;
        local_278 = local_200;
        local_280 = local_208;
        local_288 = CONCAT44(local_288._4_4_,local_248[0]);
        local_290 = L"HandleCacheGame_ChangeCharacterAppearanceReq";
        local_298 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1312,
                         L"[%s], %s; failed to change character appearance, dbRetValue:%d, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X"
                        );
        sVar3 = 3;
      }
      else {
        local_270 = CONCAT44(local_270._4_4_,0x5c);
        local_278 = local_1f8;
        local_280 = local_200;
        local_288 = local_208;
        local_290 = L"HandleCacheGame_ChangeCharacterAppearanceReq";
        local_298 = L"cache packet handler";
        local_268 = (int)sVar2;
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1301,
                         L"[%s], %s; invalid appearance data count, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, system-appearanceDataCount:%d, request-appearanceDataCount:%d"
                        );
        sVar3 = 0xa5;
      }
    }
    else {
      local_278 = local_1f8;
      local_280 = local_200;
      local_288 = local_208;
      local_290 = L"HandleCacheGame_ChangeCharacterAppearanceReq";
      local_298 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x12f9,
                       L"[%s], %s; character already loaded, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X"
                      );
      sVar3 = 0xa4;
    }
  }
LAB_7ff6740e3097:
  local_288 = CONCAT44(local_288._4_4_,(int)sVar3);
  local_290 = (wchar_t *)local_1f8;
  local_298 = (wchar_t *)local_200;
  FUN_7ff674134520(param_1,"hqqqE",0xd7,local_208);
  local_270 = CONCAT44(local_270._4_4_,(int)sVar3);
  local_278 = local_1f8;
  local_280 = local_200;
  local_288 = local_208;
  local_290 = L"HandleCacheGame_ChangeCharacterAppearanceReq";
  local_298 = L"cache packet handler";
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x1332,
                   L"[%s], %s; sent change character appearance failure ack, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, failReason:%d"
                  );
  if (lVar4 != 0) {
    FUN_7ff674081210(lVar4,L"CachePacketHandler.cpp",0x1335);
  }
  uVar7 = 0x1337;
LAB_7ff6740e3138:
  local_290 = L"HandleCacheGame_ChangeCharacterAppearanceReq";
  local_298 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",uVar7,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_63180  HandleCacheGame_ChangeCharacterSexReq  size=1949 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_ChangeCharacterSexReq(longlong param_1,longlong param_2)

{
  char cVar1;
  short sVar2;
  int iVar3;
  longlong lVar4;
  longlong lVar5;
  undefined1 auStack_2b8 [32];
  wchar_t *local_298;
  wchar_t *local_290;
  char *local_288;
  undefined8 local_280;
  undefined8 local_278;
  int local_270;
  int local_268;
  int local_260;
  int local_258;
  int local_250;
  short local_248 [4];
  undefined8 local_240;
  undefined2 *local_238;
  longlong local_230;
  longlong local_228;
  longlong local_220 [2];
  undefined *local_210;
  char *local_208;
  undefined4 local_200;
  int local_1fc;
  uint local_1f8;
  short asStack_1f0 [4];
  int aiStack_1e8 [4];
  undefined *local_1d8;
  char *local_1d0;
  undefined8 local_1c8;
  undefined8 local_1c0;
  char local_1b8;
  char local_1b7 [92];
  char local_15b;
  char local_15a [98];
  undefined *local_f8;
  char *local_f0;
  undefined8 local_e8;
  undefined8 auStack_e0 [3];
  int aiStack_c8 [10];
  int aiStack_a0 [18];
  int local_58;
  ulonglong local_48;
  
  local_220[1] = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_2b8;
  local_290 = L"HandleCacheGame_ChangeCharacterSexReq";
  local_298 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x133d,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_248[0] = 1;
  local_1d8 = &DAT_7ff67419ed58;
  local_1d0 = (char *)0x0;
  local_1c8 = 0;
  local_1c0 = 0;
  local_1b8 = '\0';
  local_15b = '\0';
  FUN_7ff67415857c(local_1b7,0,0x5c);
  FUN_7ff67415857c(local_15a,0,0x5c);
  local_208 = "hqqqcCc;";
  local_200 = 8;
  local_1fc = 1;
  local_1f8 = 2;
  local_210 = &DAT_7ff67419ea30;
  aiStack_1e8[3] = -1;
  local_290 = (wchar_t *)&local_1c0;
  local_298 = (wchar_t *)&local_1c8;
  local_288 = &local_1b8;
  sVar2 = FUN_7ff674132b50(param_2,local_220 + 2,4,&local_1d0);
  if (sVar2 == 0) {
    local_290 = L"HandleCacheGame_ChangeCharacterSexReq";
    local_298 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x134b,L"[%s], %s; failed to decompose packet");
    local_248[0] = 2;
  }
  else {
    if (param_2 == 0) {
      FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
      FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
      FUN_7ff67413c000("source\\PacketUtil.cpp",0xf1,&DAT_7ff674178378);
    }
    sVar2 = FUN_7ff67413a9a0(local_220 + 2,
                             (longlong)*(short **)(param_2 + 8) + (ulonglong)local_1f8 + 2,
                             (ushort)(**(short **)(param_2 + 8) - 2) - local_1f8);
    if (sVar2 == 0x5c) {
      iVar3 = 0;
      do {
        sVar2 = FUN_7ff674132b50(param_2,local_220 + 2,1,local_1b7 + iVar3);
        if (sVar2 == 0) {
          local_270 = (int)local_1b8;
          local_278 = local_1c0;
          local_280 = local_1c8;
          local_288 = local_1d0;
          local_290 = L"HandleCacheGame_ChangeCharacterSexReq";
          local_298 = L"cache packet handler";
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x135a,
                           L"[%s], %s; failed to decompose packet, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newSex:%d"
                          );
          local_248[0] = 2;
          goto LAB_7ff6740e3840;
        }
        local_1fc = aiStack_1e8[aiStack_1e8[3]] + 1;
        asStack_1f0[aiStack_1e8[3]] = asStack_1f0[aiStack_1e8[3]] + -1;
        iVar3 = iVar3 + 1;
      } while (iVar3 < 0x5c);
      if ((aiStack_1e8[3] < 0) || (local_208[aiStack_1e8[aiStack_1e8[3]]] != 'C')) {
        FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
        FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
        FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
      }
      (**(code **)(local_210 + 0x38))(local_220 + 2);
      aiStack_1e8[3] = aiStack_1e8[3] + -1;
      local_270 = (int)local_1b8;
      local_278 = local_1c0;
      local_280 = local_1c8;
      local_288 = local_1d0;
      local_290 = L"HandleCacheGame_ChangeCharacterSexReq";
      local_298 = L"cache packet handler";
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1362,
                       L"[%s], %s; decomposed packet, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newSex:%d"
                      );
      cVar1 = (**(code **)(local_1d8 + 8))(&local_1d8,local_248);
      if ((cVar1 != '\0') &&
         (cVar1 = (**(code **)(local_1d8 + 0x10))(&local_1d8,local_248), cVar1 != '\0')) {
        lVar4 = 0;
        iVar3 = 1;
        do {
          local_250 = (int)local_1b7[lVar4];
          local_260 = (int)local_15a[lVar4];
          local_270 = (int)local_1b8;
          local_278 = local_1c0;
          local_280 = local_1c8;
          local_288 = local_1d0;
          local_290 = L"HandleCacheGame_ChangeCharacterSexReq";
          local_298 = L"cache packet handler";
          local_268 = iVar3;
          local_258 = iVar3;
          FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x136b,
                           L"[%s], %s; appearance data, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newSex:%d, old-appearance%d:%d, new-appearance%d:%d"
                          );
          iVar3 = iVar3 + 1;
          lVar4 = lVar4 + 1;
        } while (lVar4 < 0x5c);
        local_238 = (undefined2 *)0x0;
        local_240 = 0;
        local_230 = 0;
        local_228 = 0;
        local_f0 = "hqqqcCc;";
        local_e8 = 8;
        local_f8 = &DAT_7ff67419e9b0;
        aiStack_c8[3] = -1;
        local_58 = -1;
        lVar4 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
        local_238 = (undefined2 *)(lVar4 + 0x20);
        *local_238 = 2;
        local_280 = CONCAT44(local_280._4_4_,(int)local_15b);
        local_288 = (char *)local_1c0;
        local_290 = (wchar_t *)local_1c8;
        local_298 = (wchar_t *)local_1d0;
        local_230 = lVar4;
        local_228 = lVar4;
        sVar2 = FUN_7ff6741323c0(&local_240,&local_f8,5,0xd9);
        if (sVar2 != 0) {
          FUN_7ff67413a200(&local_f8,&local_240);
          lVar5 = 0;
          while (sVar2 = FUN_7ff6741323c0(&local_240,&local_f8,1,(int)local_15a[lVar5]), sVar2 != 0)
          {
            if (local_58 < 0) {
              local_e8 = CONCAT44(aiStack_c8[aiStack_c8[3]] + 1,(undefined4)local_e8);
            }
            else {
              aiStack_a0[(longlong)local_58 * 8] = aiStack_c8[aiStack_c8[3]] + 1;
            }
            *(short *)auStack_e0[aiStack_c8[3]] = *(short *)auStack_e0[aiStack_c8[3]] + 1;
            lVar5 = lVar5 + 1;
            if (0x5b < lVar5) {
              FUN_7ff67413a4d0(&local_f8);
              FUN_7ff674143c80(lVar4,*(undefined8 *)(param_1 + 0x108),
                               *(undefined8 *)(param_1 + 0x120));
              local_220[0] = lVar4;
              (*(code *)0x7ffddd12d780)(param_1 + 0x18);
              FUN_7ff6741349a0(param_1,local_220);
              (*(code *)0x7ffddd12d880)(param_1 + 0x18);
              local_270 = (int)local_1b8;
              local_278 = local_1c0;
              local_280 = local_1c8;
              local_288 = local_1d0;
              local_290 = L"HandleCacheGame_ChangeCharacterSexReq";
              local_298 = L"cache packet handler";
              FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x137c,
                               L"[%s], %s; sent change character sex success ack, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newSex:%d"
                              );
              FUN_7ff674132010(&local_240);
              local_290 = L"HandleCacheGame_ChangeCharacterSexReq";
              local_298 = L"cache packet handler";
              FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x137f,L"[%s], %s; <END PACKET HANDLER>")
              ;
              return 1;
            }
          }
        }
        local_270 = (int)local_1b8;
        local_278 = local_1c0;
        local_280 = local_1c8;
        local_288 = local_1d0;
        local_290 = L"HandleCacheGame_ChangeCharacterSexReq";
        local_298 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1376,
                         L"[%s], %s; failed to compose change character sex success packet, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newSex:%d"
                        );
        local_248[0] = 2;
        FUN_7ff674132010(&local_240);
      }
    }
    else {
      local_270 = (int)local_1b8;
      local_268 = 0x5c;
      local_278 = local_1c0;
      local_280 = local_1c8;
      local_288 = local_1d0;
      local_290 = L"HandleCacheGame_ChangeCharacterSexReq";
      local_298 = L"cache packet handler";
      local_260 = (int)sVar2;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1353,
                       L"[%s], %s; invalid appearance data count, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newSex:%d, system-appearanceDataCount:%d, request-appearanceDataCount:%d"
                      );
      local_248[0] = 0xa6;
    }
  }
LAB_7ff6740e3840:
  local_288 = (char *)CONCAT44(local_288._4_4_,(int)local_248[0]);
  local_290 = (wchar_t *)local_1c0;
  local_298 = (wchar_t *)local_1c8;
  FUN_7ff674134520(param_1,"hqqqE",0xda,local_1d0);
  local_268 = (int)local_248[0];
  local_270 = (int)local_1b8;
  local_278 = local_1c0;
  local_280 = local_1c8;
  local_288 = local_1d0;
  local_290 = L"HandleCacheGame_ChangeCharacterSexReq";
  local_298 = L"cache packet handler";
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x1384,
                   L"[%s], %s; sent change character sex failure ack, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newSex:%d, failReason:%d"
                  );
  local_290 = L"HandleCacheGame_ChangeCharacterSexReq";
  local_298 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1386,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_63920  HandleCacheGame_ChangeCharacterRaceReq  size=2006 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_ChangeCharacterRaceReq(longlong param_1,longlong param_2)

{
  char cVar1;
  short sVar2;
  int iVar3;
  longlong lVar4;
  longlong lVar5;
  undefined1 auStack_2c8 [32];
  char **local_2a8;
  wchar_t *local_2a0;
  char *local_298;
  char *local_290;
  undefined8 local_288;
  int local_280;
  int local_278;
  int local_270;
  int local_268;
  int local_260;
  int local_258;
  short local_248 [4];
  undefined8 local_240;
  undefined2 *local_238;
  longlong local_230;
  longlong local_228;
  longlong local_220 [2];
  undefined *local_210;
  char *local_208;
  undefined4 local_200;
  int local_1fc;
  uint local_1f8;
  short asStack_1f0 [4];
  int aiStack_1e8 [4];
  undefined *local_1d8;
  char *local_1d0;
  char *local_1c8;
  undefined8 local_1c0;
  char local_1b8;
  char local_1b7;
  char local_1b6 [92];
  char local_15a;
  char local_159;
  char local_158 [96];
  undefined *local_f8;
  char *local_f0;
  undefined8 local_e8;
  undefined8 auStack_e0 [3];
  int aiStack_c8 [10];
  int aiStack_a0 [18];
  int local_58;
  ulonglong local_48;
  
  local_220[1] = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_2c8;
  local_2a0 = L"HandleCacheGame_ChangeCharacterRaceReq";
  local_2a8 = (char **)0x7ff674187eb8;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x138c,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_248[0] = 1;
  local_1d8 = &DAT_7ff67419ed70;
  local_1d0 = (char *)0x0;
  local_1c8 = (char *)0x0;
  local_1c0 = 0;
  local_1b8 = '\0';
  local_15a = '\0';
  FUN_7ff67415857c(local_1b6,0,0x5c);
  FUN_7ff67415857c(local_158,0,0x5c);
  local_208 = "hqqqccCc;";
  local_200 = 9;
  local_1fc = 1;
  local_1f8 = 2;
  local_210 = &DAT_7ff67419ea30;
  aiStack_1e8[3] = -1;
  local_290 = &local_1b7;
  local_298 = &local_1b8;
  local_2a0 = (wchar_t *)&local_1c0;
  local_2a8 = &local_1c8;
  sVar2 = FUN_7ff674132b50(param_2,local_220 + 2,5,&local_1d0);
  if (sVar2 == 0) {
    local_2a0 = L"HandleCacheGame_ChangeCharacterRaceReq";
    local_2a8 = (char **)0x7ff674187eb8;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x139b,L"[%s], %s; failed to decompose packet");
    local_248[0] = 2;
  }
  else {
    if (param_2 == 0) {
      FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
      FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
      FUN_7ff67413c000("source\\PacketUtil.cpp",0xf1,&DAT_7ff674178378);
    }
    sVar2 = FUN_7ff67413a9a0(local_220 + 2,
                             (longlong)*(short **)(param_2 + 8) + (ulonglong)local_1f8 + 2,
                             (ushort)(**(short **)(param_2 + 8) - 2) - local_1f8);
    if (sVar2 == 0x5c) {
      iVar3 = 0;
      do {
        sVar2 = FUN_7ff674132b50(param_2,local_220 + 2,1,local_1b6 + iVar3);
        if (sVar2 == 0) {
          local_278 = (int)local_1b7;
          local_280 = (int)local_1b8;
          local_288 = local_1c0;
          local_290 = local_1c8;
          local_298 = local_1d0;
          local_2a0 = L"HandleCacheGame_ChangeCharacterRaceReq";
          local_2a8 = (char **)0x7ff674187eb8;
          FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x13aa,
                           L"[%s], %s; failed to decompose packet, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newRace:%d, newSex:%d"
                          );
          local_248[0] = 2;
          goto LAB_7ff6740e4013;
        }
        local_1fc = aiStack_1e8[aiStack_1e8[3]] + 1;
        asStack_1f0[aiStack_1e8[3]] = asStack_1f0[aiStack_1e8[3]] + -1;
        iVar3 = iVar3 + 1;
      } while (iVar3 < 0x5c);
      if ((aiStack_1e8[3] < 0) || (local_208[aiStack_1e8[aiStack_1e8[3]]] != 'C')) {
        FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
        FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
        FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
      }
      (**(code **)(local_210 + 0x38))(local_220 + 2);
      aiStack_1e8[3] = aiStack_1e8[3] + -1;
      local_278 = (int)local_1b7;
      local_280 = (int)local_1b8;
      local_288 = local_1c0;
      local_290 = local_1c8;
      local_298 = local_1d0;
      local_2a0 = L"HandleCacheGame_ChangeCharacterRaceReq";
      local_2a8 = (char **)0x7ff674187eb8;
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x13b2,
                       L"[%s], %s; decomposed packet, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newRace:%d, newSex:%d"
                      );
      cVar1 = (**(code **)(local_1d8 + 8))(&local_1d8,local_248);
      if ((cVar1 != '\0') &&
         (cVar1 = (**(code **)(local_1d8 + 0x10))(&local_1d8,local_248), cVar1 != '\0')) {
        lVar4 = 0;
        iVar3 = 1;
        do {
          local_258 = (int)local_1b6[lVar4];
          local_268 = (int)local_158[lVar4];
          local_278 = (int)local_1b7;
          local_280 = (int)local_1b8;
          local_288 = local_1c0;
          local_290 = local_1c8;
          local_298 = local_1d0;
          local_2a0 = L"HandleCacheGame_ChangeCharacterRaceReq";
          local_2a8 = (char **)0x7ff674187eb8;
          local_270 = iVar3;
          local_260 = iVar3;
          FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x13bb,
                           L"[%s], %s; appearance data, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newRace:%d, newSex:%d, old-appearance%d:%d, new-appearance%d:%d"
                          );
          iVar3 = iVar3 + 1;
          lVar4 = lVar4 + 1;
        } while (lVar4 < 0x5c);
        local_238 = (undefined2 *)0x0;
        local_240 = 0;
        local_230 = 0;
        local_228 = 0;
        local_f0 = "hqqqccCc;";
        local_e8 = 9;
        local_f8 = &DAT_7ff67419e9b0;
        aiStack_c8[3] = -1;
        local_58 = -1;
        lVar4 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
        local_238 = (undefined2 *)(lVar4 + 0x20);
        *local_238 = 2;
        local_288 = CONCAT44(local_288._4_4_,(int)local_159);
        local_290 = (char *)CONCAT44(local_290._4_4_,(int)local_15a);
        local_298 = (char *)local_1c0;
        local_2a0 = (wchar_t *)local_1c8;
        local_2a8 = (char **)local_1d0;
        local_230 = lVar4;
        local_228 = lVar4;
        sVar2 = FUN_7ff6741323c0(&local_240,&local_f8,6,0xdc);
        if (sVar2 != 0) {
          FUN_7ff67413a200(&local_f8,&local_240);
          lVar5 = 0;
          while (sVar2 = FUN_7ff6741323c0(&local_240,&local_f8,1,(int)local_158[lVar5]), sVar2 != 0)
          {
            if (local_58 < 0) {
              local_e8 = CONCAT44(aiStack_c8[aiStack_c8[3]] + 1,(undefined4)local_e8);
            }
            else {
              aiStack_a0[(longlong)local_58 * 8] = aiStack_c8[aiStack_c8[3]] + 1;
            }
            *(short *)auStack_e0[aiStack_c8[3]] = *(short *)auStack_e0[aiStack_c8[3]] + 1;
            lVar5 = lVar5 + 1;
            if (0x5b < lVar5) {
              FUN_7ff67413a4d0(&local_f8);
              FUN_7ff674143c80(lVar4,*(undefined8 *)(param_1 + 0x108),
                               *(undefined8 *)(param_1 + 0x120));
              local_220[0] = lVar4;
              (*(code *)0x7ffddd12d780)(param_1 + 0x18);
              FUN_7ff6741349a0(param_1,local_220);
              (*(code *)0x7ffddd12d880)(param_1 + 0x18);
              local_278 = (int)local_1b7;
              local_280 = (int)local_1b8;
              local_288 = local_1c0;
              local_290 = local_1c8;
              local_298 = local_1d0;
              local_2a0 = L"HandleCacheGame_ChangeCharacterRaceReq";
              local_2a8 = (char **)0x7ff674187eb8;
              FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x13cc,
                               L"[%s], %s; sent change character race success ack, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newRace:%d, newSex:%d"
                              );
              FUN_7ff674132010(&local_240);
              local_2a0 = L"HandleCacheGame_ChangeCharacterRaceReq";
              local_2a8 = (char **)0x7ff674187eb8;
              FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x13cf,L"[%s], %s; <END PACKET HANDLER>")
              ;
              return 1;
            }
          }
        }
        local_278 = (int)local_1b7;
        local_280 = (int)local_1b8;
        local_288 = local_1c0;
        local_290 = local_1c8;
        local_298 = local_1d0;
        local_2a0 = L"HandleCacheGame_ChangeCharacterRaceReq";
        local_2a8 = (char **)0x7ff674187eb8;
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x13c6,
                         L"[%s], %s; failed to compose change character race success packet, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newRace:%d, newSex:%d"
                        );
        local_248[0] = 2;
        FUN_7ff674132010(&local_240);
      }
    }
    else {
      local_278 = (int)local_1b7;
      local_280 = (int)local_1b8;
      local_270 = 0x5c;
      local_288 = local_1c0;
      local_290 = local_1c8;
      local_298 = local_1d0;
      local_2a0 = L"HandleCacheGame_ChangeCharacterRaceReq";
      local_2a8 = (char **)0x7ff674187eb8;
      local_268 = (int)sVar2;
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x13a3,
                       L"[%s], %s; invalid appearance data count, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newRace:%d, newSex:%d, system-appearanceDataCount:%d, request-appearanceDataCount:%d"
                      );
      local_248[0] = 0xa9;
    }
  }
LAB_7ff6740e4013:
  local_298 = (char *)CONCAT44(local_298._4_4_,(int)local_248[0]);
  local_2a0 = (wchar_t *)local_1c0;
  local_2a8 = (char **)local_1c8;
  FUN_7ff674134520(param_1,"hqqqE",0xdd,local_1d0);
  local_270 = (int)local_248[0];
  local_278 = (int)local_1b7;
  local_280 = (int)local_1b8;
  local_288 = local_1c0;
  local_290 = local_1c8;
  local_298 = local_1d0;
  local_2a0 = L"HandleCacheGame_ChangeCharacterRaceReq";
  local_2a8 = (char **)0x7ff674187eb8;
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x13d4,
                   L"[%s], %s; sent change character race failure ack, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newRace:%d, newSex:%d, failReason:%d"
                  );
  local_2a0 = L"HandleCacheGame_ChangeCharacterRaceReq";
  local_2a8 = (char **)0x7ff674187eb8;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x13d6,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_645C0  HandleCacheGame_LoadRaidDungeonListReq  size=820 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_LoadRaidDungeonListReq(undefined8 param_1)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined1 auStack_1a8 [32];
  wchar_t *local_188;
  wchar_t *local_180;
  longlong local_178;
  short local_168 [4];
  undefined *local_160;
  longlong *local_158;
  longlong *local_150;
  undefined8 local_148;
  undefined8 local_138;
  undefined4 local_128 [2];
  undefined **local_120;
  short *local_118;
  undefined8 local_110;
  undefined8 local_108;
  undefined *local_100;
  undefined2 local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined *local_e0;
  undefined8 local_d8;
  undefined8 local_d0;
  undefined8 auStack_c8 [3];
  int aiStack_b0 [10];
  int aiStack_88 [18];
  int local_40;
  ulonglong local_38;
  
  local_138 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_1a8;
  local_180 = L"HandleCacheGame_LoadRaidDungeonListReq";
  local_188 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x141b,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_168[0] = 1;
  local_160 = &DAT_7ff6741c3b70;
  local_158 = (longlong *)0x0;
  local_150 = (longlong *)0x0;
  local_148 = 0;
  cVar1 = FUN_7ff67412fda0(&local_160,local_168);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_160 + 0x10))(&local_160,local_168);
    if (cVar1 != '\0') {
      local_118 = (short *)0x0;
      local_120 = (undefined **)0x0;
      local_110 = 0;
      local_108 = 0;
      local_100 = &DAT_7ff6741df6a8;
      local_f0 = 0;
      local_e8 = 0;
      local_d8 = 0;
      local_d0 = 0;
      local_e0 = &DAT_7ff67419e9b0;
      aiStack_b0[3] = -1;
      local_40 = -1;
      local_128[0] = 0;
      local_f8 = 0xfc;
      FUN_7ff674096fd0(&local_e0,"hiCqiccq;",2);
      local_120 = &local_100;
      FUN_7ff674132240(&local_120,&local_e0);
      if ((local_118 == (short *)0x0) || ((ushort)(4000U - *local_118) < 2)) {
        FUN_7ff674132240(&local_120,&local_e0);
      }
      FUN_7ff67413a200(&local_e0,&local_120);
      plVar2 = local_150;
      for (plVar3 = local_158; plVar3 != plVar2; plVar3 = plVar3 + 1) {
        if (*plVar3 != 0) {
          cVar1 = FUN_7ff6740fe490(*plVar3,local_128);
          if (cVar1 == '\0') {
            local_180 = L"HandleCacheGame_LoadRaidDungeonListReq";
            local_188 = L"cache packet handler";
            FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x142b,
                             L"[%s], %s; failed to compose HandleCacheGame_LoadRaidDungeonListReq ok packet"
                            );
            local_168[0] = 2;
            FUN_7ff674132010(&local_120);
            goto LAB_7ff6740e484e;
          }
          if (local_40 < 0) {
            local_d0 = CONCAT44(aiStack_b0[aiStack_b0[3]] + 1,(undefined4)local_d0);
          }
          else {
            aiStack_88[(longlong)local_40 * 8] = aiStack_b0[aiStack_b0[3]] + 1;
          }
          *(short *)auStack_c8[aiStack_b0[3]] = *(short *)auStack_c8[aiStack_b0[3]] + 1;
          plVar2 = local_150;
        }
      }
      FUN_7ff67413a4d0(&local_e0);
      if (local_120 != (undefined **)0x0) {
        (**(code **)(*local_120 + 8))(local_120,local_118);
      }
      FUN_7ff674134550(param_1,&local_120);
      local_178 = (longlong)local_150 - (longlong)local_158 >> 3;
      local_180 = L"HandleCacheGame_LoadRaidDungeonListReq";
      local_188 = L"cache packet handler";
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x1433,
                       L"[%s], %s; sent HandleCacheGame_LoadRaidDungeonListReq success ack, RaidDungeonCount:%d"
                      );
      FUN_7ff674132010(&local_120);
      goto LAB_7ff6740e4899;
    }
  }
LAB_7ff6740e484e:
  FUN_7ff674134520(param_1,&DAT_7ff6741884c8,0xfd,(int)local_168[0]);
  local_178 = CONCAT44(local_178._4_4_,(int)local_168[0]);
  local_180 = L"HandleCacheGame_LoadRaidDungeonListReq";
  local_188 = L"cache packet handler";
  FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x143a,
                   L"[%s], %s; sent HandleCacheGame_LoadRaidDungeonListReq failure ack, failReason:%d"
                  );
LAB_7ff6740e4899:
  local_180 = L"HandleCacheGame_LoadRaidDungeonListReq";
  local_188 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x143d,L"[%s], %s; <END PACKET HANDLER>");
  FUN_7ff6740fe360(&local_160);
  return 1;
}



// ===== sub_64900  HandleCacheGame_BindRaidDungeonReq  size=539 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_BindRaidDungeonReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_a8 [32];
  wchar_t *local_88;
  wchar_t *local_80;
  undefined8 local_78;
  short local_68 [2];
  undefined2 local_64 [2];
  undefined8 local_60;
  undefined8 local_58;
  undefined *local_50;
  longlong local_48 [4];
  
  local_58 = 0xfffffffffffffffe;
  local_48[3] = DAT_7ff674217020 ^ (ulonglong)auStack_a8;
  local_80 = L"HandleCacheGame_BindRaidDungeonReq";
  local_88 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1445,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_64[0] = 0;
  local_60 = 0;
  local_68[0] = 1;
  local_50 = &DAT_7ff6741c3b88;
  local_48[1] = 0;
  local_48[2] = 0;
  local_48[0] = 0x100000000;
  local_80 = (wchar_t *)(local_48 + 1);
  local_88 = (wchar_t *)local_48;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff67419b398,local_64,&local_60);
  if (sVar2 == 0) {
    local_80 = L"HandleCacheGame_BindRaidDungeonReq";
    local_88 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x144e,L"[%s], %s; failed to decompose packet");
  }
  else {
    cVar1 = (**(code **)(local_50 + 8))(&local_50,local_68);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_50 + 0x10))(&local_50,local_68);
      if (cVar1 != '\0') {
        local_88 = (wchar_t *)local_48[2];
        FUN_7ff674134520(param_1,&DAT_7ff674179fdc,0xff,local_60);
        local_78 = local_60;
        local_80 = L"HandleCacheGame_BindRaidDungeonReq";
        local_88 = L"cache packet handler";
        FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x1459,
                         L"[%s], %s; sent bind raid dungeon success ack, tid:0x%I64x");
        goto LAB_7ff6740e4ace;
      }
    }
    FUN_7ff674134520(param_1,&DAT_7ff6741884c8,0x100,(int)local_68[0]);
    local_78 = CONCAT44(local_78._4_4_,(int)local_68[0]);
    local_80 = L"HandleCacheGame_BindRaidDungeonReq";
    local_88 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1460,
                     L"[%s], %s; sent bind raid dungeon failure ack, failReason:%d");
  }
LAB_7ff6740e4ace:
  local_80 = L"HandleCacheGame_BindRaidDungeonReq";
  local_88 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1463,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_64B20  HandleCacheGame_UpdateRaidDungeonReq  size=536 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_UpdateRaidDungeonReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_a8 [32];
  wchar_t *local_88;
  wchar_t *local_80;
  undefined8 *local_78;
  short local_68 [2];
  undefined2 local_64 [2];
  undefined8 *local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined *local_48;
  undefined8 local_40;
  undefined8 local_38;
  ulonglong local_30;
  
  local_50 = 0xfffffffffffffffe;
  local_30 = DAT_7ff674217020 ^ (ulonglong)auStack_a8;
  local_80 = L"HandleCacheGame_UpdateRaidDungeonReq";
  local_88 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x146a,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_64[0] = 0;
  local_60 = (undefined8 *)0x0;
  local_68[0] = 1;
  local_58 = 0;
  local_48 = &DAT_7ff6741c3ba0;
  local_40 = 0;
  local_38 = 0;
  local_78 = &local_58;
  local_80 = (wchar_t *)&local_38;
  local_88 = (wchar_t *)&local_40;
  sVar2 = FUN_7ff674132ab0(param_2,"hqicq",local_64,&local_60);
  if (sVar2 == 0) {
    local_80 = L"HandleCacheGame_UpdateRaidDungeonReq";
    local_88 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1474,L"[%s], %s; failed to decompose packet");
  }
  else {
    cVar1 = (**(code **)(local_48 + 8))(&local_48,local_68);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_48 + 0x10))(&local_48,local_68);
      if (cVar1 != '\0') {
        local_80 = (wchar_t *)local_40;
        local_88 = (wchar_t *)CONCAT44(local_88._4_4_,(int)(char)local_38);
        FUN_7ff674134520(param_1,"hqcqq",0x102,local_60);
        local_78 = local_60;
        local_80 = L"HandleCacheGame_UpdateRaidDungeonReq";
        local_88 = L"cache packet handler";
        FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x147f,
                         L"[%s], %s; sent update raid dungeon success ack, tid:0x%I64x");
        goto LAB_7ff6740e4ce7;
      }
    }
    FUN_7ff674134520(param_1,&DAT_7ff6741884c8,0x103,(int)local_68[0]);
    local_78 = (undefined8 *)CONCAT44(local_78._4_4_,(int)local_68[0]);
    local_80 = L"HandleCacheGame_UpdateRaidDungeonReq";
    local_88 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1486,
                     L"[%s], %s; sent update raid dungeon failure ack, failReason:%d");
  }
LAB_7ff6740e4ce7:
  local_80 = L"HandleCacheGame_UpdateRaidDungeonReq";
  local_88 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1489,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_64D40  HandleCacheGame_RecoverUncompletedWeaponAppearanceChangeReq  size=597 =====

undefined8
HandleCacheGame_RecoverUncompletedWeaponAppearanceChangeReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [4];
  undefined2 local_res20 [4];
  undefined8 *puVar3;
  undefined4 uVar4;
  undefined8 local_48;
  undefined8 local_40;
  undefined *local_38;
  undefined8 local_30;
  
  local_40 = 0xfffffffffffffffe;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1490,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",
                   L"HandleCacheGame_RecoverUncompletedWeaponAppearanceChangeReq");
  local_res20[0] = 0;
  local_48 = 0;
  local_res18[0] = 1;
  local_38 = &DAT_7ff6741c3c00;
  local_30 = 0;
  puVar3 = &local_30;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff674179fdc,local_res20,&local_48,puVar3);
  uVar4 = (undefined4)((ulonglong)puVar3 >> 0x20);
  if (sVar2 == 0) {
    uVar4 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1499,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",
                     L"HandleCacheGame_RecoverUncompletedWeaponAppearanceChangeReq");
    local_res18[0] = 2;
  }
  else {
    cVar1 = (**(code **)(local_38 + 8))(&local_38,local_res18);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_38 + 0x10))(&local_38,local_res18), cVar1 != '\0')) {
      FUN_7ff674134520(param_1,&DAT_7ff67418cf68,0x108,local_48);
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x14a2,
                       L"[%s], %s; sent recover uncompleted weapon appearance change success ack, tid:0x%I64x, pcId:0x%I64X"
                       ,L"cache packet handler",
                       L"HandleCacheGame_RecoverUncompletedWeaponAppearanceChangeReq",local_48,
                       local_30);
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x14a4,L"[%s], %s; <END PACKET HANDLER>",
                       L"cache packet handler",
                       L"HandleCacheGame_RecoverUncompletedWeaponAppearanceChangeReq");
      return 1;
    }
  }
  FUN_7ff674134520(param_1,&DAT_7ff67418d0c4,0x109,local_48,CONCAT44(uVar4,(int)local_res18[0]));
  FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x14a9,
                   L"[%s], %s; sent recover uncompleted weapon appearance change failure ack, tid:0x%I64x, pcId:0x%I64X, failReason:%d"
                   ,L"cache packet handler",
                   L"HandleCacheGame_RecoverUncompletedWeaponAppearanceChangeReq",local_48,local_30,
                   (int)local_res18[0]);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x14ab,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",
                   L"HandleCacheGame_RecoverUncompletedWeaponAppearanceChangeReq");
  return 1;
}



// ===== sub_64FA0  HandleCacheGame_ChangeWeaponAppearanceReq  size=1259 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_ChangeWeaponAppearanceReq(longlong param_1,undefined8 param_2)

{
  short *psVar1;
  undefined8 *puVar2;
  char cVar3;
  short sVar4;
  undefined8 *puVar5;
  int iVar6;
  undefined8 uVar7;
  int iVar8;
  undefined1 auStack_248 [32];
  wchar_t *local_228;
  wchar_t *local_220;
  undefined8 local_218;
  undefined8 local_210;
  undefined8 local_208;
  char local_1f8 [4];
  short local_1f4 [2];
  undefined *local_1f0;
  undefined4 local_1e8;
  undefined8 *local_1e0;
  undefined8 local_1d8;
  undefined8 local_1d0;
  longlong local_1c8;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined *local_1a8;
  undefined8 local_1a0;
  undefined4 local_198;
  longlong local_190;
  undefined4 local_188;
  undefined *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined4 local_168;
  undefined4 local_14c;
  undefined2 local_148;
  undefined4 local_144;
  undefined1 local_138 [8];
  longlong *local_130;
  undefined8 local_128;
  undefined1 local_f0 [168];
  ulonglong local_48;
  
  local_1b8 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_248;
  local_220 = L"HandleCacheGame_ChangeWeaponAppearanceReq";
  local_228 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x14b1,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_1f8[0] = '\0';
  puVar5 = *(undefined8 **)(param_1 + 0xf0);
  if (puVar5 == (undefined8 *)0x0) {
    local_178 = 0;
    local_170 = 0;
    local_168 = 0;
    local_180 = &DAT_7ff67419ea30;
    local_14c = 0xffffffff;
    local_1a0 = 0;
    local_198 = 0;
    local_190 = 0;
    local_188 = 0;
    local_1a8 = &DAT_7ff6741df6c0;
    local_148 = 0;
    local_144 = 0;
    puVar5 = (undefined8 *)FUN_7ff674134750(param_1,&local_1a8);
    local_1a8 = &DAT_7ff6741f2320;
    if (local_190 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))
                (DAT_7ff67421fd50,local_190,L"source\\PacketUtil.cpp",0x12e);
      local_190 = 0;
    }
  }
  cVar3 = FragmentPacketConcatenater__Add___failed__add_failed(puVar5,param_2,local_1f8);
  if (cVar3 == '\0') {
    local_220 = L"HandleCacheGame_ChangeWeaponAppearanceReq";
    local_228 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x14bd,L"[%s], %s; invalid packet from peer");
    (**(code **)*puVar5)(puVar5);
    uVar7 = 0x14bf;
  }
  else {
    if (local_1f8[0] != '\0') {
      local_1f4[0] = 1;
      local_1f0 = &DAT_7ff6741cf0a0;
      local_1e8 = 0xf;
      local_1e0 = (undefined8 *)0x0;
      local_1e0 = (undefined8 *)
                  (**(code **)(*DAT_7ff67421fd50 + 0x18))
                            (DAT_7ff67421fd50,0x28,L"PropertyTransactionJobContext.cpp",0x3c);
      if (local_1e0 == (undefined8 *)0x0) {
        local_1e0 = (undefined8 *)0x0;
      }
      else {
        *(undefined4 *)((longlong)local_1e0 + 0xc) = 1;
        *(undefined4 *)(local_1e0 + 1) = 10;
        local_1e0[2] = 0;
        *local_1e0 = &DAT_7ff6741c6ae0;
        local_1e0[3] = 0;
        *(undefined4 *)(local_1e0 + 4) = 0;
        *(undefined2 *)((longlong)local_1e0 + 0x24) = 1;
      }
      local_1d8 = 0;
      local_1d0 = 0;
      local_1f0 = &DAT_7ff6741cf1c0;
      local_1c0 = 0;
      local_1c8 = param_1;
      (**(code **)(puVar5[5] + 8))(puVar5 + 5,"hiqqqCQqqcbhbhss;",2);
      local_228 = (wchar_t *)&local_1d0;
      cVar3 = FUN_7ff67413acb0(puVar5,3,&local_1c0,&local_1d8);
      puVar2 = local_1e0;
      if (cVar3 == '\0') {
        local_220 = L"HandleCacheGame_ChangeWeaponAppearanceReq";
        local_228 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x14d3,L"[%s], %s; failed to decompose packet")
        ;
      }
      else if ((local_1e0 == (undefined8 *)0x0) || (local_1e0[3] != 0)) {
LAB_7ff6740e53b0:
        local_208 = local_1d0;
        local_210 = local_1d8;
        local_218 = local_1c0;
        local_220 = L"HandleCacheGame_ChangeWeaponAppearanceReq";
        local_228 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x14d9,
                         L"[%s], %s; failed to decompose sync in packet, gameTid:0x%I64X, pcId:0x%I64X, transactionId:0x%I64X"
                        );
      }
      else {
        sVar4 = FUN_7ff67413a9a0(puVar5 + 5,(ulonglong)*(uint *)(puVar5 + 8) + puVar5[1],
                                 *(int *)(puVar5 + 2) - *(uint *)(puVar5 + 8));
        if (0 < sVar4) {
          uVar7 = (**(code **)(*DAT_7ff67421fd50 + 0x20))
                            (DAT_7ff67421fd50,(longlong)sVar4 * 0x70,L"PropertyTransaction.cpp",
                             0x14f);
          puVar2[3] = uVar7;
          iVar8 = (int)sVar4;
          *(int *)(puVar2 + 4) = iVar8;
          iVar6 = 0;
          if (0 < iVar8) {
            do {
              cVar3 = FUN_7ff67410ce70((longlong)iVar6 * 0x70 + puVar2[3],iVar6 + 1,puVar5);
              if (cVar3 == '\0') goto LAB_7ff6740e53b0;
              *(int *)((longlong)puVar5 + 0x3c) =
                   *(int *)((longlong)puVar5 +
                           (longlong)*(int *)((longlong)puVar5 + 0x5c) * 4 + 0x50) + 1;
              psVar1 = (short *)((longlong)puVar5 +
                                (longlong)*(int *)((longlong)puVar5 + 0x5c) * 2 + 0x48);
              *psVar1 = *psVar1 + -1;
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar8);
          }
        }
        FUN_7ff67413a910(puVar5 + 5);
        *(undefined1 *)((longlong)puVar2 + 0x24) = 0;
        cVar3 = (**(code **)(local_1f0 + 8))(&local_1f0,local_1f4);
        if ((cVar3 == '\0') ||
           (cVar3 = (**(code **)(local_1f0 + 0x10))(&local_1f0,local_1f4), cVar3 == '\0')) {
          FUN_7ff674120390(local_138,0x106,"hiqECQqqcbQ;");
          FUN_7ff674132240(&local_130,local_f0);
          sVar4 = FUN_7ff674097190(local_138,2,local_1c0,(int)local_1f4[0]);
          if ((sVar4 != 0) &&
             ((local_1e0 != (undefined8 *)0x0 &&
              (cVar3 = FUN_7ff67410d340(local_1e0,local_138), cVar3 != '\0')))) {
            if (local_130 != (longlong *)0x0) {
              (**(code **)(*local_130 + 8))(local_130,local_128);
            }
            FUN_7ff674134550(param_1,&local_130);
          }
          FUN_7ff674132010(&local_130);
        }
      }
      (**(code **)*puVar5)(puVar5);
      local_220 = L"HandleCacheGame_ChangeWeaponAppearanceReq";
      local_228 = L"cache packet handler";
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x14f5,L"[%s], %s; <END PACKET HANDLER>");
      local_1f0 = &DAT_7ff6741cf0a0;
      if (local_1e0 == (undefined8 *)0x0) {
        return 1;
      }
      FUN_7ff674081210(local_1e0,L"PropertyTransactionJobContext.cpp",0x42);
      return 1;
    }
    uVar7 = 0x14c5;
  }
  local_220 = L"HandleCacheGame_ChangeWeaponAppearanceReq";
  local_228 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",uVar7,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_65750  HandleCacheGame_TakeRankingRewardReq  size=1456 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_TakeRankingRewardReq(longlong param_1,undefined8 param_2)

{
  short *psVar1;
  undefined8 *puVar2;
  char cVar3;
  short sVar4;
  undefined8 *puVar5;
  int iVar6;
  undefined8 uVar7;
  int iVar8;
  undefined1 auStack_2a8 [32];
  wchar_t *local_288;
  wchar_t *local_280;
  short *local_278;
  char *local_270;
  undefined8 *local_268;
  longlong local_260;
  undefined8 *local_258;
  longlong local_250;
  int local_248;
  undefined4 local_240;
  undefined8 local_238;
  undefined4 local_230;
  undefined4 local_228;
  char local_218 [4];
  short local_214 [6];
  undefined *local_208;
  undefined4 local_200;
  undefined8 *local_1f8;
  longlong local_1f0;
  char *local_1e8;
  short *local_1e0;
  char local_1d8 [2];
  wchar_t local_1d6;
  short sStack_1d4;
  char local_1d2 [2];
  undefined8 local_1d0;
  undefined8 local_1c8;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined *local_1a8;
  undefined8 local_1a0;
  undefined4 local_198;
  longlong local_190;
  undefined4 local_188;
  undefined *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined4 local_168;
  undefined4 local_14c;
  undefined2 local_148;
  undefined4 local_144;
  undefined1 local_138 [8];
  longlong *local_130;
  undefined8 local_128;
  undefined1 local_f0 [168];
  ulonglong local_48;
  
  local_1b8 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_2a8;
  local_280 = L"HandleCacheGame_TakeRankingRewardReq";
  local_288 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1513,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_218[0] = '\0';
  puVar5 = *(undefined8 **)(param_1 + 0xf0);
  if (puVar5 == (undefined8 *)0x0) {
    local_178 = 0;
    local_170 = 0;
    local_168 = 0;
    local_180 = &DAT_7ff67419ea30;
    local_14c = 0xffffffff;
    local_1a0 = 0;
    local_198 = 0;
    local_190 = 0;
    local_188 = 0;
    local_1a8 = &DAT_7ff6741df6c0;
    local_148 = 0;
    local_144 = 0;
    puVar5 = (undefined8 *)FUN_7ff674134750(param_1,&local_1a8);
    local_1a8 = &DAT_7ff6741f2320;
    if (local_190 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))
                (DAT_7ff67421fd50,local_190,L"source\\PacketUtil.cpp",0x12e);
      local_190 = 0;
    }
  }
  cVar3 = FragmentPacketConcatenater__Add___failed__add_failed(puVar5,param_2,local_218);
  if (cVar3 == '\0') {
    local_280 = L"HandleCacheGame_TakeRankingRewardReq";
    local_288 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x151f,L"[%s], %s; invalid packet from peer");
    (**(code **)*puVar5)(puVar5);
    uVar7 = 0x1521;
  }
  else {
    if (local_218[0] != '\0') {
      local_214[0] = 1;
      local_208 = &DAT_7ff6741cf0a0;
      local_200 = 0x10;
      local_1f8 = (undefined8 *)0x0;
      local_1f8 = (undefined8 *)
                  (**(code **)(*DAT_7ff67421fd50 + 0x18))
                            (DAT_7ff67421fd50,0x28,L"PropertyTransactionJobContext.cpp",0x3c);
      if (local_1f8 == (undefined8 *)0x0) {
        local_1f8 = (undefined8 *)0x0;
      }
      else {
        *(undefined4 *)((longlong)local_1f8 + 0xc) = 1;
        *(undefined4 *)(local_1f8 + 1) = 10;
        local_1f8[2] = 0;
        *local_1f8 = &DAT_7ff6741c6ae0;
        local_1f8[3] = 0;
        *(undefined4 *)(local_1f8 + 4) = 0;
        *(undefined2 *)((longlong)local_1f8 + 0x24) = 1;
      }
      local_208 = &DAT_7ff6741cf1d8;
      local_1e8 = (char *)0x0;
      local_1e0 = (short *)0x0;
      local_1d8[0] = '\0';
      _local_1d6 = 0;
      local_1d2[0] = '\0';
      local_1d0 = 0;
      local_1c8 = 0;
      local_1c0 = 0;
      local_1f0 = param_1;
      (**(code **)(puVar5[5] + 8))(puVar5 + 5,"hiqqchhQiiiiCQqqcbhbhss;",2);
      local_250 = (longlong)&local_1c8 + 4;
      local_258 = &local_1c8;
      local_260 = (longlong)&local_1d0 + 4;
      local_268 = &local_1d0;
      local_270 = local_1d2;
      local_278 = &sStack_1d4;
      local_280 = &local_1d6;
      local_288 = (wchar_t *)local_1d8;
      cVar3 = FUN_7ff67413acb0(puVar5,10,&local_1e0,&local_1e8);
      puVar2 = local_1f8;
      if (cVar3 == '\0') {
        local_280 = L"HandleCacheGame_TakeRankingRewardReq";
        local_288 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x153c,L"[%s], %s; failed to decompose packet")
        ;
      }
      else if ((local_1f8 == (undefined8 *)0x0) || (local_1f8[3] != 0)) {
LAB_7ff6740e5be7:
        local_228 = local_1c8._4_4_;
        local_230 = (undefined4)local_1c8;
        local_238 = local_1c0;
        local_240 = local_1d0._4_4_;
        local_248 = (int)local_1d0;
        local_250 = CONCAT44(local_250._4_4_,(int)local_1d2[0]);
        local_258 = (undefined8 *)CONCAT44(local_258._4_4_,(int)sStack_1d4);
        local_260 = CONCAT44(local_260._4_4_,(int)local_1d6);
        local_268 = (undefined8 *)CONCAT44(local_268._4_4_,(int)local_1d8[0]);
        local_270 = local_1e8;
        local_278 = local_1e0;
        local_280 = L"HandleCacheGame_TakeRankingRewardReq";
        local_288 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1543,
                         L"[%s], %s; failed to decompose sync in packet, gameTid:0x%I64X, pcId:0x%I64X, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardType:%d, rankingPerJob:%d, rewardDataId:%d, seasonContentsRankingRewardId:0x%I64X, rewardMoney:%d, rewardExp:%d"
                        );
      }
      else {
        sVar4 = FUN_7ff67413a9a0(puVar5 + 5,(ulonglong)*(uint *)(puVar5 + 8) + puVar5[1],
                                 *(int *)(puVar5 + 2) - *(uint *)(puVar5 + 8));
        if (0 < sVar4) {
          uVar7 = (**(code **)(*DAT_7ff67421fd50 + 0x20))
                            (DAT_7ff67421fd50,(longlong)sVar4 * 0x70,L"PropertyTransaction.cpp",
                             0x14f);
          puVar2[3] = uVar7;
          iVar8 = (int)sVar4;
          *(int *)(puVar2 + 4) = iVar8;
          iVar6 = 0;
          if (0 < iVar8) {
            do {
              cVar3 = FUN_7ff67410ce70((longlong)iVar6 * 0x70 + puVar2[3],iVar6 + 1,puVar5);
              if (cVar3 == '\0') goto LAB_7ff6740e5be7;
              *(int *)((longlong)puVar5 + 0x3c) =
                   *(int *)((longlong)puVar5 +
                           (longlong)*(int *)((longlong)puVar5 + 0x5c) * 4 + 0x50) + 1;
              psVar1 = (short *)((longlong)puVar5 +
                                (longlong)*(int *)((longlong)puVar5 + 0x5c) * 2 + 0x48);
              *psVar1 = *psVar1 + -1;
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar8);
          }
        }
        FUN_7ff67413a910(puVar5 + 5);
        *(undefined1 *)((longlong)puVar2 + 0x24) = 1;
        cVar3 = (**(code **)(local_208 + 8))(&local_208,local_214);
        if ((cVar3 == '\0') ||
           (cVar3 = (**(code **)(local_208 + 0x10))(&local_208,local_214), cVar3 == '\0')) {
          FUN_7ff674120390(local_138,0x10f,"hiqqchhQiiiiECQqqcbQ;");
          FUN_7ff674132240(&local_130,local_f0);
          local_248 = (int)local_214[0];
          local_250 = CONCAT44(local_250._4_4_,local_1c8._4_4_);
          local_258 = (undefined8 *)CONCAT44(local_258._4_4_,(undefined4)local_1c8);
          local_260 = CONCAT44(local_260._4_4_,local_1d0._4_4_);
          local_268 = (undefined8 *)CONCAT44(local_268._4_4_,(int)local_1d0);
          local_270 = (char *)CONCAT44(local_270._4_4_,(int)local_1d2[0]);
          local_278 = (short *)CONCAT44(local_278._4_4_,(int)sStack_1d4);
          local_280 = (wchar_t *)CONCAT44(local_280._4_4_,(int)local_1d6);
          local_288 = (wchar_t *)CONCAT44(local_288._4_4_,(int)local_1d8[0]);
          sVar4 = FUN_7ff674097190(local_138,0xb,local_1e0,local_1e8);
          if ((sVar4 != 0) &&
             ((local_1f8 != (undefined8 *)0x0 &&
              (cVar3 = FUN_7ff67410d340(local_1f8,local_138), cVar3 != '\0')))) {
            if (local_130 != (longlong *)0x0) {
              (**(code **)(*local_130 + 8))(local_130,local_128);
            }
            FUN_7ff674134550(param_1,&local_130);
          }
          FUN_7ff674132010(&local_130);
        }
      }
      (**(code **)*puVar5)(puVar5);
      local_280 = L"HandleCacheGame_TakeRankingRewardReq";
      local_288 = L"cache packet handler";
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x156a,L"[%s], %s; <END PACKET HANDLER>");
      local_208 = &DAT_7ff6741cf0a0;
      if (local_1f8 == (undefined8 *)0x0) {
        return 1;
      }
      FUN_7ff674081210(local_1f8,L"PropertyTransactionJobContext.cpp",0x42);
      return 1;
    }
    uVar7 = 0x1527;
  }
  local_280 = L"HandleCacheGame_TakeRankingRewardReq";
  local_288 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",uVar7,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_65D00  HandleCacheGame_RetryTakeRankingRewardReq  size=519 =====

undefined8 HandleCacheGame_RetryTakeRankingRewardReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [4];
  undefined2 local_res20 [4];
  undefined4 uVar3;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar4;
  undefined *local_60;
  undefined8 local_58;
  undefined8 local_50;
  longlong local_48;
  longlong local_40;
  undefined8 local_38;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar3 = 0x7ff6;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1570,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_RetryTakeRankingRewardReq");
  local_res20[0] = 0;
  local_res18[0] = 1;
  local_60 = &DAT_7ff6741c3c30;
  local_58 = 0;
  local_50 = 0;
  local_48 = 0;
  local_40 = 0;
  local_38 = 0;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff674179fdc,local_res20,&local_58,&local_50);
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1578,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_RetryTakeRankingRewardReq");
  }
  else {
    cVar1 = (**(code **)(local_60 + 8))(&local_60,local_res18);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_60 + 0x10))(&local_60,local_res18);
      if (cVar1 != '\0') {
        FUN_7ff674134520(param_1,&DAT_7ff674179fdc,0x111,local_58,local_50);
        FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x1581,
                         L"[%s], %s; sent retry take ranking reward success ack, retryListCount:%d",
                         L"cache packet handler",L"HandleCacheGame_RetryTakeRankingRewardReq",
                         local_40 - local_48 >> 3);
        goto LAB_7ff6740e5eb9;
      }
    }
    FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x112,local_58,local_50,
                     CONCAT44(uVar3,(int)local_res18[0]));
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1587,
                     L"[%s], %s; sent retry take ranking reward failure ack, failReason:%d",
                     L"cache packet handler",L"HandleCacheGame_RetryTakeRankingRewardReq",
                     CONCAT44(uVar4,(int)local_res18[0]));
  }
LAB_7ff6740e5eb9:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x158a,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_RetryTakeRankingRewardReq");
  FUN_7ff6741007f0(&local_60);
  return 1;
}



// ===== sub_65F10  HandleCacheGame_LoadSeasonContentsRankingLogListReq  size=1315 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8
HandleCacheGame_LoadSeasonContentsRankingLogListReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  longlong *plVar3;
  longlong *plVar4;
  undefined8 uVar5;
  undefined1 auStack_1e8 [32];
  wchar_t *local_1c8;
  wchar_t *local_1c0;
  undefined8 local_1b8;
  longlong local_1b0;
  int local_1a8;
  short local_198 [4];
  longlong local_190;
  undefined8 local_188;
  undefined2 local_180 [4];
  undefined *local_178;
  longlong local_170;
  longlong *local_168;
  longlong *local_160;
  undefined8 local_158;
  undefined8 local_148;
  undefined4 local_138 [2];
  undefined **local_130;
  short *local_128;
  undefined8 local_120;
  undefined8 local_118;
  undefined *local_110;
  undefined2 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined *local_f0;
  undefined8 local_e8;
  undefined8 local_e0;
  undefined8 auStack_d8 [3];
  int aiStack_c0 [10];
  int aiStack_98 [18];
  int local_50;
  ulonglong local_48;
  
  local_148 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_1e8;
  local_1c0 = L"HandleCacheGame_LoadSeasonContentsRankingLogListReq";
  local_1c8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1591,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_180[0] = 0;
  local_188 = 0;
  local_190 = 0;
  local_198[0] = 1;
  local_1c8 = (wchar_t *)&local_190;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff674179fdc,local_180,&local_188);
  if (sVar2 == 0) {
    local_1c0 = L"HandleCacheGame_LoadSeasonContentsRankingLogListReq";
    local_1c8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x159b,L"[%s], %s; failed to decompose packet");
    local_198[0] = 2;
  }
  else {
    local_1b0 = local_190;
    local_1b8 = local_188;
    local_1c0 = L"HandleCacheGame_LoadSeasonContentsRankingLogListReq";
    local_1c8 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x15a0,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X");
    if (local_190 < 1) {
      local_1b0 = local_190;
      local_1b8 = local_188;
      local_1c0 = L"HandleCacheGame_LoadSeasonContentsRankingLogListReq";
      local_1c8 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x15a4,
                       L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X");
      local_198[0] = 0xbf;
    }
    else {
      local_128 = (short *)0x0;
      local_130 = (undefined **)0x0;
      local_120 = 0;
      local_118 = 0;
      local_110 = &DAT_7ff6741df6a8;
      local_100 = 0;
      local_f8 = 0;
      local_e8 = 0;
      local_e0 = 0;
      local_f0 = &DAT_7ff67419e9b0;
      aiStack_c0[3] = -1;
      local_50 = -1;
      local_138[0] = 0;
      local_108 = 0x114;
      FUN_7ff674096fd0(&local_f0,"hiqqCqqchqsqqqhcqss;",2);
      local_130 = &local_110;
      FUN_7ff674132240(&local_130,&local_f0);
      sVar2 = FUN_7ff674097190(local_138,2,local_188,local_190);
      if (sVar2 == 0) {
        local_1b0 = local_190;
        local_1b8 = local_188;
        local_1c0 = L"HandleCacheGame_LoadSeasonContentsRankingLogListReq";
        local_1c8 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x15ad,
                         L"[%s], %s; failed to compose gameTid and pcId, gameTid:0x%I64X, pcId:0x%I64X"
                        );
        local_198[0] = 2;
      }
      else {
        local_178 = &DAT_7ff6741c3c48;
        local_168 = (longlong *)0x0;
        local_160 = (longlong *)0x0;
        local_158 = 0;
        local_170 = local_190;
        cVar1 = LoadSeasonContentsRankingLogJob__verifyParameter(&local_178,local_198);
        if ((cVar1 != '\0') &&
           (cVar1 = (**(code **)(local_178 + 0x10))(&local_178,local_198), cVar1 != '\0')) {
          if ((local_128 == (short *)0x0) || ((ushort)(4000U - *local_128) < 2)) {
            FUN_7ff674132240(&local_130,&local_f0);
          }
          FUN_7ff67413a200(&local_f0,&local_130);
          plVar3 = local_160;
          for (plVar4 = local_168; plVar4 != plVar3; plVar4 = plVar4 + 1) {
            if (*plVar4 != 0) {
              cVar1 = FUN_7ff674100d70(*plVar4,local_138);
              if (cVar1 == '\0') {
                local_1c0 = L"HandleCacheGame_LoadSeasonContentsRankingLogListReq";
                local_1c8 = L"cache packet handler";
                FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x15bd,
                                 L"[%s], %s; failed to compose load season ranking log list");
                local_198[0] = 2;
                FUN_7ff674100b60(&local_178);
                goto LAB_7ff6740e6364;
              }
              if (local_50 < 0) {
                local_e0 = CONCAT44(aiStack_c0[aiStack_c0[3]] + 1,(undefined4)local_e0);
              }
              else {
                aiStack_98[(longlong)local_50 * 8] = aiStack_c0[aiStack_c0[3]] + 1;
              }
              *(short *)auStack_d8[aiStack_c0[3]] = *(short *)auStack_d8[aiStack_c0[3]] + 1;
              plVar3 = local_160;
            }
          }
          FUN_7ff67413a4d0(&local_f0);
          if (local_130 != (undefined **)0x0) {
            (**(code **)(*local_130 + 8))(local_130,local_128);
          }
          FUN_7ff674134550(param_1,&local_130);
          FUN_7ff674100b60(&local_178);
          FUN_7ff674132010(&local_130);
          local_1b0 = local_190;
          local_1b8 = local_188;
          local_1c0 = L"HandleCacheGame_LoadSeasonContentsRankingLogListReq";
          local_1c8 = L"cache packet handler";
          FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x15c7,
                           L"[%s], %s; sent load season contents ranking log list ok ack, gameTid:0x%I64X, pcId:0x%I64X"
                          );
          uVar5 = 0x15c9;
          goto LAB_7ff6740e63e7;
        }
        local_1b0 = local_190;
        local_1b8 = local_188;
        local_1c0 = L"HandleCacheGame_LoadSeasonContentsRankingLogListReq";
        local_1c8 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x15b7,
                         L"[%s], %s; failed to load season contents ranking log list, gameTid:0x%I64X, pcId:0x%I64X"
                        );
        local_198[0] = 2;
        FUN_7ff674100b60(&local_178);
      }
LAB_7ff6740e6364:
      FUN_7ff674132010(&local_130);
    }
  }
  local_1c0 = (wchar_t *)CONCAT44(local_1c0._4_4_,(int)local_198[0]);
  local_1c8 = (wchar_t *)local_190;
  FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x115,local_188);
  local_1a8 = (int)local_198[0];
  local_1b0 = local_190;
  local_1b8 = local_188;
  local_1c0 = L"HandleCacheGame_LoadSeasonContentsRankingLogListReq";
  local_1c8 = L"cache packet handler";
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x15cf,
                   L"[%s], %s; sent load season contents ranking log list fail ack, gameTid:0x%I64X, pcId:0x%I64X, failReason:%d"
                  );
  uVar5 = 0x15d1;
LAB_7ff6740e63e7:
  local_1c0 = L"HandleCacheGame_LoadSeasonContentsRankingLogListReq";
  local_1c8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",uVar5,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_66440  HandleCacheGame_DeleteSeasonContentsRankingLogNotify  size=427 =====

undefined8
HandleCacheGame_DeleteSeasonContentsRankingLogNotify(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined8 uVar3;
  undefined2 local_res18 [4];
  undefined4 local_res20 [2];
  undefined4 uVar5;
  longlong lVar4;
  longlong local_28 [2];
  
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x15d7,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_DeleteSeasonContentsRankingLogNotify");
  local_res18[0] = 0;
  local_28[0] = 0;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff67418cf68,local_res18,local_28);
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x15df,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_DeleteSeasonContentsRankingLogNotify"
                    );
    uVar3 = 0x15f6;
  }
  else {
    lVar4 = local_28[0];
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x15e3,
                     L"[%s], %s; decomposed packet, seasonContentsRankingLogId:0x%I64X",
                     L"cache packet handler",L"HandleCacheGame_DeleteSeasonContentsRankingLogNotify"
                     ,local_28[0]);
    uVar5 = (undefined4)((ulonglong)lVar4 >> 0x20);
    if (local_28[0] == 0) {
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x15e6,
                       L"[%s], %s; invalid parameter, seasonContentsRankingLogId:0x%I64X",
                       L"cache packet handler",
                       L"HandleCacheGame_DeleteSeasonContentsRankingLogNotify",0);
      uVar3 = 0x15f6;
    }
    else {
      local_res20[0] = 0;
      cVar1 = CacheDB__DeleteSeasonContentsRankingLog(local_res20);
      if (cVar1 == '\0') {
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x15ec,
                         L"[%s], %s; failed to delete season contents ranking log, dbRetValue:%d, seasonContentsRankingLogId:0x%I64X"
                         ,L"cache packet handler",
                         L"HandleCacheGame_DeleteSeasonContentsRankingLogNotify",
                         CONCAT44(uVar5,local_res20[0]),local_28[0]);
        uVar3 = 0x15f6;
      }
      else {
        uVar3 = 0x15f2;
      }
    }
  }
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",uVar3,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_DeleteSeasonContentsRankingLogNotify");
  return 1;
}



// ===== sub_665F0  HandleCacheGame_UpdateSeasonContentsCombatRecordReq  size=394 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8
HandleCacheGame_UpdateSeasonContentsCombatRecordReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined1 auStack_4d8 [32];
  wchar_t *local_4b8;
  wchar_t *local_4b0;
  undefined2 local_4a8 [4];
  undefined8 local_4a0;
  undefined8 local_498;
  undefined8 local_490;
  undefined *local_488;
  undefined4 local_480;
  undefined4 local_47c;
  undefined8 local_478;
  undefined8 local_470;
  undefined1 local_468;
  undefined8 local_464;
  undefined8 local_45c;
  undefined8 local_454;
  undefined8 local_44c;
  undefined4 local_444;
  undefined1 local_440;
  undefined1 local_438 [1016];
  undefined8 local_40;
  undefined8 local_38;
  ulonglong local_28;
  
  local_490 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_4d8;
  local_4b0 = L"HandleCacheGame_UpdateSeasonContentsCombatRecordReq";
  local_4b8 = L"cache packet handler";
  local_4a0 = param_1;
  local_498 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x15fc,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_4a8[0] = 1;
  local_488 = &DAT_7ff67419ecf8;
  local_480 = 0;
  local_47c = 0xffffffff;
  local_478 = 0;
  local_470 = 0;
  local_468 = 0;
  local_440 = 0;
  local_40 = 0;
  local_38 = 0;
  local_464 = 0;
  local_45c = 0;
  local_454 = 0;
  local_44c = 0;
  local_444 = 0;
  FUN_7ff67415857c(local_438,0,0x3f8);
  cVar1 = UpdateSeasonContentsCombatRecordJob__Initialize(&local_488,&local_498);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_488 + 8))(&local_488,local_4a8);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_488 + 0x10))(&local_488,local_4a8);
      if (cVar1 != '\0') {
        UpdateSeasonContentsCombatRecordJob__ReplySuccess(&local_488,&local_4a0);
        goto LAB_7ff6740e6730;
      }
    }
    UpdateSeasonContentsCombatRecordJob__ReplyFailure(&local_488,&local_4a0,local_4a8);
  }
LAB_7ff6740e6730:
  local_4b0 = L"HandleCacheGame_UpdateSeasonContentsCombatRecordReq";
  local_4b8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x160a,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_66780  HandleCacheGame_UpdateSeasonContentsTimeAttackRecordReq  size=397 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8
HandleCacheGame_UpdateSeasonContentsTimeAttackRecordReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined1 auStack_7e8 [32];
  wchar_t *local_7c8;
  wchar_t *local_7c0;
  undefined2 local_7b8 [4];
  undefined8 local_7b0;
  undefined8 local_7a8;
  undefined8 local_7a0;
  undefined *local_798;
  undefined4 local_790;
  undefined4 local_78c;
  undefined8 local_788;
  undefined8 local_780;
  undefined1 local_778;
  undefined1 local_774 [824];
  undefined1 local_43c;
  undefined1 local_438 [1016];
  undefined8 local_40;
  undefined8 local_38;
  ulonglong local_28;
  
  local_7a0 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_7e8;
  local_7c0 = L"HandleCacheGame_UpdateSeasonContentsTimeAttackRecordReq";
  local_7c8 = L"cache packet handler";
  local_7b0 = param_1;
  local_7a8 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1610,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_7b8[0] = 1;
  local_798 = &DAT_7ff67419ed10;
  local_790 = 0;
  local_78c = 0xffffffff;
  local_788 = 0;
  local_780 = 0;
  local_778 = 0;
  local_43c = 0;
  local_40 = 0;
  local_38 = 0;
  FUN_7ff67415857c(local_774,0,0x338);
  FUN_7ff67415857c(local_438,0,0x3f8);
  cVar1 = UpdateSeasonContentsTimeAttackRecordJob__Initialize(&local_798,&local_7a8);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_798 + 8))(&local_798,local_7b8);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_798 + 0x10))(&local_798,local_7b8);
      if (cVar1 != '\0') {
        UpdateSeasonContentsTimeAttackRecordJob__ReplySuccess(&local_798,&local_7b0);
        goto LAB_7ff6740e68c3;
      }
    }
    UpdateSeasonContentsTimeAttackRecordJob__ReplyFailure(&local_798,&local_7b0,local_7b8);
  }
LAB_7ff6740e68c3:
  local_7c0 = L"HandleCacheGame_UpdateSeasonContentsTimeAttackRecordReq";
  local_7c8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x161e,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_66910  HandleCacheGame_UpdateDuelBotTrainingRoomScoreReq  size=318 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_UpdateDuelBotTrainingRoomScoreReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined1 auStack_a8 [32];
  wchar_t *local_88;
  wchar_t *local_80;
  undefined2 local_78 [4];
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined *local_58 [2];
  undefined8 local_48;
  undefined4 local_40;
  undefined1 local_3c;
  ulonglong local_18;
  
  local_60 = 0xfffffffffffffffe;
  local_18 = DAT_7ff674217020 ^ (ulonglong)auStack_a8;
  local_80 = L"HandleCacheGame_UpdateDuelBotTrainingRoomScoreReq";
  local_88 = L"cache packet handler";
  local_70 = param_1;
  local_68 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1624,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_78[0] = 1;
  local_58[0] = &DAT_7ff67419ed88;
  local_48 = 0;
  local_40 = 0;
  local_3c = 0;
  cVar1 = UpdateDuelBotTrainingRoomScoreJob__Initialize(local_58,&local_68);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(local_58[0] + 8))(local_58,local_78);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_58[0] + 0x10))(local_58,local_78);
      if (cVar1 != '\0') {
        UpdateDuelBotTrainingRoomScoreJob__ReplySuccess(local_58,&local_70);
        goto LAB_7ff6740e6a01;
      }
    }
    UpdateDuelBotTrainingRoomScoreJob__ReplyFailure(local_58,&local_70,local_78);
  }
LAB_7ff6740e6a01:
  local_80 = L"HandleCacheGame_UpdateDuelBotTrainingRoomScoreReq";
  local_88 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1632,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_66A50  HandleCacheGame_TakeDuelBotTrainingRoomRewardReq  size=1350 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_TakeDuelBotTrainingRoomRewardReq(longlong param_1,undefined8 param_2)

{
  short *psVar1;
  undefined8 *puVar2;
  char cVar3;
  short sVar4;
  undefined8 *puVar5;
  int iVar6;
  undefined8 uVar7;
  int iVar8;
  undefined1 auStack_268 [32];
  wchar_t *local_248;
  wchar_t *local_240;
  short *local_238;
  char *local_230;
  undefined4 *local_228;
  int local_220;
  int local_218;
  char local_208 [4];
  short local_204 [6];
  undefined *local_1f8;
  undefined4 local_1f0;
  undefined8 *local_1e8;
  longlong local_1e0;
  char *local_1d8;
  short *local_1d0;
  wchar_t local_1c8 [2];
  short local_1c4;
  char local_1c2 [2];
  undefined4 local_1c0 [2];
  undefined8 local_1b8;
  undefined *local_1a8;
  undefined8 local_1a0;
  undefined4 local_198;
  longlong local_190;
  undefined4 local_188;
  undefined *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined4 local_168;
  undefined4 local_14c;
  undefined2 local_148;
  undefined4 local_144;
  undefined1 local_138 [8];
  longlong *local_130;
  undefined8 local_128;
  undefined1 local_f0 [168];
  ulonglong local_48;
  
  local_1b8 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_268;
  local_240 = L"HandleCacheGame_TakeDuelBotTrainingRoomRewardReq";
  local_248 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1637,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_208[0] = '\0';
  puVar5 = *(undefined8 **)(param_1 + 0xf0);
  if (puVar5 == (undefined8 *)0x0) {
    local_178 = 0;
    local_170 = 0;
    local_168 = 0;
    local_180 = &DAT_7ff67419ea30;
    local_14c = 0xffffffff;
    local_1a0 = 0;
    local_198 = 0;
    local_190 = 0;
    local_188 = 0;
    local_1a8 = &DAT_7ff6741df6c0;
    local_148 = 0;
    local_144 = 0;
    puVar5 = (undefined8 *)FUN_7ff674134750(param_1,&local_1a8);
    local_1a8 = &DAT_7ff6741f2320;
    if (local_190 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))
                (DAT_7ff67421fd50,local_190,L"source\\PacketUtil.cpp",0x12e);
      local_190 = 0;
    }
  }
  cVar3 = FragmentPacketConcatenater__Add___failed__add_failed(puVar5,param_2,local_208);
  if (cVar3 == '\0') {
    local_240 = L"HandleCacheGame_TakeDuelBotTrainingRoomRewardReq";
    local_248 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1643,L"[%s], %s; invalid packet from peer");
    (**(code **)*puVar5)(puVar5);
    uVar7 = 0x1645;
  }
  else {
    if (local_208[0] != '\0') {
      local_204[0] = 1;
      local_1f8 = &DAT_7ff6741cf0a0;
      local_1f0 = 0x11;
      local_1e8 = (undefined8 *)0x0;
      local_1e8 = (undefined8 *)
                  (**(code **)(*DAT_7ff67421fd50 + 0x18))
                            (DAT_7ff67421fd50,0x28,L"PropertyTransactionJobContext.cpp",0x3c);
      if (local_1e8 == (undefined8 *)0x0) {
        local_1e8 = (undefined8 *)0x0;
      }
      else {
        *(undefined4 *)((longlong)local_1e8 + 0xc) = 1;
        *(undefined4 *)(local_1e8 + 1) = 10;
        local_1e8[2] = 0;
        *local_1e8 = &DAT_7ff6741c6ae0;
        local_1e8[3] = 0;
        *(undefined4 *)(local_1e8 + 4) = 0;
        *(undefined2 *)((longlong)local_1e8 + 0x24) = 1;
      }
      local_1f8 = &DAT_7ff6741cf1f0;
      local_1d8 = (char *)0x0;
      local_1d0 = (short *)0x0;
      local_1c8[0] = L'\0';
      local_1c8[1] = L'\0';
      local_1c4 = 0;
      local_1c2[0] = '\0';
      local_1c0[0] = 0;
      local_1e0 = param_1;
      (**(code **)(puVar5[5] + 8))(puVar5 + 5,"hiqqhhhciCQqqcbhbhss;",2);
      local_228 = local_1c0;
      local_230 = local_1c2;
      local_238 = &local_1c4;
      local_240 = local_1c8 + 1;
      local_248 = local_1c8;
      cVar3 = FUN_7ff67413acb0(puVar5,7,&local_1d0,&local_1d8);
      puVar2 = local_1e8;
      if (cVar3 == '\0') {
        local_240 = L"HandleCacheGame_TakeDuelBotTrainingRoomRewardReq";
        local_248 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x165d,L"[%s], %s; failed to decompose packet")
        ;
      }
      else if ((local_1e8 == (undefined8 *)0x0) || (local_1e8[3] != 0)) {
LAB_7ff6740e6eb0:
        local_218 = (int)local_1c2[0];
        local_220 = (int)local_1c4;
        local_228 = (undefined4 *)CONCAT44(local_228._4_4_,(int)local_1c8[1]);
        local_230 = local_1d8;
        local_238 = local_1d0;
        local_240 = L"HandleCacheGame_TakeDuelBotTrainingRoomRewardReq";
        local_248 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1664,
                         L"[%s], %s; failed to decompose sync in packet, gameTid:0x%I64X, pcId:0x%I64X, duelBotJob:%d, duelBotGrade:%d, duelBotReward:%d "
                        );
      }
      else {
        sVar4 = FUN_7ff67413a9a0(puVar5 + 5,(ulonglong)*(uint *)(puVar5 + 8) + puVar5[1],
                                 *(int *)(puVar5 + 2) - *(uint *)(puVar5 + 8));
        if (0 < sVar4) {
          uVar7 = (**(code **)(*DAT_7ff67421fd50 + 0x20))
                            (DAT_7ff67421fd50,(longlong)sVar4 * 0x70,L"PropertyTransaction.cpp",
                             0x14f);
          puVar2[3] = uVar7;
          iVar8 = (int)sVar4;
          *(int *)(puVar2 + 4) = iVar8;
          iVar6 = 0;
          if (0 < iVar8) {
            do {
              cVar3 = FUN_7ff67410ce70((longlong)iVar6 * 0x70 + puVar2[3],iVar6 + 1,puVar5);
              if (cVar3 == '\0') goto LAB_7ff6740e6eb0;
              *(int *)((longlong)puVar5 + 0x3c) =
                   *(int *)((longlong)puVar5 +
                           (longlong)*(int *)((longlong)puVar5 + 0x5c) * 4 + 0x50) + 1;
              psVar1 = (short *)((longlong)puVar5 +
                                (longlong)*(int *)((longlong)puVar5 + 0x5c) * 2 + 0x48);
              *psVar1 = *psVar1 + -1;
              iVar6 = iVar6 + 1;
            } while (iVar6 < iVar8);
          }
        }
        FUN_7ff67413a910(puVar5 + 5);
        *(undefined1 *)((longlong)puVar2 + 0x24) = 1;
        cVar3 = (**(code **)(local_1f8 + 8))(&local_1f8,local_204);
        if ((cVar3 == '\0') ||
           (cVar3 = (**(code **)(local_1f8 + 0x10))(&local_1f8,local_204), cVar3 == '\0')) {
          FUN_7ff674120390(local_138,0x122,"hiqqhhhciECQqqcbQ;");
          FUN_7ff674132240(&local_130,local_f0);
          local_220 = (int)local_204[0];
          local_228 = (undefined4 *)CONCAT44(local_228._4_4_,local_1c0[0]);
          local_230 = (char *)CONCAT44(local_230._4_4_,(int)local_1c2[0]);
          local_238 = (short *)CONCAT44(local_238._4_4_,(int)local_1c4);
          local_240 = (wchar_t *)CONCAT44(local_240._4_4_,(int)local_1c8[1]);
          local_248 = (wchar_t *)CONCAT44(local_248._4_4_,(int)local_1c8[0]);
          sVar4 = FUN_7ff674097190(local_138,8,local_1d0,local_1d8);
          if ((sVar4 != 0) &&
             ((local_1e8 != (undefined8 *)0x0 &&
              (cVar3 = FUN_7ff67410d340(local_1e8,local_138), cVar3 != '\0')))) {
            if (local_130 != (longlong *)0x0) {
              (**(code **)(*local_130 + 8))(local_130,local_128);
            }
            FUN_7ff674134550(param_1,&local_130);
          }
          FUN_7ff674132010(&local_130);
        }
      }
      (**(code **)*puVar5)(puVar5);
      local_240 = L"HandleCacheGame_TakeDuelBotTrainingRoomRewardReq";
      local_248 = L"cache packet handler";
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1688,L"[%s], %s; <END PACKET HANDLER>");
      local_1f8 = &DAT_7ff6741cf0a0;
      if (local_1e8 == (undefined8 *)0x0) {
        return 1;
      }
      FUN_7ff674081210(local_1e8,L"PropertyTransactionJobContext.cpp",0x42);
      return 1;
    }
    uVar7 = 0x164b;
  }
  local_240 = L"HandleCacheGame_TakeDuelBotTrainingRoomRewardReq";
  local_248 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",uVar7,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_66FA0  HandleCacheGame_RetryTakeDuelBotTrainingRoomRewardReq  size=519 =====

undefined8
HandleCacheGame_RetryTakeDuelBotTrainingRoomRewardReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [4];
  undefined2 local_res20 [4];
  undefined4 uVar3;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar4;
  undefined *local_60;
  undefined8 local_58;
  undefined8 local_50;
  longlong local_48;
  longlong local_40;
  undefined8 local_38;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar3 = 0x7ff6;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x168d,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_RetryTakeDuelBotTrainingRoomRewardReq")
  ;
  local_res20[0] = 0;
  local_res18[0] = 1;
  local_60 = &DAT_7ff6741c3ca8;
  local_58 = 0;
  local_50 = 0;
  local_48 = 0;
  local_40 = 0;
  local_38 = 0;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff674179fdc,local_res20,&local_58,&local_50);
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1695,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",
                     L"HandleCacheGame_RetryTakeDuelBotTrainingRoomRewardReq");
  }
  else {
    cVar1 = (**(code **)(local_60 + 8))(&local_60,local_res18);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(local_60 + 0x10))(&local_60,local_res18);
      if (cVar1 != '\0') {
        FUN_7ff674134520(param_1,&DAT_7ff674179fdc,0x124,local_58,local_50);
        FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x169e,
                         L"[%s], %s; sent retry take duelbot training room reward success ack, retryListCount:%d"
                         ,L"cache packet handler",
                         L"HandleCacheGame_RetryTakeDuelBotTrainingRoomRewardReq",
                         local_40 - local_48 >> 3);
        goto LAB_7ff6740e7159;
      }
    }
    FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x125,local_58,local_50,
                     CONCAT44(uVar3,(int)local_res18[0]));
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x16a4,
                     L"[%s], %s; sent retry take duelbot training room reward failure ack, failReason:%d"
                     ,L"cache packet handler",
                     L"HandleCacheGame_RetryTakeDuelBotTrainingRoomRewardReq",
                     CONCAT44(uVar4,(int)local_res18[0]));
  }
LAB_7ff6740e7159:
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x16a7,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_RetryTakeDuelBotTrainingRoomRewardReq")
  ;
  FUN_7ff674106130(&local_60);
  return 1;
}



// ===== sub_671B0  HandleCacheGame_TakeAchievementRewardReq  size=1427 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_TakeAchievementRewardReq(longlong param_1,undefined8 param_2)

{
  short *psVar1;
  undefined8 *puVar2;
  char cVar3;
  short sVar4;
  undefined8 *puVar5;
  undefined8 uVar6;
  int iVar7;
  int iVar8;
  undefined1 auStack_258 [32];
  wchar_t *local_238;
  wchar_t *local_230;
  undefined8 local_228;
  int local_220;
  int local_218;
  undefined8 local_210;
  char local_208 [4];
  short local_204 [6];
  undefined *local_1f8;
  undefined4 local_1f0;
  undefined8 *local_1e8;
  longlong local_1e0;
  undefined8 local_1d8;
  undefined8 local_1d0;
  wchar_t local_1c8 [4];
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined *local_1a8;
  undefined8 local_1a0;
  undefined4 local_198;
  longlong local_190;
  undefined4 local_188;
  undefined *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined4 local_168;
  undefined4 local_14c;
  undefined2 local_148;
  undefined4 local_144;
  undefined1 local_138 [8];
  longlong *local_130;
  undefined8 local_128;
  undefined1 local_f0 [168];
  ulonglong local_48;
  
  local_1b8 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_258;
  local_230 = L"HandleCacheGame_TakeAchievementRewardReq";
  local_238 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x16ae,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_208[0] = '\0';
  puVar5 = *(undefined8 **)(param_1 + 0xf0);
  if (puVar5 == (undefined8 *)0x0) {
    local_178 = 0;
    local_170 = 0;
    local_168 = 0;
    local_180 = &DAT_7ff67419ea30;
    local_14c = 0xffffffff;
    local_1a0 = 0;
    local_198 = 0;
    local_190 = 0;
    local_188 = 0;
    local_1a8 = &DAT_7ff6741df6c0;
    local_148 = 0;
    local_144 = 0;
    puVar5 = (undefined8 *)FUN_7ff674134750(param_1,&local_1a8);
    local_1a8 = &DAT_7ff6741f2320;
    if (local_190 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))
                (DAT_7ff67421fd50,local_190,L"source\\PacketUtil.cpp",0x12e);
      local_190 = 0;
    }
  }
  cVar3 = FragmentPacketConcatenater__Add___failed__add_failed(puVar5,param_2,local_208);
  if (cVar3 == '\0') {
    local_230 = L"HandleCacheGame_TakeAchievementRewardReq";
    local_238 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x16ba,L"[%s], %s; invalid packet from peer");
    (**(code **)*puVar5)(puVar5);
    local_230 = L"HandleCacheGame_TakeAchievementRewardReq";
    local_238 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x16bc,L"[%s], %s; <END PACKET HANDLER>");
    return 1;
  }
  if (local_208[0] == '\0') {
    local_230 = L"HandleCacheGame_TakeAchievementRewardReq";
    local_238 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x16c2,L"[%s], %s; <END PACKET HANDLER>");
    return 1;
  }
  local_204[0] = 1;
  local_1f8 = &DAT_7ff6741cf0a0;
  local_1f0 = 0x13;
  local_1e8 = (undefined8 *)0x0;
  local_1e8 = (undefined8 *)
              (**(code **)(*DAT_7ff67421fd50 + 0x18))
                        (DAT_7ff67421fd50,0x28,L"PropertyTransactionJobContext.cpp");
  if (local_1e8 == (undefined8 *)0x0) {
    local_1e8 = (undefined8 *)0x0;
  }
  else {
    *(undefined4 *)((longlong)local_1e8 + 0xc) = 1;
    *(undefined4 *)(local_1e8 + 1) = 10;
    local_1e8[2] = 0;
    *local_1e8 = &DAT_7ff6741c6ae0;
    local_1e8[3] = 0;
    *(undefined4 *)(local_1e8 + 4) = 0;
    *(undefined2 *)((longlong)local_1e8 + 0x24) = 1;
  }
  local_1f8 = &DAT_7ff6741cf208;
  local_1d8 = 0;
  local_1d0 = 0;
  local_1c8[0] = L'\0';
  local_1c8[1] = L'\0';
  local_1c0 = 0;
  local_1e0 = param_1;
  (**(code **)(puVar5[5] + 8))(puVar5 + 5,"hiqqhhCQqqcbhbhss;",2);
  local_230 = local_1c8 + 1;
  local_238 = local_1c8;
  cVar3 = FUN_7ff67413acb0(puVar5,4,&local_1d0,&local_1d8);
  puVar2 = local_1e8;
  if (cVar3 == '\0') {
    local_230 = L"HandleCacheGame_TakeAchievementRewardReq";
    local_238 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x16d1,L"[%s], %s; failed to decompose packet");
  }
  else if ((local_1e8 == (undefined8 *)0x0) || (local_1e8[3] != 0)) {
LAB_7ff6740e7669:
    local_218 = (int)local_1c8[1];
    local_220 = (int)local_1c8[0];
    local_210 = local_1c0;
    local_228 = local_1d8;
    local_230 = L"HandleCacheGame_TakeAchievementRewardReq";
    local_238 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x16d8,
                     L"[%s], %s; failed to decompose sync in packet, pcId:0x%I64X, achievementId:%d, rewardId:%d, achievementRewardId:0X%I64X"
                    );
  }
  else {
    sVar4 = FUN_7ff67413a9a0(puVar5 + 5,(ulonglong)*(uint *)(puVar5 + 8) + puVar5[1],
                             *(int *)(puVar5 + 2) - *(uint *)(puVar5 + 8));
    if (0 < sVar4) {
      uVar6 = (**(code **)(*DAT_7ff67421fd50 + 0x20))
                        (DAT_7ff67421fd50,(longlong)sVar4 * 0x70,L"PropertyTransaction.cpp",0x14f);
      puVar2[3] = uVar6;
      iVar8 = (int)sVar4;
      *(int *)(puVar2 + 4) = iVar8;
      iVar7 = 0;
      if (0 < iVar8) {
        do {
          cVar3 = FUN_7ff67410ce70((longlong)iVar7 * 0x70 + puVar2[3],iVar7 + 1,puVar5);
          if (cVar3 == '\0') goto LAB_7ff6740e7669;
          *(int *)((longlong)puVar5 + 0x3c) =
               *(int *)((longlong)puVar5 + (longlong)*(int *)((longlong)puVar5 + 0x5c) * 4 + 0x50) +
               1;
          psVar1 = (short *)((longlong)puVar5 +
                            (longlong)*(int *)((longlong)puVar5 + 0x5c) * 2 + 0x48);
          *psVar1 = *psVar1 + -1;
          iVar7 = iVar7 + 1;
        } while (iVar7 < iVar8);
      }
    }
    FUN_7ff67413a910(puVar5 + 5);
    *(undefined1 *)((longlong)puVar2 + 0x24) = 1;
    cVar3 = (**(code **)(local_1f8 + 8))(&local_1f8,local_204);
    if ((cVar3 == '\0') ||
       (cVar3 = (**(code **)(local_1f8 + 0x10))(&local_1f8,local_204), cVar3 == '\0')) {
      FUN_7ff674120390(local_138,0x152,"hiqqhhECQqqcbQ;");
      FUN_7ff674132240(&local_130,local_f0);
      local_228 = CONCAT44(local_228._4_4_,(int)local_204[0]);
      local_230 = (wchar_t *)CONCAT44(local_230._4_4_,(int)local_1c8[1]);
      local_238 = (wchar_t *)CONCAT44(local_238._4_4_,(int)local_1c8[0]);
      sVar4 = FUN_7ff674097190(local_138,5,local_1d0,local_1d8);
      if (sVar4 == 0) {
        local_218 = (int)local_1c8[1];
        local_220 = (int)local_1c8[0];
        local_210 = local_1c0;
        local_228 = local_1d8;
        local_230 = L"HandleCacheGame_TakeAchievementRewardReq";
        local_238 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x16eb,
                         L"[%s], %s; failed to decompose sync in packet, pcId:0x%I64X, achievementId:%d, rewardId:%d, achievementRewardId:0X%I64X"
                        );
      }
      else {
        if ((local_1e8 == (undefined8 *)0x0) ||
           (cVar3 = FUN_7ff67410d340(local_1e8,local_138), cVar3 == '\0')) {
          FUN_7ff674132010(&local_130);
          goto LAB_7ff6740e76bf;
        }
        if (local_130 != (longlong *)0x0) {
          (**(code **)(*local_130 + 8))(local_130,local_128);
        }
        FUN_7ff674134550(param_1,&local_130);
      }
      FUN_7ff674132010(&local_130);
    }
  }
LAB_7ff6740e76bf:
  (**(code **)*puVar5)(puVar5);
  local_230 = L"HandleCacheGame_TakeAchievementRewardReq";
  local_238 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x16fb,L"[%s], %s; <END PACKET HANDLER>");
  local_1f8 = &DAT_7ff6741cf0a0;
  if (local_1e8 != (undefined8 *)0x0) {
    FUN_7ff674081210(local_1e8,L"PropertyTransactionJobContext.cpp",0x42);
  }
  return 1;
}



// ===== sub_678A0  HandleCacheGame_RetryTakeAchievementRewardReq  size=598 =====

undefined8 HandleCacheGame_RetryTakeAchievementRewardReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [4];
  undefined2 local_res20 [4];
  undefined4 uVar3;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar4;
  undefined *local_60;
  undefined8 local_58;
  undefined8 local_50;
  longlong local_48;
  longlong local_40;
  undefined8 local_38;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar3 = 0x7ff6;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1716,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_RetryTakeAchievementRewardReq");
  local_res20[0] = 0;
  local_res18[0] = 1;
  local_60 = &DAT_7ff6741c3cc0;
  local_58 = 0;
  local_50 = 0;
  local_48 = 0;
  local_40 = 0;
  local_38 = 0;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff674179fdc,local_res20,&local_58,&local_50);
  if (sVar2 == 0) {
    uVar3 = 0x7ff6;
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x171e,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_RetryTakeAchievementRewardReq");
    FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x158,local_58,local_50,CONCAT44(uVar3,4));
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1720,L"[%s], %s; <END PACKET HANDLER>",
                     L"cache packet handler",L"HandleCacheGame_RetryTakeAchievementRewardReq");
    goto LAB_7ff6740e7acf;
  }
  cVar1 = (**(code **)(local_60 + 8))(&local_60,local_res18);
  if (cVar1 == '\0') {
LAB_7ff6740e79f4:
    FUN_7ff674134520(param_1,&DAT_7ff674179cd8,0x158,local_58,local_50,
                     CONCAT44(uVar3,(int)local_res18[0]));
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1727,
                     L"[%s], %s; sent retry take achievement reward failure ack, failReason:%d",
                     L"cache packet handler",L"HandleCacheGame_RetryTakeAchievementRewardReq",
                     CONCAT44(uVar4,(int)local_res18[0]));
  }
  else {
    cVar1 = (**(code **)(local_60 + 0x10))(&local_60,local_res18);
    if (cVar1 == '\0') goto LAB_7ff6740e79f4;
  }
  FUN_7ff674134520(param_1,&DAT_7ff674179fdc,0x157,local_58,local_50);
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x172c,
                   L"[%s], %s; sent retry take achievement reward success ack, retryListCount:%d",
                   L"cache packet handler",L"HandleCacheGame_RetryTakeAchievementRewardReq",
                   local_40 - local_48 >> 3);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x172e,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_RetryTakeAchievementRewardReq");
LAB_7ff6740e7acf:
  FUN_7ff674106aa0(&local_60);
  return 1;
}



// ===== sub_67B00  HandleCacheGame_RegisterCraftReq  size=883 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_RegisterCraftReq(longlong param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 *puVar2;
  undefined1 auStack_1a8 [32];
  wchar_t *local_188;
  wchar_t *local_180;
  char local_178 [4];
  undefined2 local_174 [2];
  longlong local_170;
  undefined8 *local_168;
  undefined8 local_160;
  undefined *local_158;
  undefined4 local_150;
  undefined8 *local_148;
  undefined8 local_140;
  undefined8 local_138;
  undefined4 local_130;
  undefined1 local_12c;
  undefined8 local_124;
  undefined1 local_11c [60];
  undefined4 local_e0;
  undefined8 local_d8;
  undefined8 local_d0;
  undefined8 local_c8;
  longlong local_c0;
  undefined *local_b8;
  undefined8 local_b0;
  undefined4 local_a8;
  longlong local_a0;
  undefined4 local_98;
  undefined *local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined4 local_78;
  undefined4 local_5c;
  undefined2 local_58;
  undefined4 local_54;
  ulonglong local_48;
  
  local_160 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_1a8;
  local_180 = L"HandleCacheGame_RegisterCraftReq";
  local_188 = L"cache packet handler";
  local_170 = param_1;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1734,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_178[0] = '\0';
  puVar2 = *(undefined8 **)(param_1 + 0xf0);
  local_168 = puVar2;
  if (puVar2 == (undefined8 *)0x0) {
    local_88 = 0;
    local_80 = 0;
    local_78 = 0;
    local_90 = &DAT_7ff67419ea30;
    local_5c = 0xffffffff;
    local_b0 = 0;
    local_a8 = 0;
    local_a0 = 0;
    local_98 = 0;
    local_b8 = &DAT_7ff6741df6c0;
    local_58 = 0;
    local_54 = 0;
    puVar2 = (undefined8 *)FUN_7ff674134750(param_1,&local_b8);
    local_b8 = &DAT_7ff6741f2320;
    local_168 = puVar2;
    if (local_a0 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))
                (DAT_7ff67421fd50,local_a0,L"source\\PacketUtil.cpp",0x12e);
    }
  }
  cVar1 = FragmentPacketConcatenater__Add___failed__add_failed(puVar2,param_2,local_178);
  if (cVar1 == '\0') {
    local_180 = L"HandleCacheGame_RegisterCraftReq";
    local_188 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1740,L"[%s], %s; invalid packet from peer");
    (**(code **)*puVar2)(puVar2);
    local_180 = L"HandleCacheGame_RegisterCraftReq";
    local_188 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1743,L"[%s], %s; <END PACKET HANDLER>");
    return 1;
  }
  if (local_178[0] == '\0') {
    local_180 = L"HandleCacheGame_RegisterCraftReq";
    local_188 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1749,L"[%s], %s; <END PACKET HANDLER>");
    return 1;
  }
  local_174[0] = 1;
  local_158 = &DAT_7ff6741cf0a0;
  local_150 = 0x14;
  local_148 = (undefined8 *)0x0;
  local_148 = (undefined8 *)
              (**(code **)(*DAT_7ff67421fd50 + 0x18))
                        (DAT_7ff67421fd50,0x28,L"PropertyTransactionJobContext.cpp");
  if (local_148 == (undefined8 *)0x0) {
    local_148 = (undefined8 *)0x0;
  }
  else {
    *(undefined4 *)((longlong)local_148 + 0xc) = 1;
    *(undefined4 *)(local_148 + 1) = 10;
    local_148[2] = 0;
    *local_148 = &DAT_7ff6741c6ae0;
    local_148[3] = 0;
    *(undefined4 *)(local_148 + 4) = 0;
    *(undefined2 *)((longlong)local_148 + 0x24) = 1;
  }
  local_158 = &DAT_7ff6741cf220;
  local_140 = 0;
  local_138 = 0;
  local_130 = 0;
  local_12c = 0;
  local_124 = 0;
  local_e0 = 0;
  local_d8 = 0;
  local_d0 = 0;
  local_c8 = 0;
  local_c0 = 0;
  FUN_7ff67415857c(local_11c,0,0x3c);
  cVar1 = RegisterCraftJob__Initialize(&local_158,&local_170,&local_168);
  if ((cVar1 != '\0') &&
     ((cVar1 = (**(code **)(local_158 + 8))(&local_158,local_174), cVar1 == '\0' ||
      (cVar1 = (**(code **)(local_158 + 0x10))(&local_158,local_174), cVar1 == '\0')))) {
    RegisterCraftJob__ReplyFailure(&local_158,&local_170,local_174);
  }
  if (puVar2 != (undefined8 *)0x0) {
    (**(code **)*puVar2)(puVar2);
  }
  local_180 = L"HandleCacheGame_RegisterCraftReq";
  local_188 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x175a,L"[%s], %s; <END PACKET HANDLER>");
  local_158 = &DAT_7ff6741cf220;
  if (local_c0 != 0) {
    FUN_7ff674081210(local_c0,L"PropertyTransactionJobContext.cpp",0x6f4);
    local_c0 = 0;
  }
  local_158 = &DAT_7ff6741cf0a0;
  if (local_148 != (undefined8 *)0x0) {
    FUN_7ff674081210(local_148,L"PropertyTransactionJobContext.cpp",0x42);
  }
  return 1;
}



// ===== sub_67E80  HandleCacheGame_TakeCraftReq  size=845 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_TakeCraftReq(longlong param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 *puVar2;
  undefined1 auStack_158 [32];
  wchar_t *local_138;
  wchar_t *local_130;
  char local_128 [4];
  undefined2 local_124 [2];
  longlong local_120;
  undefined8 *local_118 [2];
  undefined *local_108;
  undefined4 local_100;
  undefined8 *local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined8 local_e0;
  undefined4 local_d8;
  longlong local_d0;
  undefined8 local_c8;
  undefined *local_b8;
  undefined8 local_b0;
  undefined4 local_a8;
  longlong local_a0;
  undefined4 local_98;
  undefined *local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined4 local_78;
  undefined4 local_5c;
  undefined2 local_58;
  undefined4 local_54;
  ulonglong local_48;
  
  local_c8 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_158;
  local_130 = L"HandleCacheGame_TakeCraftReq";
  local_138 = L"cache packet handler";
  local_120 = param_1;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1761,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_128[0] = '\0';
  puVar2 = *(undefined8 **)(param_1 + 0xf0);
  local_118[0] = puVar2;
  if (puVar2 == (undefined8 *)0x0) {
    local_88 = 0;
    local_80 = 0;
    local_78 = 0;
    local_90 = &DAT_7ff67419ea30;
    local_5c = 0xffffffff;
    local_b0 = 0;
    local_a8 = 0;
    local_a0 = 0;
    local_98 = 0;
    local_b8 = &DAT_7ff6741df6c0;
    local_58 = 0;
    local_54 = 0;
    puVar2 = (undefined8 *)FUN_7ff674134750(param_1,&local_b8);
    local_b8 = &DAT_7ff6741f2320;
    local_118[0] = puVar2;
    if (local_a0 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))
                (DAT_7ff67421fd50,local_a0,L"source\\PacketUtil.cpp",0x12e);
    }
  }
  cVar1 = FragmentPacketConcatenater__Add___failed__add_failed(puVar2,param_2,local_128);
  if (cVar1 == '\0') {
    local_130 = L"HandleCacheGame_TakeCraftReq";
    local_138 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x176d,L"[%s], %s; invalid packet from peer");
    (**(code **)*puVar2)(puVar2);
    local_130 = L"HandleCacheGame_TakeCraftReq";
    local_138 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",6000,L"[%s], %s; <END PACKET HANDLER>");
    return 1;
  }
  if (local_128[0] == '\0') {
    local_130 = L"HandleCacheGame_TakeCraftReq";
    local_138 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1776,L"[%s], %s; <END PACKET HANDLER>");
    return 1;
  }
  local_124[0] = 1;
  local_108 = &DAT_7ff6741cf0a0;
  local_100 = 0x15;
  local_f8 = (undefined8 *)0x0;
  local_f8 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x28,L"PropertyTransactionJobContext.cpp");
  if (local_f8 == (undefined8 *)0x0) {
    local_f8 = (undefined8 *)0x0;
  }
  else {
    *(undefined4 *)((longlong)local_f8 + 0xc) = 1;
    *(undefined4 *)(local_f8 + 1) = 10;
    local_f8[2] = 0;
    *local_f8 = &DAT_7ff6741c6ae0;
    local_f8[3] = 0;
    *(undefined4 *)(local_f8 + 4) = 0;
    *(undefined2 *)((longlong)local_f8 + 0x24) = 1;
  }
  local_108 = &DAT_7ff6741cf238;
  local_f0 = 0;
  local_e8 = 0;
  local_e0 = 0;
  local_d8 = 0;
  local_d0 = 0;
  cVar1 = TakeCraftJob__Initialize(&local_108,&local_120,local_118);
  if ((cVar1 != '\0') &&
     ((cVar1 = (**(code **)(local_108 + 8))(&local_108,local_124), cVar1 == '\0' ||
      (cVar1 = (**(code **)(local_108 + 0x10))(&local_108,local_124), cVar1 == '\0')))) {
    TakeCraftJob__ReplyFailure(&local_108,&local_120,local_124);
  }
  if (puVar2 != (undefined8 *)0x0) {
    (**(code **)*puVar2)(puVar2);
  }
  local_130 = L"HandleCacheGame_TakeCraftReq";
  local_138 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1787,L"[%s], %s; <END PACKET HANDLER>");
  local_108 = &DAT_7ff6741cf238;
  if (local_d0 != 0) {
    FUN_7ff674081210(local_d0,L"PropertyTransactionJobContext.cpp",0x7a2);
    local_d0 = 0;
  }
  local_108 = &DAT_7ff6741cf0a0;
  if (local_f8 != (undefined8 *)0x0) {
    FUN_7ff674081210(local_f8,L"PropertyTransactionJobContext.cpp",0x42);
  }
  return 1;
}



// ===== sub_681D0  HandleCacheGame_AbortCraftReq  size=330 =====

undefined8 HandleCacheGame_AbortCraftReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 local_res8;
  undefined8 local_res10;
  undefined2 local_res18 [8];
  undefined8 uVar2;
  undefined *local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  
  uVar2 = 0xfffffffffffffffe;
  local_res8 = param_1;
  local_res10 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x178e,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_AbortCraftReq",0xfffffffffffffffe);
  local_res18[0] = 1;
  local_40 = &DAT_7ff6741c3d50;
  local_38 = 0;
  local_30 = 0;
  local_28 = 0;
  cVar1 = AbortCraftJob__Initialize(&local_40,&local_res10);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1796,L"[%s], %s; <END PACKET HANDLER>",
                     L"cache packet handler",L"HandleCacheGame_AbortCraftReq",uVar2);
    return 0;
  }
  cVar1 = (**(code **)(local_40 + 8))(&local_40,local_res18);
  if ((cVar1 == '\0') ||
     (cVar1 = (**(code **)(local_40 + 0x10))(&local_40,local_res18), cVar1 == '\0')) {
    AbortCraftJob__ReplyFailure(&local_40,&local_res8,local_res18);
  }
  else {
    AbortCraftJob__ReplySuccess(&local_40,&local_res8);
  }
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x179f,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_AbortCraftReq");
  return 1;
}



// ===== sub_68320  HandleCacheGame_JoinCraftUnionReq  size=330 =====

undefined8 HandleCacheGame_JoinCraftUnionReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 local_res8;
  undefined8 local_res10;
  undefined2 local_res18 [8];
  undefined8 uVar2;
  undefined *local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined2 local_28;
  
  uVar2 = 0xfffffffffffffffe;
  local_res8 = param_1;
  local_res10 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x17a6,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_JoinCraftUnionReq",0xfffffffffffffffe);
  local_res18[0] = 1;
  local_40 = &DAT_7ff6741c3d08;
  local_38 = 0;
  local_30 = 0;
  local_28 = 0;
  cVar1 = JoinCraftUnionJob__Initialize(&local_40,&local_res10);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x17ae,L"[%s], %s; <END PACKET HANDLER>",
                     L"cache packet handler",L"HandleCacheGame_JoinCraftUnionReq",uVar2);
    return 0;
  }
  cVar1 = (**(code **)(local_40 + 8))(&local_40,local_res18);
  if ((cVar1 == '\0') ||
     (cVar1 = (**(code **)(local_40 + 0x10))(&local_40,local_res18), cVar1 == '\0')) {
    JoinCraftUnionJob__ReplyFailure(&local_40,&local_res8,local_res18);
  }
  else {
    JoinCraftUnionJob__ReplySuccess(&local_40,&local_res8);
  }
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x17b7,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_JoinCraftUnionReq");
  return 1;
}



// ===== sub_68470  HandleCacheGame_LeaveCraftUnionReq  size=329 =====

undefined8 HandleCacheGame_LeaveCraftUnionReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 local_res8;
  undefined8 local_res10;
  undefined2 local_res18 [8];
  undefined8 uVar2;
  undefined *local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined1 local_28;
  
  uVar2 = 0xfffffffffffffffe;
  local_res8 = param_1;
  local_res10 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x17bd,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_LeaveCraftUnionReq",0xfffffffffffffffe)
  ;
  local_res18[0] = 1;
  local_40 = &DAT_7ff6741c3d20;
  local_38 = 0;
  local_30 = 0;
  local_28 = 0;
  cVar1 = LeaveCraftUnionJob__Initialize(&local_40,&local_res10);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x17c5,L"[%s], %s; <END PACKET HANDLER>",
                     L"cache packet handler",L"HandleCacheGame_LeaveCraftUnionReq",uVar2);
    return 0;
  }
  cVar1 = (**(code **)(local_40 + 8))(&local_40,local_res18);
  if ((cVar1 == '\0') ||
     (cVar1 = (**(code **)(local_40 + 0x10))(&local_40,local_res18), cVar1 == '\0')) {
    LeaveCraftUnionJob__ReplyFailure(&local_40,&local_res8,local_res18);
  }
  else {
    LeaveCraftUnionJob__ReplySuccess(&local_40,&local_res8);
  }
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x17ce,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_LeaveCraftUnionReq");
  return 1;
}



// ===== sub_685C0  HandleCacheGame_RecoverUncompletedCraftReq  size=330 =====

undefined8 HandleCacheGame_RecoverUncompletedCraftReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined8 local_res8;
  undefined8 local_res10;
  undefined2 local_res18 [8];
  undefined8 uVar2;
  undefined *local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined2 local_28;
  
  uVar2 = 0xfffffffffffffffe;
  local_res8 = param_1;
  local_res10 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x17d4,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_RecoverUncompletedCraftReq",
                   0xfffffffffffffffe);
  local_res18[0] = 1;
  local_40 = &DAT_7ff6741c3d68;
  local_38 = 0;
  local_30 = 0;
  local_28 = 0;
  cVar1 = RecoverUncompletedCraftJob__Initialize(&local_40,&local_res10);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x17dc,L"[%s], %s; <END PACKET HANDLER>",
                     L"cache packet handler",L"HandleCacheGame_RecoverUncompletedCraftReq",uVar2);
    return 0;
  }
  cVar1 = (**(code **)(local_40 + 8))(&local_40,local_res18);
  if ((cVar1 == '\0') ||
     (cVar1 = (**(code **)(local_40 + 0x10))(&local_40,local_res18), cVar1 == '\0')) {
    RecoverUncompletedCraftJob__ReplyFailure(&local_40,&local_res8,local_res18);
  }
  else {
    RecoverUncompletedCraftJob__ReplySuccess(&local_40,&local_res8);
  }
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x17e5,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_RecoverUncompletedCraftReq");
  return 1;
}



// ===== sub_68710  HandleCacheGame_TencentLoadGuildMemberListReq  size=975 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_TencentLoadGuildMemberListReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_1a8 [32];
  wchar_t *local_188;
  wchar_t *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined4 local_168;
  short local_158 [2];
  undefined2 local_154 [2];
  longlong local_150;
  undefined8 local_148 [2];
  undefined4 local_138;
  undefined8 local_130;
  undefined4 local_128 [2];
  undefined **local_120;
  undefined8 local_118;
  undefined8 local_110;
  undefined8 local_108;
  undefined *local_100;
  undefined2 local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined *local_e0;
  undefined8 local_d8;
  undefined8 local_d0;
  undefined4 local_a4;
  undefined4 local_40;
  ulonglong local_38;
  
  local_130 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_1a8;
  local_180 = L"HandleCacheGame_TencentLoadGuildMemberListReq";
  local_188 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x17ee,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_154[0] = 0;
  local_158[0] = 1;
  FUN_7ff674108d60(&local_150);
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff67418cf68,local_154,local_148);
  if (sVar2 == 0) {
    local_180 = L"HandleCacheGame_TencentLoadGuildMemberListReq";
    local_188 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x17f7,L"[%s], %s; failed to decompose packet");
    local_158[0] = 2;
  }
  else {
    local_170 = CONCAT44(local_170._4_4_,local_138);
    local_178 = local_148[0];
    local_180 = L"HandleCacheGame_TencentLoadGuildMemberListReq";
    local_188 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x17fb,
                     L"[%s], %s; decomposed packet, guildId:0x%I64X, loadedGuildMemberCount:%d");
    cVar1 = (**(code **)(local_150 + 8))(&local_150,local_158);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_150 + 0x10))(&local_150,local_158), cVar1 != '\0')) {
      local_118 = 0;
      local_120 = (undefined **)0x0;
      local_110 = 0;
      local_108 = 0;
      local_100 = &DAT_7ff6741df6a8;
      local_f0 = 0;
      local_e8 = 0;
      local_d8 = 0;
      local_d0 = 0;
      local_e0 = &DAT_7ff67419e9b0;
      local_a4 = 0xffffffff;
      local_40 = 0xffffffff;
      local_128[0] = 0;
      local_f8 = 0x139;
      FUN_7ff674096fd0(&local_e0,"hiqCqchhhshchq;",2);
      local_120 = &local_100;
      FUN_7ff674132240(&local_120,&local_e0);
      sVar2 = FUN_7ff674097190(local_128,1,local_148[0]);
      if (sVar2 == 0) {
        local_170 = CONCAT44(local_170._4_4_,local_138);
        local_178 = local_148[0];
        local_180 = L"HandleCacheGame_TencentLoadGuildMemberListReq";
        local_188 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1805,
                         L"[%s], %s; failed to compose guild member list packet, guildId:0x%I64X, loadedGuildMemberCount:%d"
                        );
      }
      else {
        cVar1 = Tencent_LoadGuildMemberListJob__ComposeResponsePacket(&local_150,local_128);
        if (cVar1 != '\0') {
          if (local_120 != (undefined **)0x0) {
            (**(code **)(*local_120 + 8))(local_120,local_118);
          }
          FUN_7ff674134550(param_1,&local_120);
          local_170 = CONCAT44(local_170._4_4_,local_138);
          local_178 = local_148[0];
          local_180 = L"HandleCacheGame_TencentLoadGuildMemberListReq";
          local_188 = L"cache packet handler";
          FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x1812,
                           L"[%s], %s; sent load guild member list success ack, guildId:0x%I64X, loadedGuildMemberCount:%d"
                          );
          FUN_7ff674132010(&local_120);
          local_180 = L"HandleCacheGame_TencentLoadGuildMemberListReq";
          local_188 = L"cache packet handler";
          FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1815,L"[%s], %s; <END PACKET HANDLER>");
          goto LAB_7ff6740e8aab;
        }
        local_170 = CONCAT44(local_170._4_4_,local_138);
        local_178 = local_148[0];
        local_180 = L"HandleCacheGame_TencentLoadGuildMemberListReq";
        local_188 = L"cache packet handler";
        FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x180b,
                         L"[%s], %s; failed to compose guild member list packet, guildId:0x%I64X, loadedGuildMemberCount:%d"
                        );
      }
      local_158[0] = 2;
      FUN_7ff674132010(&local_120);
    }
  }
  local_188 = (wchar_t *)CONCAT44(local_188._4_4_,(int)local_158[0]);
  FUN_7ff674134520(param_1,&DAT_7ff67418d0c4,0x13a,local_148[0]);
  local_168 = local_138;
  local_170 = local_148[0];
  local_178 = CONCAT44(local_178._4_4_,(int)local_158[0]);
  local_180 = L"HandleCacheGame_TencentLoadGuildMemberListReq";
  local_188 = L"cache packet handler";
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x181a,
                   L"[%s], %s; sent load guild member list failure ack, failReason:%d, guildId:0x%I64X, loadedGuildMemberCount:%d"
                  );
  local_180 = L"HandleCacheGame_TencentLoadGuildMemberListReq";
  local_188 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x181c,L"[%s], %s; <END PACKET HANDLER>");
LAB_7ff6740e8aab:
  FUN_7ff674108e50(&local_150);
  return 1;
}



// ===== sub_68F10  HandleCacheGame_TencentRetrieveCharacterQQIDReq  size=912 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_TencentRetrieveCharacterQQIDReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_9b8 [32];
  wchar_t *local_998;
  wchar_t *local_990;
  undefined1 *local_988;
  undefined8 *local_980;
  undefined8 *local_978;
  undefined1 *local_970;
  undefined8 local_968;
  short local_958 [2];
  undefined2 local_954 [2];
  undefined8 local_950;
  undefined *local_948;
  undefined1 *local_940;
  undefined8 local_938;
  undefined8 local_930;
  undefined8 local_928;
  undefined8 local_920;
  undefined8 local_918;
  undefined8 local_910;
  undefined8 local_908;
  undefined8 local_900;
  undefined2 local_8f8;
  undefined1 *local_8f0;
  undefined8 local_8e8;
  undefined1 local_8e0 [202];
  undefined1 local_816 [2002];
  undefined1 local_44;
  ulonglong local_38;
  
  local_950 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_9b8;
  local_990 = L"HandleCacheGame_TencentRetrieveCharacterQQIDReq";
  local_998 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1856,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_954[0] = 0;
  local_958[0] = 1;
  local_948 = &DAT_7ff6741c3db0;
  local_940 = (undefined1 *)0x0;
  local_8f0 = (undefined1 *)0x0;
  local_8e8 = 0;
  local_44 = 0;
  local_938 = 0;
  local_930 = 0;
  local_928 = 0;
  local_920 = 0;
  local_918 = 0;
  local_910 = 0;
  local_908 = 0;
  local_900 = 0;
  local_8f8 = 0;
  FUN_7ff67415857c(local_8e0,0,0xca);
  FUN_7ff67415857c(local_816,0,0x7d2);
  local_970 = (undefined1 *)0x3e9;
  local_978 = (undefined8 *)local_816;
  local_980 = (undefined8 *)0x65;
  local_988 = local_8e0;
  local_990 = (wchar_t *)0x21;
  local_998 = (wchar_t *)&local_938;
  sVar2 = FUN_7ff674132ab0(param_2,"hqsss",local_954,&local_940);
  if (sVar2 == 0) {
    local_990 = L"HandleCacheGame_TencentRetrieveCharacterQQIDReq";
    local_998 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1862,L"[%s], %s; failed to decompose packet");
    local_958[0] = 2;
  }
  else {
    local_970 = (undefined1 *)local_8e8;
    local_978 = (undefined8 *)local_8f0;
    local_980 = &local_938;
    local_988 = local_940;
    local_990 = L"HandleCacheGame_TencentRetrieveCharacterQQIDReq";
    local_998 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1866,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, characterName:%s, pcId:0x%I64X, qqId:0x%I64X"
                    );
    cVar1 = (**(code **)(local_948 + 8))(&local_948,local_958);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_948 + 0x10))(&local_948,local_958), cVar1 != '\0')) {
      local_980 = (undefined8 *)local_8e8;
      local_988 = local_816;
      local_990 = (wchar_t *)local_8e0;
      local_998 = (wchar_t *)&local_938;
      FUN_7ff674134520(param_1,"hqsssq",0x13f,local_940);
      local_970 = (undefined1 *)local_8e8;
      local_978 = (undefined8 *)local_8f0;
      local_980 = &local_938;
      local_988 = local_940;
      local_990 = L"HandleCacheGame_TencentRetrieveCharacterQQIDReq";
      local_998 = L"cache packet handler";
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x186c,
                       L"[%s], %s; sent retrieve character info success ack, gameTid:0x%I64X, characterName:%s, pcId:0x%I64X, qqId:0x%I64X"
                      );
      local_990 = L"HandleCacheGame_TencentRetrieveCharacterQQIDReq";
      local_998 = L"cache packet handler";
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x186e,L"[%s], %s; <END PACKET HANDLER>");
      return 1;
    }
  }
  local_990 = (wchar_t *)CONCAT44(local_990._4_4_,(int)local_958[0]);
  local_998 = (wchar_t *)&local_938;
  FUN_7ff674134520(param_1,&DAT_7ff67419d494,0x140,local_940);
  local_968 = local_8e8;
  local_970 = local_8f0;
  local_978 = &local_938;
  local_980 = (undefined8 *)local_940;
  local_988 = (undefined1 *)CONCAT44(local_988._4_4_,(int)local_958[0]);
  local_990 = L"HandleCacheGame_TencentRetrieveCharacterQQIDReq";
  local_998 = L"cache packet handler";
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x1873,
                   L"[%s], %s; sent retrieve character info failure ack, failReason:%d, gameTid:0x%I64X, characterName:%s, pcId:0x%I64X, qqId:0x%I64X"
                  );
  local_990 = L"HandleCacheGame_TencentRetrieveCharacterQQIDReq";
  local_998 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1875,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_692A0  HandleCacheGame_TencentCreateGuildReq  size=1330 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 HandleCacheGame_TencentCreateGuildReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_2f8 [32];
  wchar_t *local_2d8;
  wchar_t *local_2d0;
  char *local_2c8;
  char *local_2c0;
  undefined8 local_2b8;
  undefined8 *local_2b0;
  undefined8 *local_2a8;
  undefined1 *local_2a0;
  undefined8 *local_298;
  undefined8 *local_290;
  undefined4 *local_288;
  undefined4 *local_280;
  undefined8 *local_278;
  undefined8 local_270;
  undefined8 local_268;
  short local_258 [2];
  undefined2 local_254 [2];
  undefined8 local_250;
  undefined *local_248;
  char *local_240;
  undefined8 local_238;
  char local_230;
  char local_22f;
  undefined1 local_22e [70];
  undefined8 local_1e8 [37];
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0 [8];
  undefined8 local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined2 local_50;
  undefined8 local_48 [2];
  ulonglong local_38;
  
  local_250 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_2f8;
  local_2d0 = L"HandleCacheGame_TencentCreateGuildReq";
  local_2d8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x187b,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_254[0] = 0;
  local_258[0] = 1;
  local_240 = (char *)0x0;
  FUN_7ff67415857c(&local_238,0,0x1a8);
  local_90 = 0;
  local_88 = 0;
  local_80 = 0;
  local_78 = 0;
  local_70 = 0;
  local_68 = 0;
  local_60 = 0;
  local_58 = 0;
  local_50 = 0;
  local_248 = &DAT_7ff67419edb8;
  local_48[0] = 0;
  local_278 = local_48;
  local_280 = local_b0;
  local_288 = &local_b4;
  local_290 = (undefined8 *)&local_b8;
  local_298 = (undefined8 *)&local_bc;
  local_2a0 = (undefined1 *)0x21;
  local_2a8 = &local_90;
  local_2b0 = local_1e8;
  local_2b8 = 0x21;
  local_2c0 = local_22e;
  local_2c8 = &local_22f;
  local_2d0 = (wchar_t *)&local_230;
  local_2d8 = (wchar_t *)&local_238;
  sVar2 = FUN_7ff674132ab0(param_2,"hqqccsqsiiiiq",local_254,&local_240);
  if (sVar2 == 0) {
    local_2d0 = L"HandleCacheGame_TencentCreateGuildReq";
    local_2d8 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x188f,L"[%s], %s; failed to decompose packet");
    local_258[0] = 2;
  }
  else {
    local_270 = local_48[0];
    local_278 = (undefined8 *)CONCAT44(local_278._4_4_,local_b0[0]);
    local_280 = (undefined4 *)CONCAT44(local_280._4_4_,local_b4);
    local_288 = (undefined4 *)CONCAT44(local_288._4_4_,local_b8);
    local_290 = (undefined8 *)CONCAT44(local_290._4_4_,local_bc);
    local_298 = &local_90;
    local_2a0 = (undefined1 *)local_1e8[0];
    local_2a8 = (undefined8 *)local_22e;
    local_2b0 = (undefined8 *)CONCAT44(local_2b0._4_4_,(int)local_22f);
    local_2b8 = CONCAT44(local_2b8._4_4_,(int)local_230);
    local_2c0 = (char *)local_238;
    local_2c8 = local_240;
    local_2d0 = L"HandleCacheGame_TencentCreateGuildReq";
    local_2d8 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1893,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, guildType:%d, faction:%d, guildName:%s, guildLeaderPcId:0x%I64X, guildLeaderName:%s, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d, qqId:0x%I64X"
                    );
    cVar1 = (**(code **)(local_248 + 8))(&local_248,local_258);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_248 + 0x10))(&local_248,local_258), cVar1 != '\0')) {
      local_2a8 = (undefined8 *)local_48[0];
      local_2b0 = &local_90;
      local_2b8 = local_1e8[0];
      local_2c0 = local_22e;
      local_2c8 = (char *)CONCAT44(local_2c8._4_4_,(int)local_22f);
      local_2d0 = (wchar_t *)CONCAT44(local_2d0._4_4_,(int)local_230);
      local_2d8 = (wchar_t *)local_238;
      FUN_7ff674134520(param_1,"hqqccsqsq",0x142,local_240);
      local_270 = local_48[0];
      local_278 = (undefined8 *)CONCAT44(local_278._4_4_,local_b0[0]);
      local_280 = (undefined4 *)CONCAT44(local_280._4_4_,local_b4);
      local_288 = (undefined4 *)CONCAT44(local_288._4_4_,local_b8);
      local_290 = (undefined8 *)CONCAT44(local_290._4_4_,local_bc);
      local_298 = &local_90;
      local_2a0 = (undefined1 *)local_1e8[0];
      local_2a8 = (undefined8 *)local_22e;
      local_2b0 = (undefined8 *)CONCAT44(local_2b0._4_4_,(int)local_22f);
      local_2b8 = CONCAT44(local_2b8._4_4_,(int)local_230);
      local_2c0 = (char *)local_238;
      local_2c8 = local_240;
      local_2d0 = L"HandleCacheGame_TencentCreateGuildReq";
      local_2d8 = L"cache packet handler";
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x1899,
                       L"[%s], %s; sent create guild success ack, gameTid:0x%I64X, guildId:0x%I64X, guildType:%d, faction:%d, guildName:%s, guildLeaderPcId:0x%I64X, guildLeaderName:%s, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d, qqId:0x%I64X"
                      );
      local_2d0 = L"HandleCacheGame_TencentCreateGuildReq";
      local_2d8 = L"cache packet handler";
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x189b,L"[%s], %s; <END PACKET HANDLER>");
      return 1;
    }
  }
  local_2a0 = (undefined1 *)CONCAT44(local_2a0._4_4_,(int)local_258[0]);
  local_2a8 = (undefined8 *)local_48[0];
  local_2b0 = &local_90;
  local_2b8 = local_1e8[0];
  local_2c0 = local_22e;
  local_2d0 = (wchar_t *)CONCAT44(local_2d0._4_4_,(int)local_230);
  local_2d8 = (wchar_t *)local_238;
  local_2c8._0_4_ = (int)local_22f;
  FUN_7ff674134520(param_1,"hqqccsqsqE",0x143,local_240);
  local_268 = local_48[0];
  local_270 = CONCAT44(local_270._4_4_,local_b0[0]);
  local_278 = (undefined8 *)CONCAT44(local_278._4_4_,local_b4);
  local_280 = (undefined4 *)CONCAT44(local_280._4_4_,local_b8);
  local_288 = (undefined4 *)CONCAT44(local_288._4_4_,local_bc);
  local_290 = &local_90;
  local_298 = (undefined8 *)local_1e8[0];
  local_2a0 = local_22e;
  local_2a8 = (undefined8 *)CONCAT44(local_2a8._4_4_,(int)local_22f);
  local_2b0 = (undefined8 *)CONCAT44(local_2b0._4_4_,(int)local_230);
  local_2b8 = local_238;
  local_2c0 = local_240;
  local_2c8 = (char *)CONCAT44(local_2c8._4_4_,(int)local_258[0]);
  local_2d0 = L"HandleCacheGame_TencentCreateGuildReq";
  local_2d8 = L"cache packet handler";
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x18a0,
                   L"[%s], %s; sent create guild failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, guildType:%d, faction:%d, guildName:%s, guildLeaderPcId:0x%I64X, guildLeaderName:%s, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d, qqId:0x%I64X"
                  );
  local_2d0 = L"HandleCacheGame_TencentCreateGuildReq";
  local_2d8 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x18a2,L"[%s], %s; <END PACKET HANDLER>");
  return 1;
}



// ===== sub_697E0  HandleCacheGame_TencentJoinGuildReq  size=866 =====

undefined8 HandleCacheGame_TencentJoinGuildReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [4];
  undefined2 local_res20 [4];
  undefined2 *puVar3;
  undefined8 uVar4;
  undefined4 uVar5;
  longlong lVar6;
  undefined8 uVar7;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffff70;
  undefined8 uVar9;
  undefined4 uVar10;
  undefined8 in_stack_ffffffffffffff80;
  undefined8 uVar11;
  undefined4 uVar12;
  undefined *local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined8 local_48;
  undefined2 local_40;
  undefined8 local_38 [2];
  
  uVar12 = (undefined4)((ulonglong)in_stack_ffffffffffffff80 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffff70 >> 0x20);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x18a8,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_TencentJoinGuildReq");
  local_res20[0] = 0;
  local_res18[0] = 1;
  local_58 = 0;
  local_50 = 0;
  local_48 = 0;
  local_40 = 0;
  local_60 = &DAT_7ff67419edd0;
  local_38[0] = 0;
  lVar6 = (longlong)&local_40 + 1;
  puVar3 = &local_40;
  sVar2 = FUN_7ff674132ab0(param_2,"hqqqcQq",local_res20,&local_58,&local_50,&local_48,puVar3,lVar6,
                           local_38);
  uVar5 = (undefined4)((ulonglong)puVar3 >> 0x20);
  uVar8 = (undefined4)((ulonglong)lVar6 >> 0x20);
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x18b6,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_TencentJoinGuildReq");
    local_res18[0] = 2;
  }
  else {
    uVar9 = CONCAT44(uVar10,(int)(char)local_40);
    uVar4 = local_58;
    uVar7 = local_50;
    uVar11 = local_38[0];
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x18ba,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d, joinType:%d, qqId:0x%I64X"
                     ,L"cache packet handler",L"HandleCacheGame_TencentJoinGuildReq",local_58,
                     local_50,local_48,uVar9,(int)local_40._1_1_,local_38[0]);
    uVar12 = (undefined4)((ulonglong)uVar11 >> 0x20);
    uVar5 = (undefined4)((ulonglong)uVar4 >> 0x20);
    uVar8 = (undefined4)((ulonglong)uVar7 >> 0x20);
    uVar10 = (undefined4)((ulonglong)uVar9 >> 0x20);
    cVar1 = (**(code **)(local_60 + 8))(&local_60,local_res18);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_60 + 0x10))(&local_60,local_res18), cVar1 != '\0')) {
      FUN_7ff674134520(param_1,"hqqqcQq",0x145,local_58,local_50,local_48,
                       CONCAT44(uVar5,(int)(char)local_40),CONCAT44(uVar8,(int)local_40._1_1_),
                       local_38[0]);
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x18c0,
                       L"[%s], %s; sent join guild success ack, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d, joinType:%d, qqId:0x%I64X"
                       ,L"cache packet handler",L"HandleCacheGame_TencentJoinGuildReq",local_58,
                       local_50,local_48,CONCAT44(uVar10,(int)(char)local_40),(int)local_40._1_1_,
                       local_38[0]);
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x18c2,L"[%s], %s; <END PACKET HANDLER>",
                       L"cache packet handler",L"HandleCacheGame_TencentJoinGuildReq");
      return 1;
    }
  }
  FUN_7ff674134520(param_1,"hqqqcQqE",0x146,local_58,local_50,local_48,
                   CONCAT44(uVar5,(int)(char)local_40),CONCAT44(uVar8,(int)local_40._1_1_),
                   local_38[0],CONCAT44(uVar10,(int)local_res18[0]));
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x18c7,
                   L"[%s], %s; sent join guild failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d, joinType:%d, qqId:0x%I64X"
                   ,L"cache packet handler",L"HandleCacheGame_TencentJoinGuildReq",
                   (int)local_res18[0],local_58,local_50,local_48,(int)(char)local_40,
                   CONCAT44(uVar12,(int)local_40._1_1_),local_38[0]);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x18c9,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_TencentJoinGuildReq");
  return 1;
}



// ===== sub_69B50  HandleCacheGame_TencentBindingQQGroupReq  size=808 =====

undefined8 HandleCacheGame_TencentBindingQQGroupReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [4];
  undefined2 local_res20 [4];
  char *pcVar3;
  undefined8 uVar4;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffff78;
  undefined8 uVar6;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar9;
  undefined8 uVar8;
  undefined *local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined8 local_48;
  undefined8 local_40;
  char local_38 [16];
  
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffff78 >> 0x20);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x18cf,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_TencentBindingQQGroupReq");
  local_res20[0] = 0;
  local_res18[0] = 1;
  local_60 = &DAT_7ff6741c3dc8;
  local_58 = 0;
  local_50 = 0;
  local_48 = 0;
  local_40 = 0;
  local_38[0] = '\0';
  pcVar3 = local_38;
  sVar2 = FUN_7ff674132ab0(param_2,"hqqqqc",local_res20,&local_58,&local_50,&local_48,&local_40,
                           pcVar3);
  uVar5 = (undefined4)((ulonglong)pcVar3 >> 0x20);
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x18dc,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_TencentBindingQQGroupReq");
    local_res18[0] = 2;
  }
  else {
    uVar8 = CONCAT44(uVar9,(int)local_38[0]);
    uVar4 = local_50;
    uVar6 = local_48;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x18e0,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, qqGroupId:0x%I64X, linkReason:%d"
                     ,L"cache packet handler",L"HandleCacheGame_TencentBindingQQGroupReq",local_58,
                     local_50,local_48,local_40,uVar8);
    uVar5 = (undefined4)((ulonglong)uVar4 >> 0x20);
    uVar9 = (undefined4)((ulonglong)uVar8 >> 0x20);
    uVar7 = (undefined4)((ulonglong)uVar6 >> 0x20);
    cVar1 = (**(code **)(local_60 + 8))(&local_60,local_res18);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_60 + 0x10))(&local_60,local_res18), cVar1 != '\0')) {
      FUN_7ff674134520(param_1,"hqqqqc",0x148,local_58,local_50,local_48,local_40,
                       CONCAT44(uVar5,(int)local_38[0]));
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x18e6,
                       L"[%s], %s; sent link qq group success ack, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, qqGroupId:0x%I64X, linkReason:%d"
                       ,L"cache packet handler",L"HandleCacheGame_TencentBindingQQGroupReq",local_58
                       ,local_50,local_48,local_40,CONCAT44(uVar9,(int)local_38[0]));
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x18e8,L"[%s], %s; <END PACKET HANDLER>",
                       L"cache packet handler",L"HandleCacheGame_TencentBindingQQGroupReq");
      return 1;
    }
  }
  FUN_7ff674134520(param_1,"hqqqqcE",0x149,local_58,local_50,local_48,local_40,
                   CONCAT44(uVar5,(int)local_38[0]),CONCAT44(uVar7,(int)local_res18[0]));
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x18ed,
                   L"[%s], %s; sent link qq group failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, qqGroupId:0x%I64X, linkReason:%d"
                   ,L"cache packet handler",L"HandleCacheGame_TencentBindingQQGroupReq",
                   (int)local_res18[0],local_58,local_50,local_48,local_40,(int)local_38[0]);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x18ef,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_TencentBindingQQGroupReq");
  return 1;
}



// ===== sub_69E80  HandleCacheGame_TencentUnbindingQQGroupReq  size=753 =====

undefined8 HandleCacheGame_TencentUnbindingQQGroupReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [4];
  undefined2 local_res20 [4];
  undefined8 in_stack_ffffffffffffff80;
  undefined8 uVar3;
  undefined4 uVar4;
  undefined *local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined8 local_30;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffff80 >> 0x20);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x18f5,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_TencentUnbindingQQGroupReq");
  local_res20[0] = 0;
  local_res18[0] = 1;
  local_50 = &DAT_7ff6741c3de0;
  local_48 = 0;
  local_40 = 0;
  local_38 = 0;
  local_30 = 0;
  sVar2 = FUN_7ff674132ab0(param_2,"hqqqq",local_res20,&local_48,&local_40,&local_38,&local_30);
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1901,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",L"HandleCacheGame_TencentUnbindingQQGroupReq");
    local_res18[0] = 2;
  }
  else {
    uVar3 = local_40;
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1905,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, qqGroupId:0x%I64X"
                     ,L"cache packet handler",L"HandleCacheGame_TencentUnbindingQQGroupReq",local_48
                     ,local_40,local_38,local_30);
    uVar4 = (undefined4)((ulonglong)uVar3 >> 0x20);
    cVar1 = (**(code **)(local_50 + 8))(&local_50,local_res18);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_50 + 0x10))(&local_50,local_res18), cVar1 != '\0')) {
      FUN_7ff674134520(param_1,"hqqqq",0x14b,local_48,local_40,local_38,local_30);
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x190b,
                       L"[%s], %s; sent unlink qq group success ack, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, qqGroupId:0x%I64X"
                       ,L"cache packet handler",L"HandleCacheGame_TencentUnbindingQQGroupReq",
                       local_48,local_40,local_38,local_30);
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x190d,L"[%s], %s; <END PACKET HANDLER>",
                       L"cache packet handler",L"HandleCacheGame_TencentUnbindingQQGroupReq");
      return 1;
    }
  }
  FUN_7ff674134520(param_1,"hqqqqE",0x14c,local_48,local_40,local_38,local_30,
                   CONCAT44(uVar4,(int)local_res18[0]));
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x1912,
                   L"[%s], %s; sent unlink qq group failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, qqGroupId:0x%I64X"
                   ,L"cache packet handler",L"HandleCacheGame_TencentUnbindingQQGroupReq",
                   (int)local_res18[0],local_48,local_40,local_38,local_30);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1914,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",L"HandleCacheGame_TencentUnbindingQQGroupReq");
  return 1;
}



// ===== sub_6A180  HandleCacheGame_TencentChangeQQGroupMemberBindingStatusReq  size=715 =====

undefined8
HandleCacheGame_TencentChangeQQGroupMemberBindingStatusReq(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  short local_res18 [4];
  undefined2 local_res20 [4];
  char *pcVar3;
  undefined4 uVar4;
  undefined8 in_stack_ffffffffffffff70;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffff80;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar7;
  undefined *local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined8 local_48;
  char local_40 [8];
  undefined8 local_38;
  
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffff70 >> 0x20);
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffff80 >> 0x20);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x191a,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"cache packet handler",
                   L"HandleCacheGame_TencentChangeQQGroupMemberBindingStatusReq");
  local_res20[0] = 0;
  local_res18[0] = 1;
  local_60 = &DAT_7ff6741c3df8;
  local_58 = 0;
  local_50 = 0;
  local_48 = 0;
  local_40[0] = '\0';
  local_38 = 0;
  pcVar3 = local_40;
  sVar2 = FUN_7ff674132ab0(param_2,"hqqqc",local_res20,&local_58,&local_50,&local_48,pcVar3);
  uVar4 = (undefined4)((ulonglong)pcVar3 >> 0x20);
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0x1926,L"[%s], %s; failed to decompose packet",
                     L"cache packet handler",
                     L"HandleCacheGame_TencentChangeQQGroupMemberBindingStatusReq");
    local_res18[0] = 2;
  }
  else {
    cVar1 = (**(code **)(local_60 + 8))(&local_60,local_res18);
    if ((cVar1 != '\0') &&
       (cVar1 = (**(code **)(local_60 + 0x10))(&local_60,local_res18), cVar1 != '\0')) {
      FUN_7ff674134520(param_1,"hqqqcq",0x14e,local_58,local_50,local_48,
                       CONCAT44(uVar4,(int)local_40[0]),local_38);
      FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x192f,
                       L"[%s], %s; sent change qq message subscription success ack, gameTid:0x%I64X, qqId:0x%I64X, qqGroupId:0x%I64X, messageSubscription:%d, guildId:0x%I64X"
                       ,L"cache packet handler",
                       L"HandleCacheGame_TencentChangeQQGroupMemberBindingStatusReq",local_58,
                       local_50,local_48,CONCAT44(uVar6,(int)local_40[0]),local_38);
      FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1931,L"[%s], %s; <END PACKET HANDLER>",
                       L"cache packet handler",
                       L"HandleCacheGame_TencentChangeQQGroupMemberBindingStatusReq");
      return 1;
    }
  }
  FUN_7ff674134520(param_1,"hqqqcE",0x14f,local_58,local_50,local_48,
                   CONCAT44(uVar4,(int)local_40[0]),CONCAT44(uVar5,(int)local_res18[0]));
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0x1936,
                   L"[%s], %s; sent change qq message subscription failure ack, failReason:%d, gameTid:0x%I64X, qqId:0x%I64X, qqGroupId:0x%I64X, messageSubscription:%d, guildId:0x%I64X"
                   ,L"cache packet handler",
                   L"HandleCacheGame_TencentChangeQQGroupMemberBindingStatusReq",(int)local_res18[0]
                   ,local_58,local_50,local_48,CONCAT44(uVar7,(int)local_40[0]),local_38);
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1938,L"[%s], %s; <END PACKET HANDLER>",
                   L"cache packet handler",
                   L"HandleCacheGame_TencentChangeQQGroupMemberBindingStatusReq");
  return 1;
}



// ===== sub_6C560  HandleCacheGateHello  size=1225 =====

undefined8 HandleCacheGateHello(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  short sVar2;
  longlong *plVar3;
  longlong lVar4;
  int iVar5;
  longlong *plVar6;
  undefined8 uVar7;
  wchar_t *pwVar8;
  int iVar9;
  short local_res18 [4];
  short local_res20 [4];
  undefined4 uVar10;
  short local_28 [2];
  undefined2 local_24 [6];
  
  FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0x24,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"economy packet handler",L"HandleCacheGateHello");
  plVar6 = (longlong *)0x0;
  local_24[0] = 0;
  local_28[0] = 0;
  local_res20[0] = 0;
  local_res18[0] = 0;
  sVar2 = FUN_7ff674132ab0(param_2,&DAT_7ff6741a014c,local_24,local_28,local_res20,local_res18);
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x33,L"[%s], %s; failed to decompose packet",
                     L"economy packet handler",L"HandleCacheGateHello");
    sVar2 = 2;
  }
  else {
    iVar9 = (int)local_res20[0];
    iVar5 = (int)local_res18[0];
    FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0x37,
                     L"[%s], %s; decomposed packet, cache-gate-packet-version:%d, economy-common-packet-version:%d, wid:%d"
                     ,L"economy packet handler",L"HandleCacheGateHello",(int)local_28[0],iVar9,iVar5
                    );
    if (((local_28[0] < 1) || (local_res20[0] < 1)) || (local_res18[0] < 1)) {
      FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x3d,
                       L"[%s], %s; invalid parameter, cache-gate-packet-version:%d, economy-common-packet-version:%d, wid:%d"
                       ,L"economy packet handler",L"HandleCacheGateHello",(int)local_28[0],
                       (int)local_res20[0],(int)local_res18[0]);
      sVar2 = 4;
    }
    else {
      if (local_28[0] == 4) {
        if (local_res20[0] == 10) {
          sVar2 = local_res18[0];
          cVar1 = FUN_7ff6741303c0(*(undefined8 *)(DAT_7ff6742205a0 + 0x800));
          if (cVar1 == '\0') {
            FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x50,
                             L"[%s], %s; no such world id, wid:%d",L"economy packet handler",
                             L"HandleCacheGateHello",(int)sVar2,iVar9,iVar5);
            sVar2 = 6;
          }
          else {
            plVar3 = (longlong *)
                     (**(code **)(*DAT_7ff67421fd50 + 0x18))
                               (DAT_7ff67421fd50,0x30,L"EconomySessionHandler.cpp");
            if (plVar3 != (longlong *)0x0) {
              plVar3[2] = 0;
              plVar3[3] = 0;
              *(undefined2 *)(plVar3 + 4) = 0;
              *(undefined4 *)((longlong)plVar3 + 0xc) = 1;
              *(short *)(plVar3 + 5) = local_res18[0];
              *(undefined4 *)(plVar3 + 1) = 10;
              *plVar3 = (longlong)&DAT_7ff6741a47c0;
              plVar6 = plVar3;
            }
            cVar1 = EconomyChannelManager__AddEconomyChannel
                              (*(undefined8 *)(DAT_7ff6742205a0 + 0x898),plVar6);
            if (cVar1 != '\0') {
              (**(code **)(*plVar6 + 0x20))(plVar6,param_1);
              FUN_7ff674081210(plVar6,L"EconomySessionHandler.cpp",0x69);
              FUN_7ff674134520(param_1,&DAT_7ff6741885fc,2);
              FUN_7ff674131d20(3,L"EconomySessionHandler.cpp",0x6c,
                               L"[%s], %s; sent hello success ack, wid:%d",L"economy packet handler"
                               ,L"HandleCacheGateHello",(int)local_res18[0]);
              FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0x6e,L"[%s], %s; <END PACKET HANDLER>"
                               ,L"economy packet handler",L"HandleCacheGateHello");
              return 1;
            }
            lVar4 = EconomyChannelManager__GetEconomyChannel
                              (*(undefined8 *)(DAT_7ff6742205a0 + 0x898),local_res18[0]);
            if (lVar4 == 0) {
              FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x62,
                               L"[%s], %s; failed to add economy channel, wid:%d",
                               L"economy packet handler",L"HandleCacheGateHello",(int)local_res18[0]
                              );
              sVar2 = 2;
            }
            else {
              FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x5b,
                               L"[%s], %s; economy channel duplication; kick old economy channel, wid:%d"
                               ,L"economy packet handler",L"HandleCacheGateHello",
                               (int)local_res18[0]);
              EconomyChannelManager__RemoveEconomyChannel
                        (*(undefined8 *)(DAT_7ff6742205a0 + 0x898),local_res18[0]);
              FUN_7ff67413f500(lVar4);
              FUN_7ff674081210(lVar4,L"EconomySessionHandler.cpp",0x5e);
              sVar2 = 7;
            }
          }
          goto LAB_7ff6740ec97c;
        }
        uVar10 = 10;
        pwVar8 = 
        L"[%s], %s; economy common packet version is not same, request version:%d, my version:%d";
        uVar7 = 0x49;
        sVar2 = local_res20[0];
      }
      else {
        pwVar8 = 
        L"[%s], %s; cache gate packet version is not same, request version:%d, my version:%d";
        uVar7 = 0x44;
        uVar10 = 4;
        sVar2 = local_28[0];
      }
      FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",uVar7,pwVar8,L"economy packet handler",
                       L"HandleCacheGateHello",(int)sVar2,uVar10,iVar5);
      sVar2 = 5;
    }
  }
LAB_7ff6740ec97c:
  iVar5 = (int)sVar2;
  FUN_7ff674134520(param_1,&DAT_7ff674192ed8,3,iVar5);
  iVar9 = (int)local_res18[0];
  FUN_7ff674131d20(3,L"EconomySessionHandler.cpp",0x73,
                   L"[%s], %s; sent hello failure ack, wid:%d, failReason:%d",
                   L"economy packet handler",L"HandleCacheGateHello",iVar9,iVar5);
  if (plVar6 != (longlong *)0x0) {
    FUN_7ff674081210(plVar6,L"EconomySessionHandler.cpp",0x76);
  }
  FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0x78,L"[%s], %s; <END PACKET HANDLER>",
                   L"economy packet handler",L"HandleCacheGateHello",iVar9,iVar5);
  return 0;
}



// ===== sub_6CA30  HandleCacheGateHelloOk  size=74 =====

ulonglong HandleCacheGateHelloOk(undefined8 param_1,longlong param_2)

{
  ulonglong uVar1;
  
  uVar1 = FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x7e,
                           L"[%s], %s; invalid rely command, command:%d",L"economy packet handler",
                           L"HandleCacheGateHelloOk",(int)*(short *)(*(longlong *)(param_2 + 8) + 2)
                          );
  return uVar1 & 0xffffffffffffff00;
}



// ===== sub_6CA80  HandleCacheGateHelloFail  size=74 =====

ulonglong HandleCacheGateHelloFail(undefined8 param_1,longlong param_2)

{
  ulonglong uVar1;
  
  uVar1 = FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x84,
                           L"[%s], %s; invalid rely command, command:%d",L"economy packet handler",
                           L"HandleCacheGateHelloFail",
                           (int)*(short *)(*(longlong *)(param_2 + 8) + 2));
  return uVar1 & 0xffffffffffffff00;
}



// ===== sub_6CD90  HandleCacheGateFragmentRelay  size=1012 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined1 HandleCacheGateFragmentRelay(longlong param_1,undefined8 param_2)

{
  ushort uVar1;
  char cVar2;
  undefined1 uVar3;
  ushort uVar4;
  undefined8 *puVar5;
  longlong lVar6;
  undefined8 uVar7;
  wchar_t *pwVar8;
  undefined1 auStack_198 [32];
  wchar_t *local_178;
  wchar_t *local_170;
  undefined8 *local_168;
  short *local_160;
  longlong local_158;
  uint local_150;
  undefined8 local_148;
  undefined8 local_140;
  uint local_138;
  undefined8 local_130;
  int local_128;
  undefined4 local_120;
  char local_118 [4];
  short local_114 [2];
  ushort local_110;
  ushort local_10e [3];
  undefined8 local_108;
  ushort local_100;
  ushort local_fe [3];
  undefined8 local_f8;
  ushort local_f0 [4];
  undefined8 local_e8;
  undefined *local_e0;
  char *local_d8;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined8 local_c0;
  undefined *local_b8;
  undefined8 local_b0;
  undefined4 local_a8;
  longlong local_a0;
  undefined4 local_98;
  undefined *local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined4 local_78;
  undefined4 local_5c;
  undefined2 local_58;
  undefined4 local_54;
  ulonglong local_48;
  
  local_c0 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_198;
  local_118[0] = '\0';
  puVar5 = *(undefined8 **)(param_1 + 0xf0);
  if (puVar5 == (undefined8 *)0x0) {
    local_88 = 0;
    local_80 = 0;
    local_78 = 0;
    local_90 = &DAT_7ff67419ea30;
    local_5c = 0xffffffff;
    local_b0 = 0;
    local_a8 = 0;
    local_a0 = 0;
    local_98 = 0;
    local_b8 = &DAT_7ff6741df6c0;
    local_58 = 0;
    local_54 = 0;
    puVar5 = (undefined8 *)FUN_7ff674134750(param_1,&local_b8);
    local_b8 = &DAT_7ff6741f2320;
    if (local_a0 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))
                (DAT_7ff67421fd50,local_a0,L"source\\PacketUtil.cpp",0x12e);
      local_a0 = 0;
    }
  }
  cVar2 = FragmentPacketConcatenater__Add___failed__add_failed(puVar5,param_2,local_118);
  if (cVar2 == '\0') {
    pwVar8 = L"[%s], %s; concatenate fragment packet fail";
    uVar7 = 0xba;
LAB_7ff6740ece88:
    local_170 = L"HandleCacheGateFragmentRelay";
    local_178 = L"economy packet handler";
    FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",uVar7,pwVar8);
    (**(code **)*puVar5)(puVar5);
    uVar3 = 0;
  }
  else {
    if (local_118[0] != '\0') {
      (**(code **)(puVar5[5] + 8))(puVar5 + 5,"hihhqhqh",2);
      local_160 = local_114;
      local_168 = &local_e8;
      local_170 = (wchar_t *)local_f0;
      local_178 = (wchar_t *)&local_f8;
      cVar2 = FUN_7ff67413acb0(puVar5,6,&local_100,local_fe);
      if (cVar2 == '\0') {
        pwVar8 = L"[%s], %s; decompose fail";
        uVar7 = 0xc9;
        goto LAB_7ff6740ece88;
      }
      local_140 = CONCAT44(local_140._4_4_,(int)local_114[0]);
      local_148 = local_e8;
      local_150 = (uint)local_f0[0];
      local_158 = local_f8;
      local_160 = (short *)CONCAT44(local_160._4_4_,(uint)local_fe[0]);
      local_170 = L"HandleCacheGateFragmentRelay";
      local_178 = L"economy packet handler";
      local_168._0_4_ = (uint)local_100;
      FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0xce,
                       L"[%s], %s; recv relay, relay-from:%d, relay-to:%d, relay-tid:%I64u, relay-hint:%u, relay-reserved:%I64d, command:%d"
                      );
      if (*(longlong *)(&DAT_7ff674217060 + (longlong)local_114[0] * 8) != 0) {
        (**(code **)puVar5[5])(puVar5 + 5);
        uVar3 = (**(code **)(&DAT_7ff674217060 + (longlong)local_114[0] * 8))(param_1,puVar5);
        (**(code **)*puVar5)(puVar5);
        return uVar3;
      }
      local_168._0_4_ = (uint)local_114[0];
      local_170 = L"HandleCacheGateFragmentRelay";
      local_178 = L"economy packet handler";
      FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0xd1,L"[%s], %s; invalid command, command:%d")
      ;
      local_d8 = "hhhqhqhhhq";
      local_d0 = 10;
      local_cc = 7;
      local_e0 = &DAT_7ff67419e9f0;
      local_c8 = 0x1a;
      local_170 = (wchar_t *)&local_108;
      local_178 = (wchar_t *)local_10e;
      FUN_7ff674132b50(param_2,&local_e0,3,&local_110);
      uVar1 = local_110;
      LOCK();
      UNLOCK();
      lVar6 = DAT_7ff674220d78 + 1;
      DAT_7ff674220d78 = DAT_7ff674220d78 + 1;
      uVar4 = EconomyChannel__GetWid(param_1);
      local_130 = CONCAT44(local_130._4_4_,(int)local_114[0]);
      local_138 = 8;
      local_140 = local_108;
      local_148 = CONCAT44(local_148._4_4_,(uint)local_10e[0]);
      local_150 = (uint)local_110;
      local_158 = CONCAT44(local_158._4_4_,0x404);
      local_160 = (short *)0x0;
      local_168._0_4_ = 0x404;
      local_178 = (wchar_t *)CONCAT44(local_178._4_4_,(uint)uVar1);
      local_170 = (wchar_t *)lVar6;
      FUN_7ff674134520(param_1,"hhhqhqhhhqEh",4,(uint)uVar4);
      local_128 = (int)local_114[0];
      local_120 = 8;
      local_130 = local_108;
      local_138 = (uint)local_10e[0];
      local_140 = CONCAT44(local_140._4_4_,(uint)local_110);
      local_148 = 0;
      local_150 = 0x404;
      local_160 = (short *)CONCAT44(local_160._4_4_,(uint)uVar1);
      local_168 = (undefined8 *)CONCAT44(local_168._4_4_,(uint)uVar4);
      local_170 = L"HandleCacheGateFragmentRelay";
      local_178 = L"economy packet handler";
      local_158 = lVar6;
      FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0xdd,
                       L"[%s], %s; send fail, relay-from:%d, relay-to:%d, relay-tid:%I64u, relay-hint:%u, relay-reserved:%I64d, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u, fail-command:%d, reason:%d"
                      );
      (**(code **)*puVar5)(puVar5);
    }
    uVar3 = 1;
  }
  return uVar3;
}



// ===== sub_6D290  HandleCacheEconomyHelloReq  size=74 =====

undefined8 HandleCacheEconomyHelloReq(undefined8 param_1,longlong param_2)

{
  FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x114,L"[%s], %s; invalid economy command, cmd:%d"
                   ,L"economy packet handler",L"HandleCacheEconomyHelloReq",
                   (int)*(short *)(*(longlong *)(param_2 + 8) + 2));
  return 1;
}



// ===== sub_6D2E0  HandleCacheEconomyPingReq  size=1208 =====

undefined8 HandleCacheEconomyPingReq(longlong param_1,undefined8 param_2)

{
  ushort uVar1;
  short sVar2;
  uint uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  ulonglong uVar6;
  uint uVar7;
  undefined8 local_res18;
  undefined8 in_stack_ffffffffffffff58;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffff60;
  undefined4 uVar10;
  undefined8 uVar9;
  undefined4 uVar11;
  undefined8 in_stack_ffffffffffffff68;
  undefined4 uVar13;
  ulonglong uVar12;
  undefined8 in_stack_ffffffffffffff70;
  ulonglong uVar14;
  undefined4 uVar15;
  undefined8 in_stack_ffffffffffffff78;
  undefined4 uVar17;
  ulonglong uVar16;
  undefined8 uVar18;
  ulonglong uVar19;
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar21;
  undefined8 uVar20;
  ushort local_58;
  ushort local_56 [3];
  undefined8 local_50;
  undefined *local_48;
  char *local_40;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  
  uVar15 = (undefined4)((ulonglong)in_stack_ffffffffffffff70 >> 0x20);
  uVar17 = (undefined4)((ulonglong)in_stack_ffffffffffffff78 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffff58 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffff60 >> 0x20);
  uVar13 = (undefined4)((ulonglong)in_stack_ffffffffffffff68 >> 0x20);
  uVar21 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0x11a,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"economy packet handler",L"HandleCacheEconomyPingReq");
  local_40 = "hhhqhqhhhqq";
  local_38 = 0xb;
  local_34 = 7;
  local_48 = &DAT_7ff67419e9f0;
  local_res18 = 0;
  local_30 = 0x1a;
  uVar1 = EconomyChannel__GetWid(param_1);
  if (uVar1 == 0) {
    uVar4 = *(undefined8 *)(param_1 + 0x68);
    FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x124,
                     L"[%s], %s; wrong economy channel; invalid world id, sessionId:0x%I64X, portId:%u, sessionIndex:%u"
                     ,L"economy packet handler",L"HandleCacheEconomyPingReq",uVar4,
                     CONCAT44(uVar10,(int)((ulonglong)uVar4 >> 0x20)),CONCAT44(uVar13,(int)uVar4));
    uVar4 = 0x125;
LAB_7ff6740ed3c2:
    FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",uVar4,L"[%s], %s; <END PACKET HANDLER>",
                     L"economy packet handler",L"HandleCacheEconomyPingReq");
    return 1;
  }
  sVar2 = FUN_7ff674132b50(param_2,&local_48,3,&local_58,local_56,&local_50);
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x12a,L"[%s], %s; failed to decompose packet",
                     L"economy packet handler",L"HandleCacheEconomyPingReq");
    uVar4 = 299;
    goto LAB_7ff6740ed3c2;
  }
  uVar9 = CONCAT44(uVar10,(uint)local_56[0]);
  uVar5 = CONCAT44(uVar8,(uint)local_58);
  uVar4 = local_50;
  FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0x12e,
                   L"[%s], %s; decomposed economy header packet, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u"
                   ,L"economy packet handler",L"HandleCacheEconomyPingReq",uVar5,uVar9,local_50);
  LOCK();
  UNLOCK();
  uVar6 = DAT_7ff674220d78 + 1;
  uVar7 = (uint)local_58;
  if ((int)(short)uVar1 == (uint)local_56[0]) {
    DAT_7ff674220d78 = DAT_7ff674220d78 + 1;
    sVar2 = FUN_7ff674132b50(param_2,&local_48,1,&local_res18);
    if (sVar2 != 0) {
      uVar8 = 0x7ff6;
      FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0x13d,
                       L"[%s], %s; decomposed packet, pingSeq:%I64u",L"economy packet handler",
                       L"HandleCacheEconomyPingReq",local_res18,uVar9,uVar4);
      uVar10 = 0;
      FUN_7ff674134520(param_1,"hhhqhqhhhqq",4,(uint)uVar1,CONCAT44(uVar8,uVar7),uVar6,0x408,0,0x408
                       ,CONCAT44(uVar15,(uint)local_58),CONCAT44(uVar17,(uint)local_56[0]),local_50,
                       local_res18);
      uVar3 = (uint)local_56[0];
      uVar19 = (ulonglong)local_58;
      uVar18 = 0;
      uVar16 = 0x408;
      uVar12 = (ulonglong)uVar7;
      uVar9 = CONCAT44(uVar10,(uint)uVar1);
      uVar4 = local_res18;
      FUN_7ff674131d20(3,L"EconomySessionHandler.cpp",0x141,
                       L"[%s], %s; sent ping success ack, pingSeq:%I64u, relay-from:%d, relay-to:%d, relay-tid:%I64u, relay-hint:%u, relay-reserved:%I64d, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u"
                       ,L"economy packet handler",L"HandleCacheEconomyPingReq",local_res18,uVar9,
                       uVar12,uVar6,0x408,0,uVar19,uVar3,local_50);
      uVar5 = 0x143;
      goto LAB_7ff6740ed75a;
    }
    uVar8 = 0x7ff6;
    FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x139,L"[%s], %s; failed to decompose packet",
                     L"economy packet handler",L"HandleCacheEconomyPingReq",uVar5,uVar9,uVar4);
    uVar10 = (undefined4)((ulonglong)uVar5 >> 0x20);
    uVar13 = (undefined4)((ulonglong)uVar4 >> 0x20);
    sVar2 = 2;
  }
  else {
    uVar18 = CONCAT44(uVar15,(uint)local_56[0]);
    uVar9 = CONCAT44((int)((ulonglong)uVar4 >> 0x20),(uint)local_58);
    uVar5 = CONCAT44((int)((ulonglong)uVar5 >> 0x20),(int)(short)uVar1);
    uVar8 = 0x7ff6;
    DAT_7ff674220d78 = DAT_7ff674220d78 + 1;
    uVar4 = local_50;
    FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x133,
                     L"[%s], %s; invalid destination world, sessionWid:%d, requestWid:%d, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u"
                     ,L"economy packet handler",L"HandleCacheEconomyPingReq",uVar5,local_56[0],uVar9
                     ,uVar18,local_50);
    uVar10 = (undefined4)((ulonglong)uVar5 >> 0x20);
    uVar13 = (undefined4)((ulonglong)uVar9 >> 0x20);
    uVar15 = (undefined4)((ulonglong)uVar18 >> 0x20);
    uVar17 = (undefined4)((ulonglong)uVar4 >> 0x20);
    sVar2 = 4;
  }
  uVar11 = 0;
  FUN_7ff674134520(param_1,"hhhqhqhhhqqE",4,(uint)uVar1,CONCAT44(uVar8,uVar7),uVar6,
                   CONCAT44(uVar10,0x409),0,CONCAT44(uVar13,0x409),CONCAT44(uVar15,(uint)local_58),
                   CONCAT44(uVar17,(uint)local_56[0]),local_50,local_res18,(int)sVar2);
  uVar20 = CONCAT44(uVar21,(uint)local_56[0]);
  uVar3 = (uint)local_58;
  uVar19 = 0;
  uVar18 = 0x409;
  uVar14 = (ulonglong)uVar7;
  uVar12 = (ulonglong)(uint)uVar1;
  uVar9 = CONCAT44(uVar11,(int)sVar2);
  uVar4 = local_res18;
  uVar16 = uVar6;
  FUN_7ff674131d20(3,L"EconomySessionHandler.cpp",0x148,
                   L"[%s], %s; sent ping failure ack, pingSeq:%I64u, failReason:%d, relay-from:%d, relay-to:%d, relay-tid:%I64u, relay-hint:%u, relay-reserved:%I64d, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u"
                   ,L"economy packet handler",L"HandleCacheEconomyPingReq",local_res18,uVar9,uVar12,
                   uVar14,uVar6,0x409,0,uVar3,uVar20,local_50);
  uVar5 = 0x14a;
  uVar6 = uVar14;
  local_50 = uVar20;
LAB_7ff6740ed75a:
  FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",uVar5,L"[%s], %s; <END PACKET HANDLER>",
                   L"economy packet handler",L"HandleCacheEconomyPingReq",uVar4,uVar9,uVar12,uVar6,
                   uVar16,uVar18,uVar19,uVar3,local_50);
  return 1;
}



// ===== sub_6D7A0  HandleCacheEconomyRemovePawnReq  size=1735 =====

undefined8 HandleCacheEconomyRemovePawnReq(longlong param_1,undefined8 param_2)

{
  ushort uVar1;
  char cVar2;
  ushort uVar3;
  short sVar4;
  uint uVar5;
  undefined8 uVar6;
  ulonglong uVar7;
  int local_res20 [2];
  undefined8 in_stack_fffffffffffffef8;
  undefined4 uVar12;
  char *pcVar8;
  longlong lVar9;
  undefined8 uVar10;
  ulonglong uVar11;
  undefined8 in_stack_ffffffffffffff00;
  undefined4 uVar14;
  longlong *plVar13;
  undefined4 uVar15;
  undefined8 in_stack_ffffffffffffff08;
  longlong lVar16;
  undefined4 uVar18;
  ulonglong uVar17;
  undefined8 in_stack_ffffffffffffff10;
  ulonglong uVar19;
  undefined8 in_stack_ffffffffffffff18;
  longlong lVar20;
  undefined4 uVar22;
  undefined8 uVar21;
  ulonglong uVar23;
  undefined8 in_stack_ffffffffffffff30;
  undefined4 uVar25;
  longlong lVar24;
  undefined8 in_stack_ffffffffffffff40;
  undefined4 uVar26;
  undefined8 in_stack_ffffffffffffff48;
  undefined4 uVar27;
  undefined8 in_stack_ffffffffffffff50;
  undefined4 uVar29;
  longlong lVar28;
  undefined8 in_stack_ffffffffffffff58;
  undefined4 uVar31;
  longlong lVar30;
  ushort local_98;
  ushort local_96 [3];
  longlong local_90;
  undefined *local_88;
  char *local_80;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  longlong local_68;
  ushort local_60 [4];
  longlong local_58;
  char local_50 [8];
  longlong local_48 [2];
  
  uVar22 = (undefined4)((ulonglong)in_stack_ffffffffffffff10 >> 0x20);
  uVar15 = (undefined4)((ulonglong)in_stack_ffffffffffffff18 >> 0x20);
  uVar12 = (undefined4)((ulonglong)in_stack_fffffffffffffef8 >> 0x20);
  uVar14 = (undefined4)((ulonglong)in_stack_ffffffffffffff00 >> 0x20);
  uVar18 = (undefined4)((ulonglong)in_stack_ffffffffffffff08 >> 0x20);
  uVar25 = (undefined4)((ulonglong)in_stack_ffffffffffffff30 >> 0x20);
  uVar27 = (undefined4)((ulonglong)in_stack_ffffffffffffff48 >> 0x20);
  uVar31 = (undefined4)((ulonglong)in_stack_ffffffffffffff58 >> 0x20);
  uVar26 = (undefined4)((ulonglong)in_stack_ffffffffffffff40 >> 0x20);
  uVar29 = (undefined4)((ulonglong)in_stack_ffffffffffffff50 >> 0x20);
  FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0x150,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"economy packet handler",L"HandleCacheEconomyRemovePawnReq");
  local_68 = 0;
  local_80 = "hhhqhqhhhqhqqcq";
  local_60[0] = 0;
  local_58 = 0;
  local_50[0] = '\0';
  local_48[0] = 0;
  local_88 = &DAT_7ff67419e9f0;
  local_78 = 0xf;
  local_74 = 7;
  local_70 = 0x1a;
  uVar3 = EconomyChannel__GetWid(param_1);
  if (uVar3 == 0) {
    uVar6 = *(undefined8 *)(param_1 + 0x68);
    FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x15a,
                     L"[%s], %s; wrong economy channel; invalid world id, sessionId:0x%I64X, portId:%u, sessionIndex:%u"
                     ,L"economy packet handler",L"HandleCacheEconomyRemovePawnReq",uVar6,
                     CONCAT44(uVar14,(int)((ulonglong)uVar6 >> 0x20)),CONCAT44(uVar18,(int)uVar6));
    uVar6 = 0x15b;
LAB_7ff6740ed88d:
    FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",uVar6,L"[%s], %s; <END PACKET HANDLER>",
                     L"economy packet handler",L"HandleCacheEconomyRemovePawnReq");
    return 1;
  }
  sVar4 = FUN_7ff674132b50(param_2,&local_88,3,&local_98,local_96,&local_90);
  if (sVar4 == 0) {
    FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x160,L"[%s], %s; failed to decompose packet",
                     L"economy packet handler",L"HandleCacheEconomyRemovePawnReq");
    uVar6 = 0x161;
    goto LAB_7ff6740ed88d;
  }
  uVar6 = CONCAT44(uVar12,(uint)local_98);
  lVar9 = local_90;
  FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0x164,
                   L"[%s], %s; decomposed economy header packet, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u"
                   ,L"economy packet handler",L"HandleCacheEconomyRemovePawnReq",uVar6,
                   CONCAT44(uVar14,(uint)local_96[0]),local_90);
  uVar1 = local_98;
  LOCK();
  UNLOCK();
  uVar5 = (uint)(short)uVar3;
  uVar7 = DAT_7ff674220d78 + 1;
  if (uVar5 == local_96[0]) {
    plVar13 = local_48;
    pcVar8 = local_50;
    DAT_7ff674220d78 = DAT_7ff674220d78 + 1;
    sVar4 = FUN_7ff674132b50(param_2,&local_88,5,local_60,&local_58,&local_68,pcVar8,plVar13);
    if (sVar4 == 0) {
      uVar12 = 0x7ff6;
      FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x173,L"[%s], %s; failed to decompose packet",
                       L"economy packet handler",L"HandleCacheEconomyRemovePawnReq",pcVar8,plVar13,
                       lVar9);
      uVar14 = (undefined4)((ulonglong)pcVar8 >> 0x20);
      uVar18 = (undefined4)((ulonglong)lVar9 >> 0x20);
      sVar4 = 2;
    }
    else {
      uVar6 = CONCAT44(uVar22,(int)local_50[0]);
      uVar12 = 0x7ff6;
      lVar9 = local_68;
      lVar16 = local_58;
      lVar20 = local_48[0];
      FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0x177,
                       L"[%s], %s; decomposed packet, pawnId:0x%I64X, pawnOwnerWid:%d, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X"
                       ,L"economy packet handler",L"HandleCacheEconomyRemovePawnReq",local_68,
                       (int)(short)local_60[0],local_58,uVar6,local_48[0]);
      uVar14 = (undefined4)((ulonglong)lVar9 >> 0x20);
      if (uVar3 == local_60[0]) {
        if ((((local_58 < 1) || (local_68 < 1)) || (6 < (byte)(local_50[0] - 1U))) ||
           (local_48[0] < 1)) {
          uVar6 = CONCAT44((int)((ulonglong)uVar6 >> 0x20),(int)local_50[0]);
          uVar12 = 0x7ff6;
          lVar9 = local_68;
          lVar16 = local_58;
          lVar20 = local_48[0];
          FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x183,
                           L"[%s], %s; invalid parameter, pawnId:0x%I64X, pawnOwnerWid:%d, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X"
                           ,L"economy packet handler",L"HandleCacheEconomyRemovePawnReq",local_68,
                           (int)(short)local_60[0],local_58,uVar6,local_48[0]);
          uVar14 = (undefined4)((ulonglong)lVar9 >> 0x20);
          uVar18 = (undefined4)((ulonglong)lVar16 >> 0x20);
          uVar22 = (undefined4)((ulonglong)uVar6 >> 0x20);
          uVar15 = (undefined4)((ulonglong)lVar20 >> 0x20);
          sVar4 = 10;
        }
        else {
          local_res20[0] = 0;
          cVar2 = CacheDB__RemovePawn(local_res20,&local_68);
          uVar22 = (undefined4)((ulonglong)lVar20 >> 0x20);
          uVar18 = (undefined4)((ulonglong)lVar16 >> 0x20);
          if (cVar2 != '\0') {
            uVar15 = 0;
            FUN_7ff674134520(param_1,"hhhqhqhhhq",4,(uint)uVar3,CONCAT44(uVar12,(uint)uVar1),uVar7,
                             CONCAT44(uVar14,0x40b),0,CONCAT44(uVar18,0x40b),local_98,
                             CONCAT44(uVar22,(uint)local_96[0]),local_90);
            lVar28 = CONCAT44(uVar29,(int)local_50[0]);
            lVar16 = CONCAT44(uVar26,(int)(short)local_60[0]);
            uVar5 = (uint)local_96[0];
            uVar23 = (ulonglong)local_98;
            uVar21 = 0;
            uVar19 = 0x40b;
            uVar10 = CONCAT44(uVar15,(uint)uVar1);
            uVar11 = (ulonglong)(uint)uVar3;
            lVar9 = local_68;
            lVar20 = local_58;
            lVar30 = local_48[0];
            FUN_7ff674131d20(3,L"EconomySessionHandler.cpp",0x19a,
                             L"[%s], %s; sent pawn removal success ack, relay-from:%d, relay-to:%d, relay-tid:%I64u, relay-hint:%u, relay-reserved:%I64d, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u, pawnId:0x%I64X, pawnOwnerWid:%d, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X"
                             ,L"economy packet handler",L"HandleCacheEconomyRemovePawnReq",uVar11,
                             uVar10,uVar7,0x40b,0,uVar23,uVar5,local_90,local_68,lVar16,local_58,
                             lVar28,local_48[0]);
            uVar6 = 0x19c;
            goto LAB_7ff6740ede29;
          }
          uVar21 = CONCAT44(uVar22,(int)local_50[0]);
          uVar10 = CONCAT44(uVar18,(int)(short)local_60[0]);
          uVar6 = CONCAT44(uVar14,local_res20[0]);
          uVar12 = 0x7ff6;
          lVar9 = local_58;
          FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x18a,
                           L"[%s], %s; failed to remove pawn, dbRetValue:%d, pawnId:0x%I64X, pawnOwnerWid:%d, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X"
                           ,L"economy packet handler",L"HandleCacheEconomyRemovePawnReq",uVar6,
                           local_68,uVar10,local_58,uVar21,local_48[0]);
          uVar14 = (undefined4)((ulonglong)uVar6 >> 0x20);
          uVar18 = (undefined4)((ulonglong)uVar10 >> 0x20);
          uVar22 = (undefined4)((ulonglong)lVar9 >> 0x20);
          uVar15 = (undefined4)((ulonglong)uVar21 >> 0x20);
          if (local_res20[0] == 2) {
            sVar4 = 0xb;
          }
          else {
            sVar4 = 3;
          }
        }
      }
      else {
        uVar10 = CONCAT44(uVar14,uVar5);
        uVar12 = 0x7ff6;
        FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x17b,
                         L"[%s], %s; invalid world id, sessionWid:%d, pawnOwnerWid:%d",
                         L"economy packet handler",L"HandleCacheEconomyRemovePawnReq",uVar10,
                         (int)(short)local_60[0],lVar16,uVar6,lVar20);
        uVar14 = (undefined4)((ulonglong)uVar10 >> 0x20);
        uVar18 = (undefined4)((ulonglong)lVar16 >> 0x20);
        uVar22 = (undefined4)((ulonglong)uVar6 >> 0x20);
        uVar15 = (undefined4)((ulonglong)lVar20 >> 0x20);
        sVar4 = 9;
      }
    }
  }
  else {
    uVar21 = CONCAT44(uVar22,(uint)local_96[0]);
    uVar10 = CONCAT44((int)((ulonglong)lVar9 >> 0x20),(uint)local_98);
    uVar6 = CONCAT44((int)((ulonglong)uVar6 >> 0x20),uVar5);
    uVar12 = 0x7ff6;
    DAT_7ff674220d78 = DAT_7ff674220d78 + 1;
    lVar9 = local_90;
    FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x169,
                     L"[%s], %s; invalid destination world, sessionWid:%d, requestWid:%d, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u"
                     ,L"economy packet handler",L"HandleCacheEconomyRemovePawnReq",uVar6,local_96[0]
                     ,uVar10,uVar21,local_90);
    uVar14 = (undefined4)((ulonglong)uVar6 >> 0x20);
    uVar18 = (undefined4)((ulonglong)uVar10 >> 0x20);
    uVar22 = (undefined4)((ulonglong)uVar21 >> 0x20);
    uVar15 = (undefined4)((ulonglong)lVar9 >> 0x20);
    sVar4 = 4;
  }
  uVar26 = 0;
  FUN_7ff674134520(param_1,"hhhqhqhhhqE",4,(uint)uVar3,CONCAT44(uVar12,(uint)uVar1),uVar7,
                   CONCAT44(uVar14,0x40c),0,CONCAT44(uVar18,0x40c),CONCAT44(uVar22,(uint)local_98),
                   CONCAT44(uVar15,(uint)local_96[0]),local_90,(int)sVar4);
  lVar30 = CONCAT44(uVar31,(int)local_50[0]);
  lVar20 = CONCAT44(uVar27,(int)(short)local_60[0]);
  lVar24 = CONCAT44(uVar25,(uint)local_96[0]);
  uVar5 = (uint)local_98;
  uVar23 = 0;
  uVar21 = 0x40c;
  uVar17 = (ulonglong)(uint)uVar1;
  uVar10 = CONCAT44(uVar26,(uint)uVar3);
  uVar11 = (ulonglong)(uint)(int)sVar4;
  uVar19 = uVar7;
  lVar9 = local_90;
  lVar16 = local_68;
  lVar28 = local_58;
  FUN_7ff674131d20(3,L"EconomySessionHandler.cpp",0x1a1,
                   L"[%s], %s; sent pawn removal failure ack, failReason:%d, relay-from:%d, relay-to:%d, relay-tid:%I64u, relay-hint:%u, relay-reserved:%I64d, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u, pawnId:0x%I64X, pawnOwnerWid:%d, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X"
                   ,L"economy packet handler",L"HandleCacheEconomyRemovePawnReq",uVar11,uVar10,
                   uVar17,uVar7,0x40c,0,uVar5,lVar24,local_90,local_68,lVar20,local_58,lVar30,
                   local_48[0]);
  uVar6 = 0x1a3;
  uVar7 = uVar17;
  local_90 = lVar24;
LAB_7ff6740ede29:
  FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",uVar6,L"[%s], %s; <END PACKET HANDLER>",
                   L"economy packet handler",L"HandleCacheEconomyRemovePawnReq",uVar11,uVar10,uVar7,
                   uVar19,uVar21,uVar23,uVar5,local_90,lVar9,lVar16,lVar20,lVar28,lVar30);
  return 1;
}



// ===== sub_6E4B0  HandleCacheEconomyCheckPostCapacityReq  size=1453 =====

undefined8 HandleCacheEconomyCheckPostCapacityReq(longlong param_1,undefined8 param_2)

{
  ushort uVar1;
  char cVar2;
  ushort uVar3;
  short sVar4;
  uint uVar5;
  short sVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  ulonglong uVar9;
  int local_res20 [2];
  undefined8 in_stack_ffffffffffffff38;
  undefined4 uVar10;
  undefined8 in_stack_ffffffffffffff40;
  undefined4 uVar12;
  undefined8 uVar11;
  undefined4 uVar13;
  undefined8 in_stack_ffffffffffffff48;
  undefined4 uVar16;
  longlong lVar14;
  ulonglong uVar15;
  undefined8 in_stack_ffffffffffffff50;
  undefined4 uVar18;
  ulonglong uVar17;
  undefined8 in_stack_ffffffffffffff58;
  undefined4 uVar20;
  ulonglong uVar19;
  undefined8 uVar21;
  ulonglong uVar22;
  undefined8 in_stack_ffffffffffffff78;
  undefined4 uVar24;
  undefined8 uVar23;
  undefined8 local_78;
  longlong local_70;
  ushort local_68;
  ushort local_66 [3];
  undefined8 local_60;
  undefined *local_58;
  char *local_50;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  
  uVar20 = (undefined4)((ulonglong)in_stack_ffffffffffffff58 >> 0x20);
  uVar18 = (undefined4)((ulonglong)in_stack_ffffffffffffff50 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffff38 >> 0x20);
  uVar12 = (undefined4)((ulonglong)in_stack_ffffffffffffff40 >> 0x20);
  uVar16 = (undefined4)((ulonglong)in_stack_ffffffffffffff48 >> 0x20);
  uVar24 = (undefined4)((ulonglong)in_stack_ffffffffffffff78 >> 0x20);
  FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",500,L"[%s], %s; <BEGIN PACKET HANDLER>",
                   L"economy packet handler",L"HandleCacheEconomyCheckPostCapacityReq");
  local_50 = "hhhqhqhhhqqq";
  local_48 = 0xc;
  local_44 = 7;
  local_58 = &DAT_7ff67419e9f0;
  local_78 = 0;
  local_70 = 0;
  local_40 = 0x1a;
  uVar3 = EconomyChannel__GetWid(param_1);
  if (uVar3 == 0) {
    uVar7 = *(undefined8 *)(param_1 + 0x68);
    FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x1ff,
                     L"[%s], %s; wrong economy channel; invalid world id, sessionId:0x%I64X, portId:%u, sessionIndex:%u"
                     ,L"economy packet handler",L"HandleCacheEconomyCheckPostCapacityReq",uVar7,
                     CONCAT44(uVar12,(int)((ulonglong)uVar7 >> 0x20)),CONCAT44(uVar16,(int)uVar7));
    uVar7 = 0x200;
LAB_7ff6740ee590:
    FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",uVar7,L"[%s], %s; <END PACKET HANDLER>",
                     L"economy packet handler",L"HandleCacheEconomyCheckPostCapacityReq");
    return 1;
  }
  sVar4 = FUN_7ff674132b50(param_2,&local_58,3,&local_68,local_66,&local_60);
  if (sVar4 == 0) {
    FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x205,L"[%s], %s; failed to decompose packet",
                     L"economy packet handler",L"HandleCacheEconomyCheckPostCapacityReq");
    uVar7 = 0x206;
    goto LAB_7ff6740ee590;
  }
  uVar11 = CONCAT44(uVar12,(uint)local_66[0]);
  uVar8 = CONCAT44(uVar10,(uint)local_68);
  uVar7 = local_60;
  FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0x209,
                   L"[%s], %s; decomposed economy header packet, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u"
                   ,L"economy packet handler",L"HandleCacheEconomyCheckPostCapacityReq",uVar8,uVar11
                   ,local_60);
  uVar1 = local_68;
  LOCK();
  UNLOCK();
  uVar9 = DAT_7ff674220d78 + 1;
  if ((int)(short)uVar3 == (uint)local_66[0]) {
    sVar6 = 2;
    DAT_7ff674220d78 = DAT_7ff674220d78 + 1;
    sVar4 = FUN_7ff674132b50(param_2,&local_58,2,&local_78,&local_70);
    if (sVar4 == 0) {
      uVar10 = 0x7ff6;
      FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x214,L"[%s], %s; failed to decompose packet",
                       L"economy packet handler",L"HandleCacheEconomyCheckPostCapacityReq",uVar8,
                       uVar11,uVar7);
      uVar12 = (undefined4)((ulonglong)uVar8 >> 0x20);
      uVar16 = (undefined4)((ulonglong)uVar7 >> 0x20);
    }
    else {
      uVar10 = 0x7ff6;
      uVar8 = local_78;
      FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0x218,
                       L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X",
                       L"economy packet handler",L"HandleCacheEconomyCheckPostCapacityReq",local_78,
                       local_70,uVar7);
      uVar12 = (undefined4)((ulonglong)uVar8 >> 0x20);
      if (local_70 == 0) {
        uVar10 = 0x7ff6;
        uVar8 = local_78;
        FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x21c,
                         L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X",
                         L"economy packet handler",L"HandleCacheEconomyCheckPostCapacityReq",
                         local_78,0,uVar7);
        uVar12 = (undefined4)((ulonglong)uVar8 >> 0x20);
        uVar16 = (undefined4)((ulonglong)uVar7 >> 0x20);
        sVar6 = 0xe;
      }
      else {
        uVar16 = *(undefined4 *)(*(longlong *)(DAT_7ff6742205a0 + 0x728) + 0x38);
        local_res20[0] = 0;
        cVar2 = CacheDB__CheckPostCapacity(local_res20,local_70,uVar16);
        if (cVar2 != '\0') {
          uVar16 = 0;
          FUN_7ff674134520(param_1,"hhhqhqhhhqq",4,(uint)uVar3,CONCAT44(uVar10,(uint)uVar1),uVar9,
                           CONCAT44(uVar12,0x411),0,0x411,CONCAT44(uVar18,(uint)local_68),
                           CONCAT44(uVar20,(uint)local_66[0]),local_60,local_78);
          uVar5 = (uint)local_66[0];
          uVar22 = (ulonglong)local_68;
          uVar21 = 0;
          uVar19 = 0x411;
          uVar15 = (ulonglong)(uint)uVar1;
          uVar11 = CONCAT44(uVar16,(uint)uVar3);
          uVar7 = local_78;
          FUN_7ff674131d20(3,L"EconomySessionHandler.cpp",0x236,
                           L"[%s], %s; sent post capacity check success ack, gameTid:0x%I64X, relay-from:%d, relay-to:%d, relay-tid:%I64u, relay-hint:%u, relay-reserved:%I64d, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u"
                           ,L"economy packet handler",L"HandleCacheEconomyCheckPostCapacityReq",
                           local_78,uVar11,uVar15,uVar9,0x411,0,uVar22,uVar5,local_60);
          uVar8 = 0x238;
          goto LAB_7ff6740eea1f;
        }
        uVar8 = CONCAT44(uVar18,uVar16);
        uVar7 = CONCAT44(uVar12,local_res20[0]);
        uVar10 = 0x7ff6;
        lVar14 = local_70;
        FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x225,
                         L"[%s], %s; failed to check post capacity, dbRetValue:%d, gameTid:0x%I64X, pcId:0x%I64X, maxPostCount:%d"
                         ,L"economy packet handler",L"HandleCacheEconomyCheckPostCapacityReq",uVar7,
                         local_78,local_70,uVar8);
        uVar12 = (undefined4)((ulonglong)uVar7 >> 0x20);
        uVar16 = (undefined4)((ulonglong)lVar14 >> 0x20);
        uVar18 = (undefined4)((ulonglong)uVar8 >> 0x20);
        if (local_res20[0] == 2) {
          sVar6 = 0xf;
        }
        else if (local_res20[0] == 3) {
          sVar6 = 0x10;
        }
        else {
          sVar6 = 3;
        }
      }
    }
  }
  else {
    uVar21 = CONCAT44(uVar18,(uint)local_66[0]);
    uVar11 = CONCAT44((int)((ulonglong)uVar7 >> 0x20),(uint)local_68);
    uVar8 = CONCAT44((int)((ulonglong)uVar8 >> 0x20),(int)(short)uVar3);
    uVar10 = 0x7ff6;
    DAT_7ff674220d78 = DAT_7ff674220d78 + 1;
    uVar7 = local_60;
    FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x20e,
                     L"[%s], %s; invalid destination world, sessionWid:%d, requestWid:%d, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u"
                     ,L"economy packet handler",L"HandleCacheEconomyCheckPostCapacityReq",uVar8,
                     local_66[0],uVar11,uVar21,local_60);
    uVar12 = (undefined4)((ulonglong)uVar8 >> 0x20);
    uVar16 = (undefined4)((ulonglong)uVar11 >> 0x20);
    uVar18 = (undefined4)((ulonglong)uVar21 >> 0x20);
    uVar20 = (undefined4)((ulonglong)uVar7 >> 0x20);
    sVar6 = 4;
  }
  uVar13 = 0;
  FUN_7ff674134520(param_1,"hhhqhqhhhqqE",4,(uint)uVar3,CONCAT44(uVar10,(uint)uVar1),uVar9,
                   CONCAT44(uVar12,0x412),0,CONCAT44(uVar16,0x412),CONCAT44(uVar18,(uint)local_68),
                   CONCAT44(uVar20,(uint)local_66[0]),local_60,local_78,(int)sVar6);
  uVar23 = CONCAT44(uVar24,(uint)local_66[0]);
  uVar5 = (uint)local_68;
  uVar22 = 0;
  uVar21 = 0x412;
  uVar17 = (ulonglong)(uint)uVar1;
  uVar15 = (ulonglong)(uint)uVar3;
  uVar11 = CONCAT44(uVar13,(int)sVar6);
  uVar7 = local_78;
  uVar19 = uVar9;
  FUN_7ff674131d20(3,L"EconomySessionHandler.cpp",0x23d,
                   L"[%s], %s; sent post capacity check failure ack, gameTid:0x%I64X, failReason:%d, relay-from:%d, relay-to:%d, relay-tid:%I64u, relay-hint:%u, relay-reserved:%I64d, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u"
                   ,L"economy packet handler",L"HandleCacheEconomyCheckPostCapacityReq",local_78,
                   uVar11,uVar15,uVar17,uVar9,0x412,0,uVar5,uVar23,local_60);
  uVar8 = 0x23f;
  uVar9 = uVar17;
  local_60 = uVar23;
LAB_7ff6740eea1f:
  FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",uVar8,L"[%s], %s; <END PACKET HANDLER>",
                   L"economy packet handler",L"HandleCacheEconomyCheckPostCapacityReq",uVar7,uVar11,
                   uVar15,uVar9,uVar19,uVar21,uVar22,uVar5,local_60);
  return 1;
}



// ===== sub_6EA60  HandleCacheEconomyDeliverPostReq  size=7205 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

undefined8 HandleCacheEconomyDeliverPostReq(longlong param_1,longlong param_2)

{
  longlong lVar1;
  short *psVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  code *pcVar6;
  ushort uVar7;
  ushort uVar8;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  byte bVar12;
  byte bVar13;
  byte bVar14;
  byte bVar15;
  undefined8 uVar16;
  char cVar17;
  ushort uVar18;
  short sVar19;
  undefined4 uVar20;
  ulonglong uVar21;
  undefined4 *puVar22;
  undefined4 *puVar23;
  longlong lVar24;
  undefined8 uVar25;
  ulonglong uVar26;
  uint uVar27;
  ulonglong uVar28;
  byte *pbVar29;
  undefined1 *puVar30;
  longlong lVar31;
  undefined8 uVar32;
  wchar_t *pwVar33;
  int iVar34;
  undefined1 auStack_bc8 [32];
  wchar_t *local_ba8;
  wchar_t *local_ba0;
  undefined8 local_b98;
  undefined1 *local_b90;
  undefined8 local_b88;
  short *local_b80;
  undefined8 *local_b78;
  undefined4 *local_b70;
  undefined8 local_b68;
  undefined8 local_b60;
  undefined1 *local_b58;
  undefined8 local_b50;
  ushort *local_b48;
  undefined8 *local_b40;
  undefined1 *local_b38;
  undefined8 local_b30;
  undefined1 *local_b28;
  undefined8 local_b20;
  undefined1 *local_b18;
  undefined8 local_b10;
  undefined8 local_b08;
  uint local_b00;
  uint local_af8;
  uint local_af0;
  uint local_ae8;
  uint local_ae0;
  undefined1 *local_ad8;
  undefined1 *local_ad0;
  undefined8 local_ac8;
  undefined1 *local_ac0;
  uint local_ab8;
  uint local_ab0;
  undefined1 *local_aa8;
  undefined1 *local_aa0;
  undefined8 local_a98;
  undefined1 *local_a90;
  uint local_a88;
  ushort local_a78 [4];
  ushort local_a70;
  ushort local_a6e [3];
  undefined8 local_a68;
  uint local_a60;
  longlong local_a58;
  undefined4 local_a50;
  int local_a4c;
  longlong local_a48;
  char local_a38 [8];
  undefined8 local_a30;
  undefined8 local_a28;
  undefined8 local_a20;
  byte local_a18;
  byte local_a17 [7];
  undefined8 local_a10;
  byte local_a08 [2];
  short local_a06 [3];
  undefined8 local_a00;
  undefined4 local_9f8;
  ushort local_9f4;
  ushort local_9f2;
  byte local_9f0;
  byte local_9ef;
  byte local_9ee;
  byte local_9ed;
  byte local_9ec;
  byte local_9eb;
  byte local_9ea;
  byte local_9e9;
  undefined1 local_9e8 [66];
  undefined1 local_9a6 [66];
  ushort local_964 [2];
  undefined8 local_960;
  undefined1 local_958 [66];
  undefined1 local_916 [130];
  undefined1 local_894 [2050];
  byte local_92;
  undefined1 local_91;
  undefined1 local_90;
  uint local_70;
  undefined4 *local_68;
  undefined1 local_58 [16];
  ulonglong local_48;
  
  local_48 = DAT_7ff674217020 ^ (ulonglong)&local_ad8;
  local_a58 = param_2;
  local_a48 = param_1;
  FUN_7ff67415857c(local_a38,0,0x9d8);
  uVar18 = EconomyChannel__GetWid(param_1);
  local_a78[0] = uVar18;
  if (uVar18 == 0) {
    local_b98 = *(undefined8 **)(param_1 + 0x68);
    local_b88 = (byte *)CONCAT44(local_b88._4_4_,(int)local_b98);
    local_b90 = (undefined1 *)CONCAT44(local_b90._4_4_,(int)((ulonglong)local_b98 >> 0x20));
    local_ba0 = L"HandleCacheEconomyDeliverPostReq";
    local_ba8 = L"economy packet handler";
    FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x24d,
                     L"[%s], %s; wrong economy channel; invalid world id, sessionId:0x%I64X, portId:%u, sessionIndex:%u"
                    );
    puVar30 = auStack_bc8;
    uVar32 = 1;
    goto LAB_7ff6740f065c;
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    local_ba0 = L"HandleCacheEconomyDeliverPostReq";
    local_ba8 = L"economy packet handler";
    FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x251,L"== CRASH == [%s], %s; invalid parameter"
                    );
    local_ba8 = L"HandleCacheEconomyDeliverPostReq";
    FUN_7ff674131110(L"EconomySessionHandler.cpp",0x251,L"== CRASH == [%s], %s; invalid parameter",
                     L"economy packet handler");
    puVar30 = auStack_bc8;
    uVar32 = 0;
    goto LAB_7ff6740f065c;
  }
  (**(code **)(*(longlong *)(param_2 + 0x28) + 8))
            (param_2 + 0x28,"hihhqhqhhhqqccqqochqosshqsssCQQqihqs;",8);
  *(int *)(param_2 + 0x40) = *(int *)(param_2 + 0x40) + 0x18;
  local_ba8 = (wchar_t *)&local_a68;
  local_a50 = 3;
  cVar17 = FUN_7ff67413acb0(param_2,3,&local_a70,local_a6e);
  if (cVar17 == '\0') {
    local_ba0 = L"HandleCacheEconomyDeliverPostReq";
    local_ba8 = L"economy packet handler";
    FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",599,L"[%s], %s; decompose fail");
    LOCK();
    UNLOCK();
    local_b70 = (undefined4 *)local_a68;
    local_b78 = (undefined8 *)CONCAT44(local_b78._4_4_,(uint)local_a6e[0]);
    local_b80 = (short *)CONCAT44(local_b80._4_4_,(uint)local_a70);
    local_ba8 = (wchar_t *)CONCAT44(local_ba8._4_4_,(uint)local_a70);
LAB_7ff6740eec07:
    local_ba0 = (wchar_t *)(DAT_7ff674220d78 + 1);
    DAT_7ff674220d78 = DAT_7ff674220d78 + 1;
    local_b68 = (undefined1 *)CONCAT44(local_b68._4_4_,2);
    local_b88 = (byte *)CONCAT44(local_b88._4_4_,0x415);
    local_b98 = (undefined8 *)CONCAT44(local_b98._4_4_,0x415);
    local_b90 = (undefined1 *)0x0;
    puVar30 = auStack_bc8;
    FUN_7ff674134520(param_1,"hhhqhqhhhqE",4,uVar18);
  }
  else {
    if ((int)(short)uVar18 != (uint)local_a6e[0]) {
      local_b88 = (byte *)local_a68;
      local_b90 = (undefined1 *)CONCAT44(local_b90._4_4_,(uint)local_a6e[0]);
      local_b98._0_4_ = (uint)local_a70;
      local_ba0 = L"HandleCacheEconomyDeliverPostReq";
      local_ba8 = L"economy packet handler";
      FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x260,
                       L"[%s], %s; invalid packet destination, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u"
                      );
      uVar18 = local_a70;
      LOCK();
      UNLOCK();
      local_b68._0_4_ = 4;
      local_b70 = (undefined4 *)local_a68;
      local_b78._0_4_ = (uint)local_a6e[0];
      local_b80 = (short *)CONCAT44(local_b80._4_4_,(uint)local_a70);
      local_b88._0_4_ = 0x415;
      local_b90 = (undefined1 *)0x0;
      local_b98._0_4_ = 0x415;
      lVar31 = DAT_7ff674220d78 + 1;
      uVar27 = (uint)local_a78[0];
      local_ba8 = (wchar_t *)CONCAT44(local_ba8._4_4_,(uint)local_a70);
      DAT_7ff674220d78 = DAT_7ff674220d78 + 1;
      local_ba0 = (wchar_t *)lVar31;
      FUN_7ff674134520(local_a48,"hhhqhqhhhqE",4,uVar27);
      local_b58 = (undefined1 *)local_a68;
      local_b60 = CONCAT44(local_b60._4_4_,(uint)local_a6e[0]);
      local_b68 = (undefined1 *)CONCAT44(local_b68._4_4_,(uint)local_a70);
      local_b70 = (undefined4 *)0x0;
      local_b78 = (undefined8 *)CONCAT44(local_b78._4_4_,0x415);
      local_b88 = (byte *)CONCAT44(local_b88._4_4_,(uint)uVar18);
      local_b90 = (undefined1 *)CONCAT44(local_b90._4_4_,uVar27);
      local_b98 = (undefined8 *)CONCAT44(local_b98._4_4_,4);
      local_ba0 = L"HandleCacheEconomyDeliverPostReq";
      local_ba8 = L"economy packet handler";
      local_b80 = (short *)lVar31;
      FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0x266,
                       L"[%s], %s; send relay; DeliverPostFail, failReason:%d, relay-from:%d, relay-to:%d, relay-tid:%I64u, relay-hint:%u, relay-reserved:%I64d, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u"
                      );
      puVar30 = auStack_bc8;
      uVar32 = 1;
      goto LAB_7ff6740f065c;
    }
    local_b10 = 0x401;
    local_b18 = local_894;
    local_b20 = 0x41;
    local_b28 = local_916;
    local_b30 = 0x21;
    local_b38 = local_958;
    local_b40 = &local_960;
    local_b48 = local_964;
    local_b50 = 0x21;
    local_b58 = local_9a6;
    local_b60 = 0x21;
    local_b68 = local_9e8;
    local_b70 = &local_9f8;
    local_b78 = &local_a00;
    local_b80 = local_a06;
    local_b88 = local_a08;
    local_b90 = local_58;
    local_b98 = &local_a10;
    local_ba0 = (wchar_t *)&local_a20;
    local_ba8 = (wchar_t *)local_a17;
    cVar17 = FUN_7ff67413acb0(param_2,0x11,&local_a28,&local_a18);
    if (cVar17 == '\0') {
      local_ba0 = L"HandleCacheEconomyDeliverPostReq";
      local_ba8 = L"economy packet handler";
      FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x26e,L"[%s], %s; decompose fail");
      LOCK();
      UNLOCK();
      local_b70 = (undefined4 *)local_a68;
      local_b78 = (undefined8 *)CONCAT44(local_b78._4_4_,(uint)local_a6e[0]);
      local_b80 = (short *)CONCAT44(local_b80._4_4_,(uint)local_a70);
      local_ba8 = (wchar_t *)CONCAT44(local_ba8._4_4_,(uint)local_a70);
      goto LAB_7ff6740eec07;
    }
    local_ab8 = (uint)local_92;
    local_ac0 = local_958;
    local_ac8 = local_960;
    local_ad0 = local_9a6;
    local_ad8 = local_9e8;
    local_ae0 = (uint)local_9e9;
    local_ae8 = (uint)local_9ea;
    local_af0 = (uint)local_9eb;
    local_af8 = (uint)local_9ec;
    local_b00 = (uint)local_9ed;
    local_b08._0_4_ = (uint)local_9ee;
    local_b38 = (undefined1 *)local_a00;
    local_b50 = local_a10;
    local_b68 = (undefined1 *)local_a20;
    local_b70 = (undefined4 *)local_a28;
    local_b78 = (undefined8 *)local_a30;
    local_b88 = (byte *)local_a68;
    local_ba0 = L"HandleCacheEconomyDeliverPostReq";
    local_ba8 = L"economy packet handler";
    local_b10._0_4_ = (uint)local_9ef;
    local_b18._0_4_ = (uint)local_9f0;
    local_b20._0_4_ = (uint)local_9f2;
    local_b28._0_4_ = (uint)local_9f4;
    local_b40._0_4_ = (int)local_a06[0];
    local_b48._0_4_ = (uint)local_a08[0];
    local_b58._0_4_ = (uint)local_a17[0];
    local_b60._0_4_ = (uint)local_a18;
    local_b80._0_4_ = (int)local_a38[0];
    local_b90._0_4_ = (uint)local_a6e[0];
    local_b98._0_4_ = (uint)local_a70;
    FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0x275,
                     L"[%s], %s; decomposed post data packet, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u, postKind:%d, postId:0x%I64X, invoiceId:0x%I64X, serviceId:0x%I64X, postType:%d, deliveryReason:%d, postHint:%I64d, senderServiceType:%d, senderWid:%d, senderPcId:0x%I64X, senderAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, senderWorldName:%s, senderName:%s, recipientPcId:0x%I64X, recipientName:%s, postStatus:%d"
                    );
    lVar31 = local_a58;
    if (local_a78[0] != local_964[0]) {
      local_ab8 = (uint)local_92;
      local_ac0 = local_958;
      local_ac8 = local_960;
      local_ad0 = local_9a6;
      local_ad8 = local_9e8;
      local_ae0 = (uint)local_9e9;
      local_ae8 = (uint)local_9ea;
      local_af0 = (uint)local_9eb;
      local_af8 = (uint)local_9ec;
      local_b00 = (uint)local_9ed;
      local_b08 = CONCAT44(local_b08._4_4_,(uint)local_9ee);
      local_b10._0_4_ = (uint)local_9ef;
      local_b18._0_4_ = (uint)local_9f0;
      local_b20 = CONCAT44(local_b20._4_4_,(uint)local_9f2);
      local_b28._0_4_ = (uint)local_9f4;
      local_b38 = (undefined1 *)local_a00;
      local_b40 = (undefined8 *)CONCAT44(local_b40._4_4_,(int)local_a06[0]);
      local_b48 = (ushort *)CONCAT44(local_b48._4_4_,(uint)local_a08[0]);
      local_b50 = local_a10;
      local_b58 = (undefined1 *)CONCAT44(local_b58._4_4_,(uint)local_a17[0]);
      local_b60._0_4_ = (uint)local_a18;
      local_b68 = (undefined1 *)local_a20;
      local_b70 = (undefined4 *)local_a28;
      local_b78 = (undefined8 *)local_a30;
      local_b80._0_4_ = (int)local_a38[0];
      local_b88 = (byte *)local_a68;
      local_b90 = (undefined1 *)CONCAT44(local_b90._4_4_,(uint)local_a6e[0]);
      local_b98._0_4_ = (uint)local_a70;
      local_ba0 = L"HandleCacheEconomyDeliverPostReq";
      local_ba8 = L"economy packet handler";
      FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x278,
                       L"[%s], %s; invalid recipient world, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u, postKind:%d, postId:0x%I64X, invoiceId:0x%I64X, serviceId:0x%I64X, postType:%d, deliveryReason:%d, postHint:%I64d, senderServiceType:%d, senderWid:%d, senderPcId:0x%I64X, senderAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, senderWorldName:%s, senderName:%s, recipientPcId:0x%I64X, recipientName:%s, postStatus:%d"
                      );
      LOCK();
      UNLOCK();
      local_b68._0_4_ = 0x11;
      local_ba0 = (wchar_t *)(DAT_7ff674220d78 + 1);
      local_b70 = (undefined4 *)local_a68;
      local_a60 = (uint)local_a70;
      local_b80 = (short *)CONCAT44(local_b80._4_4_,local_a60);
      local_b88._0_4_ = 0x415;
      local_b90 = (undefined1 *)0x0;
      local_b98._0_4_ = 0x415;
      local_ba8 = (wchar_t *)CONCAT44(local_ba8._4_4_,(uint)local_a70);
      DAT_7ff674220d78 = DAT_7ff674220d78 + 1;
      local_a58 = (longlong)local_ba0;
      local_b78._0_4_ = (uint)local_a6e[0];
      FUN_7ff674134520(local_a48,"hhhqhqhhhqE",4,local_a78[0]);
      local_a88 = (uint)local_92;
      local_a90 = local_958;
      local_a98 = local_960;
      local_aa0 = local_9a6;
      local_aa8 = local_9e8;
      local_ab0 = (uint)local_9e9;
      local_ab8 = (uint)local_9ea;
      local_ac0 = (undefined1 *)CONCAT44(local_ac0._4_4_,(uint)local_9eb);
      local_ac8 = CONCAT44(local_ac8._4_4_,(uint)local_9ec);
      local_ad0 = (undefined1 *)CONCAT44(local_ad0._4_4_,(uint)local_9ed);
      local_ad8 = (undefined1 *)CONCAT44(local_ad8._4_4_,(uint)local_9ee);
      local_ae0 = (uint)local_9ef;
      local_ae8 = (uint)local_9f0;
      local_af0 = (uint)local_9f2;
      local_af8 = (uint)local_9f4;
      local_b00 = local_9f8;
      local_b08 = local_a00;
      local_b10 = CONCAT44(local_b10._4_4_,(int)local_a06[0]);
      local_b18 = (undefined1 *)CONCAT44(local_b18._4_4_,(uint)local_a08[0]);
      local_b20 = local_a10;
      local_b28 = (undefined1 *)CONCAT44(local_b28._4_4_,(uint)local_a17[0]);
      local_b30 = CONCAT44(local_b30._4_4_,(uint)local_a18);
      local_b38 = (undefined1 *)local_a20;
      local_b40 = (undefined8 *)local_a28;
      local_b48 = (ushort *)local_a30;
      local_b50 = CONCAT44(local_b50._4_4_,(int)local_a38[0]);
      local_b58 = (undefined1 *)local_a68;
      local_b60 = CONCAT44(local_b60._4_4_,(uint)local_a6e[0]);
      local_b68 = (undefined1 *)CONCAT44(local_b68._4_4_,(uint)local_a70);
      local_b70 = (undefined4 *)0x0;
      local_b78 = (undefined8 *)CONCAT44(local_b78._4_4_,0x415);
      local_b80 = (short *)local_a58;
      local_b88 = (byte *)CONCAT44(local_b88._4_4_,local_a60);
      local_b90 = (undefined1 *)CONCAT44(local_b90._4_4_,(uint)local_a78[0]);
      local_b98 = (undefined8 *)CONCAT44(local_b98._4_4_,0x11);
      local_ba0 = L"HandleCacheEconomyDeliverPostReq";
      local_ba8 = L"economy packet handler";
      FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0x27d,
                       L"[%s], %s; send relay; DeliverPostFail, failReason:%d, relay-from:%d, relay-to:%d, relay-tid:%I64u, relay-hint:%u, relay-reserved:%I64d, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u, postKind:%d, postId:0x%I64X, invoiceId:0x%I64X, serviceId:0x%I64X, postType:%d, deliveryReason:%d, postHint:%I64d, senderServiceType:%d, senderWid:%d, senderPcId:0x%I64X, senderAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, senderWorldName:%s, senderName:%s, recipientPcId:0x%I64X, recipientName:%s, postStatus:%d"
                      );
      puVar30 = auStack_bc8;
      uVar32 = 1;
      goto LAB_7ff6740f065c;
    }
    lVar1 = local_a58 + 0x28;
    sVar19 = FUN_7ff67413a9a0(lVar1,(ulonglong)*(uint *)(local_a58 + 0x40) +
                                    *(longlong *)(local_a58 + 8),
                              *(int *)(local_a58 + 0x10) - *(uint *)(local_a58 + 0x40));
    local_a38[0] = local_a08[0] == 3;
    uVar28 = (ulonglong)sVar19;
    local_70 = (uint)sVar19;
    local_91 = (undefined1)sVar19;
    local_92 = (sVar19 < 1) + 1;
    uVar26 = uVar28 * 0x828 + 0x10;
    local_90 = local_91;
    if (uVar26 < 0x401) {
      uVar21 = uVar28 * 0x828 + 0x1f;
      if (uVar21 <= uVar26) {
        uVar21 = 0xffffffffffffff0;
      }
      lVar24 = -(uVar21 & 0xfffffffffffffff0);
      puVar30 = auStack_bc8 + lVar24;
      puVar22 = (undefined4 *)((longlong)local_a78 + lVar24);
      puVar23 = (undefined4 *)0x0;
      if (puVar22 != (undefined4 *)0x0) {
        *puVar22 = 0xcccc;
        puVar30 = auStack_bc8 + lVar24;
LAB_7ff6740ef5cb:
        uVar28 = (ulonglong)local_70;
        puVar23 = puVar22 + 4;
      }
    }
    else {
      puVar22 = (undefined4 *)(*(code *)0x76158cbc)();
      puVar30 = auStack_bc8;
      puVar23 = (undefined4 *)0x0;
      if (puVar22 != (undefined4 *)0x0) {
        *puVar22 = 0xdddd;
        puVar30 = auStack_bc8;
        goto LAB_7ff6740ef5cb;
      }
    }
    local_68 = puVar23;
    *(undefined8 *)(puVar30 + -8) = 0x7ff6740ef5f0;
    FUN_7ff67415857c(puVar23,0,(longlong)(int)uVar28 * 0x828);
    local_a60 = 0;
    if (0 < (int)local_70) {
      do {
        uVar27 = local_a60;
        *(undefined8 *)(puVar30 + 0x48) = 0x401;
        pbVar29 = (byte *)(local_68 + (longlong)(int)uVar27 * 0x20a);
        *pbVar29 = (char)uVar27 + 1;
        *(byte **)(puVar30 + 0x40) = pbVar29 + 0x20;
        *(byte **)(puVar30 + 0x38) = pbVar29 + 0x18;
        lVar24 = local_a58;
        *(byte **)(puVar30 + 0x30) = pbVar29 + 0x14;
        *(byte **)(puVar30 + 0x28) = pbVar29 + 0x10;
        *(byte **)(puVar30 + 0x20) = pbVar29 + 8;
        pbVar29[0x822] = 1;
        *(undefined8 *)(puVar30 + -8) = 0x7ff6740ef67d;
        cVar17 = FUN_7ff67413acb0(lVar24,7,pbVar29 + 1,pbVar29 + 2);
        bVar4 = local_9e9;
        bVar3 = local_9ea;
        uVar7 = local_a6e[0];
        uVar18 = local_a70;
        if (cVar17 == '\0') {
          *(uint *)(puVar30 + 0x118) = (uint)local_92;
          bVar15 = local_9eb;
          bVar14 = local_9ec;
          bVar13 = local_9ed;
          bVar12 = local_9ee;
          bVar11 = local_9ef;
          bVar10 = local_9f0;
          uVar7 = local_9f2;
          uVar18 = local_9f4;
          bVar9 = local_a08[0];
          bVar5 = local_a17[0];
          iVar34 = (int)local_a06[0];
          *(undefined1 **)(puVar30 + 0x110) = local_958;
          *(undefined8 *)(puVar30 + 0x108) = local_960;
          *(undefined1 **)(puVar30 + 0x100) = local_9a6;
          *(undefined1 **)(puVar30 + 0xf8) = local_9e8;
          uVar20 = local_9f8;
          *(uint *)(puVar30 + 0xf0) = (uint)bVar4;
          *(uint *)(puVar30 + 0xe8) = (uint)bVar3;
          *(uint *)(puVar30 + 0xe0) = (uint)bVar15;
          *(uint *)(puVar30 + 0xd8) = (uint)bVar14;
          *(uint *)(puVar30 + 0xd0) = (uint)bVar13;
          *(uint *)(puVar30 + 200) = (uint)bVar12;
          *(uint *)(puVar30 + 0xc0) = (uint)bVar11;
          *(uint *)(puVar30 + 0xb8) = (uint)bVar10;
          *(uint *)(puVar30 + 0xb0) = (uint)uVar7;
          *(uint *)(puVar30 + 0xa8) = (uint)uVar18;
          *(undefined4 *)(puVar30 + 0xa0) = uVar20;
          *(undefined8 *)(puVar30 + 0x98) = local_a00;
          uVar32 = local_a10;
          *(int *)(puVar30 + 0x90) = iVar34;
          *(uint *)(puVar30 + 0x88) = (uint)bVar9;
          *(undefined8 *)(puVar30 + 0x80) = uVar32;
          bVar3 = local_a18;
          *(uint *)(puVar30 + 0x78) = (uint)bVar5;
          *(uint *)(puVar30 + 0x70) = (uint)bVar3;
          *(undefined8 *)(puVar30 + 0x68) = local_a20;
          *(undefined8 *)(puVar30 + 0x60) = local_a28;
          *(undefined8 *)(puVar30 + 0x58) = local_a30;
          *(int *)(puVar30 + 0x50) = (int)local_a38[0];
          *(undefined8 *)(puVar30 + 0x48) = local_a68;
          *(uint *)(puVar30 + 0x40) = (uint)local_a6e[0];
          *(uint *)(puVar30 + 0x38) = (uint)local_a70;
          *(uint *)(puVar30 + 0x30) = local_a60;
          *(wchar_t **)(puVar30 + 0x28) = L"HandleCacheEconomyDeliverPostReq";
          *(wchar_t **)(puVar30 + 0x20) = L"economy packet handler";
          *(undefined8 *)(puVar30 + -8) = 0x7ff6740efb22;
          FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x28f,
                           L"[%s], %s; decompose attachment list failed, attachment-index:%d, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u, postKind:%d, postId:0x%I64X, invoiceId:0x%I64X, serviceId:0x%I64X, postType:%d, deliveryReason:%d, postHint:%I64d, senderServiceType:%d, senderWid:%d, senderPcId:0x%I64X, senderAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, senderWorldName:%s, senderName:%s, recipientPcId:0x%I64X, recipientName:%s, postStatus:%d"
                          );
          uVar32 = local_a68;
          uVar8 = local_a6e[0];
          uVar7 = local_a70;
          uVar18 = local_a78[0];
          LOCK();
          UNLOCK();
          *(undefined4 *)(puVar30 + 0x60) = 2;
          *(undefined8 *)(puVar30 + 0x58) = uVar32;
          *(uint *)(puVar30 + 0x50) = (uint)uVar8;
          lVar31 = local_a48;
          *(uint *)(puVar30 + 0x48) = (uint)uVar7;
          *(undefined4 *)(puVar30 + 0x40) = 0x415;
          *(undefined8 *)(puVar30 + 0x38) = 0;
          *(undefined4 *)(puVar30 + 0x30) = 0x415;
          *(longlong *)(puVar30 + 0x28) = DAT_7ff674220d78 + 1;
          local_a60 = (uint)uVar7;
          *(uint *)(puVar30 + 0x20) = (uint)uVar7;
          local_a58 = DAT_7ff674220d78 + 1;
          *(undefined8 *)(puVar30 + -8) = 0x7ff6740efba2;
          DAT_7ff674220d78 = DAT_7ff674220d78 + 1;
          FUN_7ff674134520(lVar31,"hhhqhqhhhqE",4,uVar18);
          *(uint *)(puVar30 + 0x140) = (uint)local_92;
          *(undefined1 **)(puVar30 + 0x138) = local_958;
          *(undefined8 *)(puVar30 + 0x130) = local_960;
          *(undefined1 **)(puVar30 + 0x128) = local_9a6;
          *(undefined1 **)(puVar30 + 0x120) = local_9e8;
          *(uint *)(puVar30 + 0x118) = (uint)local_9e9;
          *(uint *)(puVar30 + 0x110) = (uint)local_9ea;
          *(uint *)(puVar30 + 0x108) = (uint)local_9eb;
          *(uint *)(puVar30 + 0x100) = (uint)local_9ec;
          *(uint *)(puVar30 + 0xf8) = (uint)local_9ed;
          *(uint *)(puVar30 + 0xf0) = (uint)local_9ee;
          *(uint *)(puVar30 + 0xe8) = (uint)local_9ef;
          *(uint *)(puVar30 + 0xe0) = (uint)local_9f0;
          *(uint *)(puVar30 + 0xd8) = (uint)local_9f2;
          *(uint *)(puVar30 + 0xd0) = (uint)local_9f4;
          *(undefined4 *)(puVar30 + 200) = local_9f8;
          *(undefined8 *)(puVar30 + 0xc0) = local_a00;
          *(int *)(puVar30 + 0xb8) = (int)local_a06[0];
          *(uint *)(puVar30 + 0xb0) = (uint)local_a08[0];
          *(undefined8 *)(puVar30 + 0xa8) = local_a10;
          *(uint *)(puVar30 + 0xa0) = (uint)local_a17[0];
          *(uint *)(puVar30 + 0x98) = (uint)local_a18;
          *(undefined8 *)(puVar30 + 0x90) = local_a20;
          *(undefined8 *)(puVar30 + 0x88) = local_a28;
          *(undefined8 *)(puVar30 + 0x80) = local_a30;
          *(int *)(puVar30 + 0x78) = (int)local_a38[0];
          *(undefined8 *)(puVar30 + 0x70) = local_a68;
          *(uint *)(puVar30 + 0x68) = (uint)local_a6e[0];
          *(uint *)(puVar30 + 0x60) = (uint)local_a70;
          *(undefined8 *)(puVar30 + 0x58) = 0;
          *(undefined4 *)(puVar30 + 0x50) = 0x415;
          uVar18 = local_a78[0];
          uVar32 = 0x295;
          *(longlong *)(puVar30 + 0x48) = local_a58;
          *(uint *)(puVar30 + 0x40) = local_a60;
          *(uint *)(puVar30 + 0x38) = (uint)uVar18;
          *(undefined4 *)(puVar30 + 0x30) = 2;
          goto LAB_7ff6740efd76;
        }
        sVar19 = *(short *)(pbVar29 + 0x14);
        bVar3 = pbVar29[2];
        bVar4 = pbVar29[1];
        bVar5 = *pbVar29;
        *(uint *)(puVar30 + 0x88) = (uint)pbVar29[0x822];
        *(byte **)(puVar30 + 0x80) = pbVar29 + 0x20;
        *(undefined8 *)(puVar30 + 0x78) = *(undefined8 *)(pbVar29 + 0x18);
        uVar20 = *(undefined4 *)(pbVar29 + 0x10);
        *(int *)(puVar30 + 0x70) = (int)sVar19;
        *(undefined4 *)(puVar30 + 0x68) = uVar20;
        *(undefined8 *)(puVar30 + 0x60) = *(undefined8 *)(pbVar29 + 8);
        uVar32 = local_a68;
        *(uint *)(puVar30 + 0x58) = (uint)bVar3;
        *(uint *)(puVar30 + 0x50) = (uint)bVar4;
        *(uint *)(puVar30 + 0x48) = (uint)bVar5;
        *(undefined8 *)(puVar30 + 0x40) = uVar32;
        *(uint *)(puVar30 + 0x38) = (uint)uVar7;
        *(uint *)(puVar30 + 0x30) = (uint)uVar18;
        *(wchar_t **)(puVar30 + 0x28) = L"HandleCacheEconomyDeliverPostReq";
        *(wchar_t **)(puVar30 + 0x20) = L"economy packet handler";
        *(undefined8 *)(puVar30 + -8) = 0x7ff6740ef71e;
        FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0x299,
                         L"[%s], %s; decomposed item data packet, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u, itemNo:%d, itemType:%d, itemCategory:%d, itemInstanceId:0x%I64X, itemDataId:%u, itemLevel:%d, itemAmount:%I64d, itemXmlData:%s, itemStatus:%d"
                        );
        local_a60 = uVar27 + 1;
        *(int *)(lVar31 + 0x3c) =
             *(int *)(lVar31 + 0x50 + (longlong)*(int *)(lVar31 + 0x5c) * 4) + 1;
        psVar2 = (short *)(lVar31 + 0x48 + (longlong)*(int *)(lVar31 + 0x5c) * 2);
        *psVar2 = *psVar2 + -1;
      } while ((int)local_a60 < (int)local_70);
    }
    *(undefined8 *)(puVar30 + -8) = 0x7ff6740ef74f;
    FUN_7ff67413a910(lVar1);
    local_a4c = 0;
    *(undefined8 *)(puVar30 + -8) = 0x7ff6740ef769;
    cVar17 = CacheDB__RegisterPost(&local_a4c,local_a38);
    bVar4 = local_9e9;
    bVar3 = local_9ea;
    uVar8 = local_a6e[0];
    uVar7 = local_a70;
    uVar18 = local_a78[0];
    if (cVar17 == '\0') {
      *(uint *)(puVar30 + 0x118) = (uint)local_92;
      bVar15 = local_9eb;
      bVar14 = local_9ec;
      bVar13 = local_9ed;
      bVar12 = local_9ee;
      bVar11 = local_9ef;
      bVar10 = local_9f0;
      uVar7 = local_9f2;
      uVar18 = local_9f4;
      bVar9 = local_a08[0];
      bVar5 = local_a17[0];
      iVar34 = (int)local_a06[0];
      *(undefined1 **)(puVar30 + 0x110) = local_958;
      *(undefined8 *)(puVar30 + 0x108) = local_960;
      *(undefined1 **)(puVar30 + 0x100) = local_9a6;
      *(undefined1 **)(puVar30 + 0xf8) = local_9e8;
      uVar20 = local_9f8;
      *(uint *)(puVar30 + 0xf0) = (uint)bVar4;
      *(uint *)(puVar30 + 0xe8) = (uint)bVar3;
      *(uint *)(puVar30 + 0xe0) = (uint)bVar15;
      *(uint *)(puVar30 + 0xd8) = (uint)bVar14;
      *(uint *)(puVar30 + 0xd0) = (uint)bVar13;
      *(uint *)(puVar30 + 200) = (uint)bVar12;
      *(uint *)(puVar30 + 0xc0) = (uint)bVar11;
      *(uint *)(puVar30 + 0xb8) = (uint)bVar10;
      *(uint *)(puVar30 + 0xb0) = (uint)uVar7;
      *(uint *)(puVar30 + 0xa8) = (uint)uVar18;
      *(undefined4 *)(puVar30 + 0xa0) = uVar20;
      *(undefined8 *)(puVar30 + 0x98) = local_a00;
      uVar32 = local_a10;
      *(int *)(puVar30 + 0x90) = iVar34;
      *(uint *)(puVar30 + 0x88) = (uint)bVar9;
      *(undefined8 *)(puVar30 + 0x80) = uVar32;
      bVar3 = local_a18;
      *(uint *)(puVar30 + 0x78) = (uint)bVar5;
      *(uint *)(puVar30 + 0x70) = (uint)bVar3;
      *(undefined8 *)(puVar30 + 0x68) = local_a20;
      *(undefined8 *)(puVar30 + 0x60) = local_a28;
      *(undefined8 *)(puVar30 + 0x58) = local_a30;
      *(int *)(puVar30 + 0x50) = (int)local_a38[0];
      *(undefined8 *)(puVar30 + 0x48) = local_a68;
      *(uint *)(puVar30 + 0x40) = (uint)local_a6e[0];
      *(uint *)(puVar30 + 0x38) = (uint)local_a70;
      *(int *)(puVar30 + 0x30) = local_a4c;
      *(wchar_t **)(puVar30 + 0x28) = L"HandleCacheEconomyDeliverPostReq";
      *(wchar_t **)(puVar30 + 0x20) = L"economy packet handler";
      *(undefined8 *)(puVar30 + -8) = 0x7ff6740ef939;
      FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x2a1,
                       L"[%s], %s; failed to register post, dbRetValue:%d, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u, postKind:%d, postId:0x%I64X, invoiceId:0x%I64X, serviceId:0x%I64X, postType:%d, deliveryReason:%d, postHint:%I64d, senderServiceType:%d, senderWid:%d, senderPcId:0x%I64X, senderAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, senderWorldName:%s, senderName:%s, recipientPcId:0x%I64X, recipientName:%s, postStatus:%d"
                      );
      uVar8 = local_a6e[0];
      uVar7 = local_a70;
      uVar18 = local_a78[0];
      if (local_a4c == 2) {
        uVar20 = 0x12;
LAB_7ff6740efddf:
        local_a50 = uVar20;
      }
      else {
        if (local_a4c == 3) {
          uVar20 = 0x13;
          goto LAB_7ff6740efddf;
        }
        uVar20 = 3;
      }
      LOCK();
      UNLOCK();
      uVar27 = (uint)local_a70;
      local_a60 = uVar27;
      *(int *)(puVar30 + 0x60) = (int)(short)uVar20;
      local_a58 = DAT_7ff674220d78 + 1;
      *(undefined8 *)(puVar30 + 0x58) = local_a68;
      *(uint *)(puVar30 + 0x50) = (uint)uVar8;
      lVar31 = local_a48;
      *(uint *)(puVar30 + 0x48) = uVar27;
      *(undefined4 *)(puVar30 + 0x40) = 0x415;
      *(undefined8 *)(puVar30 + 0x38) = 0;
      *(undefined4 *)(puVar30 + 0x30) = 0x415;
      *(longlong *)(puVar30 + 0x28) = DAT_7ff674220d78 + 1;
      *(uint *)(puVar30 + 0x20) = (uint)uVar7;
      *(undefined8 *)(puVar30 + -8) = 0x7ff6740efe62;
      DAT_7ff674220d78 = DAT_7ff674220d78 + 1;
      FUN_7ff674134520(lVar31,"hhhqhqhhhqE",4,uVar18);
      *(uint *)(puVar30 + 0x140) = (uint)local_92;
      *(undefined1 **)(puVar30 + 0x138) = local_958;
      *(undefined8 *)(puVar30 + 0x130) = local_960;
      *(undefined1 **)(puVar30 + 0x128) = local_9a6;
      *(undefined1 **)(puVar30 + 0x120) = local_9e8;
      *(uint *)(puVar30 + 0x118) = (uint)local_9e9;
      *(uint *)(puVar30 + 0x110) = (uint)local_9ea;
      *(uint *)(puVar30 + 0x108) = (uint)local_9eb;
      *(uint *)(puVar30 + 0x100) = (uint)local_9ec;
      *(uint *)(puVar30 + 0xf8) = (uint)local_9ed;
      *(uint *)(puVar30 + 0xf0) = (uint)local_9ee;
      *(uint *)(puVar30 + 0xe8) = (uint)local_9ef;
      *(uint *)(puVar30 + 0xe0) = (uint)local_9f0;
      *(uint *)(puVar30 + 0xd8) = (uint)local_9f2;
      *(uint *)(puVar30 + 0xd0) = (uint)local_9f4;
      *(undefined4 *)(puVar30 + 200) = local_9f8;
      *(undefined8 *)(puVar30 + 0xc0) = local_a00;
      *(int *)(puVar30 + 0xb8) = (int)local_a06[0];
      *(uint *)(puVar30 + 0xb0) = (uint)local_a08[0];
      *(undefined8 *)(puVar30 + 0xa8) = local_a10;
      *(uint *)(puVar30 + 0xa0) = (uint)local_a17[0];
      *(uint *)(puVar30 + 0x98) = (uint)local_a18;
      *(undefined8 *)(puVar30 + 0x90) = local_a20;
      *(undefined8 *)(puVar30 + 0x88) = local_a28;
      *(undefined8 *)(puVar30 + 0x80) = local_a30;
      *(int *)(puVar30 + 0x78) = (int)local_a38[0];
      *(undefined8 *)(puVar30 + 0x70) = local_a68;
      *(uint *)(puVar30 + 0x68) = (uint)local_a6e[0];
      *(uint *)(puVar30 + 0x60) = (uint)local_a70;
      *(undefined8 *)(puVar30 + 0x58) = 0;
      lVar31 = local_a58;
      uVar18 = local_a78[0];
      *(undefined4 *)(puVar30 + 0x50) = 0x415;
      *(longlong *)(puVar30 + 0x48) = lVar31;
      uVar32 = 0x2b0;
      *(uint *)(puVar30 + 0x40) = local_a60;
      uVar20 = local_a50;
      *(uint *)(puVar30 + 0x38) = (uint)uVar18;
      *(int *)(puVar30 + 0x30) = (int)(short)uVar20;
LAB_7ff6740efd76:
      *(wchar_t **)(puVar30 + 0x28) = L"HandleCacheEconomyDeliverPostReq";
      *(wchar_t **)(puVar30 + 0x20) = L"economy packet handler";
      *(undefined8 *)(puVar30 + -8) = 0x7ff6740efda6;
      FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",uVar32,
                       L"[%s], %s; send relay; DeliverPostFail, failReason:%d, relay-from:%d, relay-to:%d, relay-tid:%I64u, relay-hint:%u, relay-reserved:%I64d, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u, postKind:%d, postId:0x%I64X, invoiceId:0x%I64X, serviceId:0x%I64X, postType:%d, deliveryReason:%d, postHint:%I64d, senderServiceType:%d, senderWid:%d, senderPcId:0x%I64X, senderAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, senderWorldName:%s, senderName:%s, recipientPcId:0x%I64X, recipientName:%s, postStatus:%d"
                      );
    }
    else {
      LOCK();
      UNLOCK();
      uVar27 = (uint)local_a70;
      local_a60 = uVar27;
      *(undefined8 *)(puVar30 + 0x58) = local_a68;
      *(uint *)(puVar30 + 0x50) = (uint)uVar8;
      lVar31 = local_a48;
      *(uint *)(puVar30 + 0x48) = uVar27;
      *(undefined4 *)(puVar30 + 0x40) = 0x414;
      *(undefined8 *)(puVar30 + 0x38) = 0;
      *(undefined4 *)(puVar30 + 0x30) = 0x414;
      *(longlong *)(puVar30 + 0x28) = DAT_7ff674220d78 + 1;
      *(uint *)(puVar30 + 0x20) = (uint)uVar7;
      local_a58 = DAT_7ff674220d78 + 1;
      *(undefined8 *)(puVar30 + -8) = 0x7ff6740f00af;
      DAT_7ff674220d78 = DAT_7ff674220d78 + 1;
      FUN_7ff674134520(lVar31,"hhhqhqhhhq",4,uVar18);
      bVar14 = local_9e9;
      bVar13 = local_9ea;
      bVar12 = local_9eb;
      bVar11 = local_9ec;
      bVar10 = local_9ed;
      bVar9 = local_9ee;
      bVar5 = local_9ef;
      bVar4 = local_9f0;
      uVar7 = local_9f2;
      uVar18 = local_9f4;
      bVar3 = local_a08[0];
      iVar34 = (int)local_a06[0];
      *(uint *)(puVar30 + 0x138) = (uint)local_92;
      *(undefined1 **)(puVar30 + 0x130) = local_958;
      *(undefined8 *)(puVar30 + 0x128) = local_960;
      *(undefined1 **)(puVar30 + 0x120) = local_9a6;
      *(undefined1 **)(puVar30 + 0x118) = local_9e8;
      uVar20 = local_9f8;
      *(uint *)(puVar30 + 0x110) = (uint)bVar14;
      *(uint *)(puVar30 + 0x108) = (uint)bVar13;
      *(uint *)(puVar30 + 0x100) = (uint)bVar12;
      *(uint *)(puVar30 + 0xf8) = (uint)bVar11;
      *(uint *)(puVar30 + 0xf0) = (uint)bVar10;
      *(uint *)(puVar30 + 0xe8) = (uint)bVar9;
      *(uint *)(puVar30 + 0xe0) = (uint)bVar5;
      *(uint *)(puVar30 + 0xd8) = (uint)bVar4;
      *(uint *)(puVar30 + 0xd0) = (uint)uVar7;
      *(uint *)(puVar30 + 200) = (uint)uVar18;
      *(undefined4 *)(puVar30 + 0xc0) = uVar20;
      uVar25 = 0;
      *(undefined8 *)(puVar30 + 0xb8) = local_a00;
      uVar32 = local_a10;
      *(int *)(puVar30 + 0xb0) = iVar34;
      *(uint *)(puVar30 + 0xa8) = (uint)bVar3;
      *(undefined8 *)(puVar30 + 0xa0) = uVar32;
      *(uint *)(puVar30 + 0x98) = (uint)local_a17[0];
      *(uint *)(puVar30 + 0x90) = (uint)local_a18;
      *(undefined8 *)(puVar30 + 0x88) = local_a20;
      *(undefined8 *)(puVar30 + 0x80) = local_a28;
      *(undefined8 *)(puVar30 + 0x78) = local_a30;
      *(int *)(puVar30 + 0x70) = (int)local_a38[0];
      *(undefined8 *)(puVar30 + 0x68) = local_a68;
      *(uint *)(puVar30 + 0x60) = (uint)local_a6e[0];
      *(uint *)(puVar30 + 0x58) = (uint)local_a70;
      *(undefined8 *)(puVar30 + 0x50) = 0;
      *(undefined4 *)(puVar30 + 0x48) = 0x414;
      uVar18 = local_a78[0];
      *(longlong *)(puVar30 + 0x40) = local_a58;
      *(uint *)(puVar30 + 0x38) = local_a60;
      *(uint *)(puVar30 + 0x30) = (uint)uVar18;
      *(wchar_t **)(puVar30 + 0x28) = L"HandleCacheEconomyDeliverPostReq";
      *(wchar_t **)(puVar30 + 0x20) = L"economy packet handler";
      *(undefined8 *)(puVar30 + -8) = 0x7ff6740f02a4;
      FUN_7ff674131d20(1,L"EconomySessionHandler.cpp",0x2b8,
                       L"[%s], %s; send relay; DeliverPostOk, relay-from:%d, relay-to:%d, relay-tid:%I64u, relay-hint:%u, relay-reserved:%I64d, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u, postKind:%d, postId:0x%I64X, invoiceId:0x%I64X, serviceId:0x%I64X, postType:%d, deliveryReason:%d, postHint:%I64d, senderServiceType:%d, senderWid:%d, senderPcId:0x%I64X, senderAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, senderWorldName:%s, senderName:%s, recipientPcId:0x%I64X, recipientName:%s, postStatus:%d"
                      );
      uVar16 = local_960;
      uVar32 = *(undefined8 *)(DAT_7ff6742205a0 + 0x8a0);
      *(undefined8 *)(puVar30 + -8) = 0x7ff6740f02be;
      lVar31 = FUN_7ff674123750(uVar32,uVar16);
      if (lVar31 != 0) {
        lVar1 = *(longlong *)(lVar31 + 0x120);
        if (lVar1 == 0) {
          *(undefined8 *)(puVar30 + 0x38) = local_960;
          *(undefined8 *)(puVar30 + 0x30) = local_a30;
          *(wchar_t **)(puVar30 + 0x28) = L"HandleCacheEconomyDeliverPostReq";
          *(wchar_t **)(puVar30 + 0x20) = L"economy packet handler";
          *(undefined8 *)(puVar30 + -8) = 0x7ff6740f03f7;
          FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",0x2cb,
                           L"== CRASH == [%s], %s; get post box fail; recipient has no post-box, postId:0x%I64X, recipientPcId:0x%I64X"
                          );
          uVar32 = local_a30;
          *(undefined8 *)(puVar30 + 0x30) = local_960;
          *(undefined8 *)(puVar30 + 0x28) = uVar32;
          *(wchar_t **)(puVar30 + 0x20) = L"HandleCacheEconomyDeliverPostReq";
          *(undefined8 *)(puVar30 + -8) = 0x7ff6740f042f;
          FUN_7ff674131110(L"EconomySessionHandler.cpp",0x2cb,
                           L"== CRASH == [%s], %s; get post box fail; recipient has no post-box, postId:0x%I64X, recipientPcId:0x%I64X"
                           ,L"economy packet handler");
        }
        else {
          pcVar6 = *(code **)(*DAT_7ff67421fd50 + 0x18);
          *(undefined8 *)(puVar30 + -8) = 0x7ff6740f02fa;
          lVar24 = (*pcVar6)(DAT_7ff67421fd50,0x220,L"EconomySessionHandler.cpp",0x2be);
          if (lVar24 != 0) {
            *(undefined8 *)(puVar30 + -8) = 0x7ff6740f0307;
            uVar25 = FUN_7ff67410aa00(lVar24);
          }
          *(undefined8 *)(puVar30 + -8) = 0x7ff6740f0319;
          cVar17 = FUN_7ff67410acb0(uVar25,local_a38);
          if (cVar17 == '\0') {
            pwVar33 = 
            L"[%s], %s; init post object fail; init post object failed, postId:0x%I64X, recipientPcId:0x%I64X"
            ;
            uVar32 = 0x2c6;
LAB_7ff6740f0373:
            *(undefined8 *)(puVar30 + 0x38) = local_960;
            *(undefined8 *)(puVar30 + 0x30) = local_a30;
            *(wchar_t **)(puVar30 + 0x28) = L"HandleCacheEconomyDeliverPostReq";
            *(wchar_t **)(puVar30 + 0x20) = L"economy packet handler";
            *(undefined8 *)(puVar30 + -8) = 0x7ff6740f03a3;
            FUN_7ff674131d20(0,L"EconomySessionHandler.cpp",uVar32,pwVar33);
          }
          else {
            *(undefined8 *)(puVar30 + -8) = 0x7ff6740f0328;
            iVar34 = FUN_7ff67410c2b0(lVar1,uVar25);
            uVar32 = local_960;
            cVar17 = local_a38[0];
            if (iVar34 != 0) {
              pwVar33 = 
              L"[%s], %s; add post object fail; post already loaded, postId:0x%I64X, recipientPcId:0x%I64X"
              ;
              uVar32 = 0x2c3;
              goto LAB_7ff6740f0373;
            }
            *(undefined8 *)(puVar30 + 0x20) = uVar25;
            *(undefined8 *)(puVar30 + -8) = 0x7ff6740f0355;
            FUN_7ff6740f0d90(DAT_7ff6742205a0 + 0x808,cVar17,uVar32,lVar1);
          }
          *(undefined8 *)(puVar30 + -8) = 0x7ff6740f03b8;
          FUN_7ff674081210(uVar25,L"EconomySessionHandler.cpp",0x2c8);
        }
        *(undefined8 *)(puVar30 + -8) = 0x7ff6740f0444;
        FUN_7ff674081210(lVar31,L"EconomySessionHandler.cpp",0x2cd);
      }
      *(uint *)(puVar30 + 0x110) = (uint)local_92;
      *(undefined1 **)(puVar30 + 0x108) = local_958;
      *(undefined8 *)(puVar30 + 0x100) = local_960;
      *(undefined1 **)(puVar30 + 0xf8) = local_9a6;
      *(undefined1 **)(puVar30 + 0xf0) = local_9e8;
      *(uint *)(puVar30 + 0xe8) = (uint)local_9e9;
      *(uint *)(puVar30 + 0xe0) = (uint)local_9ea;
      *(uint *)(puVar30 + 0xd8) = (uint)local_9eb;
      *(uint *)(puVar30 + 0xd0) = (uint)local_9ec;
      *(uint *)(puVar30 + 200) = (uint)local_9ed;
      *(uint *)(puVar30 + 0xc0) = (uint)local_9ee;
      *(uint *)(puVar30 + 0xb8) = (uint)local_9ef;
      *(uint *)(puVar30 + 0xb0) = (uint)local_9f0;
      *(uint *)(puVar30 + 0xa8) = (uint)local_9f2;
      *(uint *)(puVar30 + 0xa0) = (uint)local_9f4;
      *(undefined4 *)(puVar30 + 0x98) = local_9f8;
      *(undefined8 *)(puVar30 + 0x90) = local_a00;
      *(int *)(puVar30 + 0x88) = (int)local_a06[0];
      *(uint *)(puVar30 + 0x80) = (uint)local_a08[0];
      *(undefined8 *)(puVar30 + 0x78) = local_a10;
      *(uint *)(puVar30 + 0x70) = (uint)local_a17[0];
      *(uint *)(puVar30 + 0x68) = (uint)local_a18;
      *(undefined8 *)(puVar30 + 0x60) = local_a20;
      *(undefined8 *)(puVar30 + 0x58) = local_a28;
      *(undefined8 *)(puVar30 + 0x50) = local_a30;
      *(int *)(puVar30 + 0x48) = (int)local_a38[0];
      *(undefined8 *)(puVar30 + 0x40) = local_a68;
      *(uint *)(puVar30 + 0x38) = (uint)local_a6e[0];
      *(uint *)(puVar30 + 0x30) = (uint)local_a70;
      *(wchar_t **)(puVar30 + 0x28) = L"HandleCacheEconomyDeliverPostReq";
      *(wchar_t **)(puVar30 + 0x20) = L"economy packet handler";
      *(undefined8 *)(puVar30 + -8) = 0x7ff6740f0602;
      FUN_7ff674131d20(3,L"EconomySessionHandler.cpp",0x2d0,
                       L"[%s], %s; handle DeliverPostReq success, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u, postKind:%d, postId:0x%I64X, invoiceId:0x%I64X, serviceId:0x%I64X, postType:%d, deliveryReason:%d, postHint:%I64d, senderServiceType:%d, senderWid:%d, senderPcId:0x%I64X, senderAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, senderWorldName:%s, senderName:%s, recipientPcId:0x%I64X, recipientName:%s, postStatus:%d"
                      );
    }
    if ((local_68 != (undefined4 *)0x0) && (local_68[-4] == 0xdddd)) {
      *(undefined8 *)(puVar30 + -8) = 0x7ff6740efdcc;
      (*(code *)0x76158d78)();
      uVar32 = 1;
      goto LAB_7ff6740f065c;
    }
  }
  uVar32 = 1;
LAB_7ff6740f065c:
  *(undefined8 *)(puVar30 + -8) = 0x7ff6740f066b;
  return uVar32;
}


