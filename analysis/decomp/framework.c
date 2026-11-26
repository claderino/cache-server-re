// #### module: framework   (403 functions) ####

// ===== sub_17450  InsertCacheCH__HandleFailureCallback  size=177 =====

void InsertCacheCH__HandleFailureCallback(longlong param_1,undefined8 param_2,longlong param_3)

{
  char cVar1;
  
  cVar1 = *(char *)(param_3 + 0x18);
  FUN_7ff674134520(*(undefined8 *)(param_1 + 0x18),"hqqqcE",0xe,*(undefined8 *)(param_1 + 0x20),
                   *(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x30),(int)cVar1,3);
  FUN_7ff674131d20(3,L"CacheCallback.cpp",0x52,
                   L"[%s], %s; sent insert cache failure ack, pcId:0x%I64X, pcObjectId:0x%I64X, gameTid:0x%I64X, type:%d, failReason:%d"
                   ,L"cache callback",L"InsertCacheCH::HandleFailureCallback",
                   *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x30),(int)cVar1,3);
  return;
}



// ===== sub_17570  SelectPcCacheCH__HandleSuccessCallback  size=2766 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void SelectPcCacheCH__HandleSuccessCallback(longlong *param_1,undefined8 param_2,longlong param_3)

{
  undefined8 uVar1;
  char cVar2;
  short sVar3;
  undefined1 auStack_2c8 [32];
  wchar_t *local_2a8;
  wchar_t *local_2a0;
  longlong local_298;
  longlong local_290;
  int local_288;
  short local_278 [2];
  undefined4 local_274;
  undefined *local_270;
  longlong local_268;
  undefined8 local_260;
  undefined8 local_258;
  undefined8 local_250;
  undefined *local_240;
  longlong local_238;
  undefined8 local_230;
  undefined8 local_228;
  undefined8 local_220;
  undefined8 local_210;
  undefined *local_208;
  longlong local_200;
  undefined8 local_1f8;
  undefined8 local_1f0;
  undefined8 local_1e8;
  undefined *local_1d8;
  longlong local_1d0;
  undefined8 local_1c8;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined *local_1a8;
  longlong local_1a0;
  undefined8 local_198;
  undefined8 local_190;
  undefined8 local_188;
  undefined *local_178;
  longlong local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 local_158;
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
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_2c8;
  local_278[0] = 1;
  uVar1 = *(undefined8 *)(param_3 + 0x48);
  local_210 = 0;
  local_274 = 0;
  cVar2 = CacheDB__RetrieveGuildMember(&local_274,param_1[5],&local_210);
  if (cVar2 == '\0') {
    local_290 = param_1[5];
    local_298 = CONCAT44(local_298._4_4_,local_274);
    local_2a0 = L"SelectPcCacheCH::HandleSuccessCallback";
    local_2a8 = L"cache callback";
    FUN_7ff674131d20(0,L"CacheCallback.cpp",0x80,
                     L"[%s], %s; failed to retrieve guild member, dbRetValue:%d, pcId:0x%I64X");
    local_278[0] = 3;
  }
  else {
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
    local_108 = 0xd0;
    FUN_7ff674096fd0(&local_f0,
                     "hiQqqqbCcCqb;;Cchiiiiiiii;Cchhihis;Chhcccccccccccccccccccc;Cqhh;Cch;CqicqqCihi;;"
                     ,2);
    local_130 = &local_110;
    FUN_7ff674132240(&local_130,&local_f0);
    local_2a0 = (wchar_t *)local_210;
    local_2a8 = (wchar_t *)param_1[4];
    sVar3 = FUN_7ff674097190(local_138,4,(int)(char)param_1[6],param_1[5]);
    if (sVar3 == 0) {
      local_288 = (int)(char)param_1[6];
      local_290 = param_1[5];
      local_298 = param_1[4];
      local_2a0 = L"SelectPcCacheCH::HandleSuccessCallback";
      local_2a8 = L"cache callback";
      FUN_7ff674131d20(0,L"CacheCallback.cpp",0x8c,
                       L"[%s], %s; failed to compose packet, gameTid:0x%I64X, pcId:0x%I64X, selectReason:%d"
                      );
      local_278[0] = 2;
    }
    else {
      cVar2 = PcCache__FetchGameSyncPcData(uVar1,local_138);
      if (cVar2 == '\0') {
        local_288 = (int)(char)param_1[6];
        local_290 = param_1[5];
        local_298 = param_1[4];
        local_2a0 = L"SelectPcCacheCH::HandleSuccessCallback";
        local_2a8 = L"cache callback";
        FUN_7ff674131d20(0,L"CacheCallback.cpp",0x92,
                         L"[%s], %s; failed to fetch pc data, gameTid:0x%I64X, pcId:0x%I64X, selectReason:%d"
                        );
        local_278[0] = 2;
      }
      else {
        local_270 = &DAT_7ff6741c3c60;
        local_260 = 0;
        local_258 = 0;
        local_250 = 0;
        local_268 = param_1[5];
        cVar2 = LoadSeasonContentsCombatRecordJob__verifyParameter(&local_270,local_278);
        if ((cVar2 == '\0') ||
           (cVar2 = (**(code **)(local_270 + 0x10))(&local_270,local_278), cVar2 == '\0')) {
          local_288 = (int)(char)param_1[6];
          local_290 = param_1[5];
          local_298 = param_1[4];
          local_2a0 = L"SelectPcCacheCH::HandleSuccessCallback";
          local_2a8 = L"cache callback";
          FUN_7ff674131d20(0,L"CacheCallback.cpp",0x9c,
                           L"[%s], %s; failed to load season contents combat record, gameTid:0x%I64X, pcId:0x%I64X, selectReason:%d"
                          );
          local_278[0] = 2;
          FUN_7ff674100f30(&local_270);
        }
        else {
          cVar2 = FUN_7ff674100fe0(&local_270,local_138);
          if (cVar2 == '\0') {
            local_288 = (int)(char)param_1[6];
            local_290 = param_1[5];
            local_298 = param_1[4];
            local_2a0 = L"SelectPcCacheCH::HandleSuccessCallback";
            local_2a8 = L"cache callback";
            FUN_7ff674131d20(0,L"CacheCallback.cpp",0xa2,
                             L"[%s], %s; failed to compose load season contents combat record, gameTid:0x%I64X, pcId:0x%I64X, selectReason:%d"
                            );
            local_278[0] = 2;
            FUN_7ff674100f30(&local_270);
          }
          else {
            local_240 = &DAT_7ff6741c3c78;
            local_230 = 0;
            local_228 = 0;
            local_220 = 0;
            local_238 = param_1[5];
            cVar2 = LoadSeasonContentsTimeAttackRecordJob__verifyParameter(&local_240,local_278);
            if ((cVar2 == '\0') ||
               (cVar2 = (**(code **)(local_240 + 0x10))(&local_240,local_278), cVar2 == '\0')) {
              local_288 = (int)(char)param_1[6];
              local_290 = param_1[5];
              local_298 = param_1[4];
              local_2a0 = L"SelectPcCacheCH::HandleSuccessCallback";
              local_2a8 = L"cache callback";
              FUN_7ff674131d20(0,L"CacheCallback.cpp",0xac,
                               L"[%s], %s; failed to load season contents time attack record, gameTid:0x%I64X, pcId:0x%I64X, selectReason:%d"
                              );
              local_278[0] = 2;
              FUN_7ff674101fb0(&local_240);
              FUN_7ff674100f30(&local_270);
            }
            else {
              cVar2 = FUN_7ff674102060(&local_240,local_138);
              if (cVar2 == '\0') {
                local_288 = (int)(char)param_1[6];
                local_290 = param_1[5];
                local_298 = param_1[4];
                local_2a0 = L"SelectPcCacheCH::HandleSuccessCallback";
                local_2a8 = L"cache callback";
                FUN_7ff674131d20(0,L"CacheCallback.cpp",0xb2,
                                 L"[%s], %s; failed to compose load season contents time attack record, gameTid:0x%I64X, pcId:0x%I64X, selectReason:%d"
                                );
                local_278[0] = 2;
                FUN_7ff674101fb0(&local_240);
                FUN_7ff674100f30(&local_270);
              }
              else {
                local_208 = &DAT_7ff6741c3c90;
                local_1f8 = 0;
                local_1f0 = 0;
                local_1e8 = 0;
                local_200 = param_1[5];
                cVar2 = LoadDuelBotTrainingRoomScoreJob__verifyParameter(&local_208,local_278);
                if ((cVar2 == '\0') ||
                   (cVar2 = (**(code **)(local_208 + 0x10))(&local_208,local_278), cVar2 == '\0')) {
                  local_288 = (int)(char)param_1[6];
                  local_290 = param_1[5];
                  local_298 = param_1[4];
                  local_2a0 = L"SelectPcCacheCH::HandleSuccessCallback";
                  local_2a8 = L"cache callback";
                  FUN_7ff674131d20(0,L"CacheCallback.cpp",0xbc,
                                   L"[%s], %s; failed to load duel bot training room score, gameTid:0x%I64X, pcId:0x%I64X, selectReason:%d"
                                  );
                  local_278[0] = 2;
                  FUN_7ff674104d50(&local_208);
                  FUN_7ff674101fb0(&local_240);
                  FUN_7ff674100f30(&local_270);
                }
                else {
                  cVar2 = FUN_7ff674104e00(&local_208,local_138);
                  if (cVar2 == '\0') {
                    local_288 = (int)(char)param_1[6];
                    local_290 = param_1[5];
                    local_298 = param_1[4];
                    local_2a0 = L"SelectPcCacheCH::HandleSuccessCallback";
                    local_2a8 = L"cache callback";
                    FUN_7ff674131d20(0,L"CacheCallback.cpp",0xc2,
                                     L"[%s], %s; failed to compose load duel bot training room score, gameTid:0x%I64X, pcId:0x%I64X, selectReason:%d"
                                    );
                    local_278[0] = 2;
                    FUN_7ff674104d50(&local_208);
                    FUN_7ff674101fb0(&local_240);
                    FUN_7ff674100f30(&local_270);
                  }
                  else {
                    local_178 = &DAT_7ff6741c3cd8;
                    local_168 = 0;
                    local_160 = 0;
                    local_158 = 0;
                    local_170 = param_1[5];
                    cVar2 = FUN_7ff674106fd0(&local_178,local_138);
                    if (cVar2 == '\0') {
                      local_290 = param_1[5];
                      local_298 = param_1[4];
                      local_2a0 = L"SelectPcCacheCH::HandleSuccessCallback";
                      local_2a8 = L"cache callback";
                      FUN_7ff674131d20(0,L"CacheCallback.cpp",0xcc,
                                       L"[%s], %s; failed to compose completed achievement reward job, gameTid:0x%I64X, pcId:0x%I64X"
                                      );
                      local_278[0] = 2;
                      FUN_7ff674106e10(&local_178);
                      FUN_7ff674104d50(&local_208);
                      FUN_7ff674101fb0(&local_240);
                      FUN_7ff674100f30(&local_270);
                    }
                    else {
                      local_1d8 = &DAT_7ff6741c3cf0;
                      local_1c8 = 0;
                      local_1c0 = 0;
                      local_1b8 = 0;
                      local_1d0 = param_1[5];
                      cVar2 = LoadCraftUnionJob__verifyParameter(&local_1d8,local_278);
                      if ((cVar2 == '\0') ||
                         (cVar2 = (**(code **)(local_1d8 + 0x10))(&local_1d8,local_278),
                         cVar2 == '\0')) {
                        local_290 = param_1[5];
                        local_298 = param_1[4];
                        local_2a0 = L"SelectPcCacheCH::HandleSuccessCallback";
                        local_2a8 = L"cache callback";
                        FUN_7ff674131d20(0,L"CacheCallback.cpp",0xd6,
                                         L"[%s], %s; failed to load craft union, gameTid:0x%I64X, pcId:0x%I64X"
                                        );
                        local_278[0] = 2;
                        FUN_7ff674107130(&local_1d8);
                        FUN_7ff674106e10(&local_178);
                        FUN_7ff674104d50(&local_208);
                        FUN_7ff674101fb0(&local_240);
                        FUN_7ff674100f30(&local_270);
                      }
                      else {
                        cVar2 = FUN_7ff6741071e0(&local_1d8,local_138);
                        if (cVar2 == '\0') {
                          local_290 = param_1[5];
                          local_298 = param_1[4];
                          local_2a0 = L"SelectPcCacheCH::HandleSuccessCallback";
                          local_2a8 = L"cache callback";
                          FUN_7ff674131d20(0,L"CacheCallback.cpp",0xdc,
                                           L"[%s], %s; failed to load craft union, gameTid:0x%I64X, pcId:0x%I64X"
                                          );
                          local_278[0] = 2;
                          FUN_7ff674107130(&local_1d8);
                          FUN_7ff674106e10(&local_178);
                          FUN_7ff674104d50(&local_208);
                          FUN_7ff674101fb0(&local_240);
                          FUN_7ff674100f30(&local_270);
                        }
                        else {
                          local_1a8 = &DAT_7ff6741c3d38;
                          local_198 = 0;
                          local_190 = 0;
                          local_188 = 0;
                          local_1a0 = param_1[5];
                          cVar2 = LoadCraftListJob__verifyParameter(&local_1a8,local_278);
                          if ((cVar2 == '\0') ||
                             (cVar2 = (**(code **)(local_1a8 + 0x10))(&local_1a8,local_278),
                             cVar2 == '\0')) {
                            local_290 = param_1[5];
                            local_298 = param_1[4];
                            local_2a0 = L"SelectPcCacheCH::HandleSuccessCallback";
                            local_2a8 = L"cache callback";
                            FUN_7ff674131d20(0,L"CacheCallback.cpp",0xe6,
                                             L"[%s], %s; failed to load craft list, gameTid:0x%I64X, pcId:0x%I64X"
                                            );
                            local_278[0] = 2;
                            FUN_7ff674107ef0(&local_1a8);
                            FUN_7ff674107130(&local_1d8);
                            FUN_7ff674106e10(&local_178);
                            FUN_7ff674104d50(&local_208);
                            FUN_7ff674101fb0(&local_240);
                            FUN_7ff674100f30(&local_270);
                          }
                          else {
                            cVar2 = FUN_7ff674107fa0(&local_1a8,local_138);
                            if (cVar2 != '\0') {
                              if (local_130 != (undefined **)0x0) {
                                (**(code **)(*local_130 + 8))(local_130,local_128);
                              }
                              FUN_7ff674134550(param_1[3],&local_130);
                              local_288 = (int)(char)param_1[6];
                              local_290 = param_1[5];
                              local_298 = param_1[4];
                              local_2a0 = L"SelectPcCacheCH::HandleSuccessCallback";
                              local_2a8 = L"cache callback";
                              FUN_7ff674131d20(3,L"CacheCallback.cpp",0xf4,
                                               L"[%s], %s; sent retrieve pc data success ack, gameTid:0x%I64X, pcId:0x%I64X, selectReason:%d"
                                              );
                              FUN_7ff674107ef0(&local_1a8);
                              FUN_7ff674107130(&local_1d8);
                              FUN_7ff674106e10(&local_178);
                              FUN_7ff674104d50(&local_208);
                              FUN_7ff674101fb0(&local_240);
                              FUN_7ff674100f30(&local_270);
                              FUN_7ff674132010(&local_130);
                              return;
                            }
                            local_290 = param_1[5];
                            local_298 = param_1[4];
                            local_2a0 = L"SelectPcCacheCH::HandleSuccessCallback";
                            local_2a8 = L"cache callback";
                            FUN_7ff674131d20(0,L"CacheCallback.cpp",0xec,
                                             L"[%s], %s; failed to load craft list, gameTid:0x%I64X, pcId:0x%I64X"
                                            );
                            local_278[0] = 2;
                            FUN_7ff674107ef0(&local_1a8);
                            FUN_7ff674107130(&local_1d8);
                            FUN_7ff674106e10(&local_178);
                            FUN_7ff674104d50(&local_208);
                            FUN_7ff674101fb0(&local_240);
                            FUN_7ff674100f30(&local_270);
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    FUN_7ff674132010(&local_130);
  }
  (**(code **)(*param_1 + 0x28))(param_1,param_2,param_3,(int)local_278[0]);
  return;
}



// ===== sub_18040  SelectPcCacheCH__HandleFailureCallback  size=176 =====

void SelectPcCacheCH__HandleFailureCallback
               (longlong param_1,undefined8 param_2,undefined8 param_3,int param_4)

{
  if (param_4 == 0) {
    param_4 = 0x9f;
  }
  FUN_7ff674134520(*(undefined8 *)(param_1 + 0x18),"hQqqE",0xd1,(int)*(char *)(param_1 + 0x30),
                   *(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x20),
                   (int)(short)param_4);
  FUN_7ff674131d20(3,L"CacheCallback.cpp",0x104,
                   L"[%s], %s; sent retrieve pc data failure ack, gameTid:0x%I64X, pcId:0x%I64X, selectReason:%d, failReason:%d"
                   ,L"cache callback",L"SelectPcCacheCH::HandleFailureCallback",
                   *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                   (int)*(char *)(param_1 + 0x30),(int)(short)param_4);
  return;
}



// ===== sub_18240  DetachPostItemForInsertCH__HandleSuccessCallback  size=508 =====

void DetachPostItemForInsertCH__HandleSuccessCallback
               (longlong param_1,undefined8 param_2,longlong param_3)

{
  undefined8 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined8 uVar5;
  
  uVar1 = *(undefined8 *)(param_3 + 0x20);
  iVar3 = (int)*(char *)(param_3 + 0x18);
  iVar4 = iVar3;
  uVar5 = uVar1;
  FUN_7ff674131d20(1,L"CacheCallback.cpp",0x136,
                   L"[%s], %s; succeeded to process insert cache operation, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, type:%d, resultKey:0x%I64X"
                   ,L"cache callback",L"DetachPostItemForInsertCH::HandleSuccessCallback",
                   *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                   (int)*(char *)(*(longlong *)(param_1 + 0x30) + 0x40),
                   *(undefined8 *)(*(longlong *)(param_1 + 0x30) + 0x48),
                   *(undefined8 *)(param_1 + 0x38),iVar3,uVar1);
  iVar2 = FUN_7ff67410b290(*(undefined8 *)(param_1 + 0x30),*(undefined8 *)(param_1 + 0x38),1);
  if (iVar2 == 0) {
    FUN_7ff674131d20(1,L"CacheCallback.cpp",0x140,
                     L"[%s], %s; succeeded to finish detach post item, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X"
                     ,L"cache callback",L"DetachPostItemForInsertCH::HandleSuccessCallback",
                     *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                     (int)*(char *)(*(longlong *)(param_1 + 0x30) + 0x40),
                     *(undefined8 *)(*(longlong *)(param_1 + 0x30) + 0x48),
                     *(undefined8 *)(param_1 + 0x38),iVar4,uVar5);
  }
  else {
    FUN_7ff674131d20(0,L"CacheCallback.cpp",0x13c,
                     L"[%s], %s; failed to finish detach post item, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, errorCode:%d"
                     ,L"cache callback",L"DetachPostItemForInsertCH::HandleSuccessCallback",
                     *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                     (int)*(char *)(*(longlong *)(param_1 + 0x30) + 0x40),
                     *(undefined8 *)(*(longlong *)(param_1 + 0x30) + 0x48),
                     *(undefined8 *)(param_1 + 0x38),iVar2,uVar5);
  }
  FUN_7ff674134520(*(undefined8 *)(param_1 + 0x18),&DAT_7ff674179784,0x4b,
                   *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),uVar1);
  FUN_7ff674131d20(3,L"CacheCallback.cpp",0x145,
                   L"[%s], %s; sent detach post item for insert success ack, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, type:%d, resultKey:0x%I64X"
                   ,L"cache callback",L"DetachPostItemForInsertCH::HandleSuccessCallback",
                   *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                   (int)*(char *)(*(longlong *)(param_1 + 0x30) + 0x40),
                   *(undefined8 *)(*(longlong *)(param_1 + 0x30) + 0x48),
                   *(undefined8 *)(param_1 + 0x38),iVar3,uVar1);
  return;
}



// ===== sub_18440  DetachPostItemForInsertCH__HandleFailureCallback  size=469 =====

void DetachPostItemForInsertCH__HandleFailureCallback
               (longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong lVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar2 = (int)*(char *)(param_3 + 0x18);
  FUN_7ff674131d20(0,L"CacheCallback.cpp",0x14f,
                   L"[%s], %s; failed to process insert cache operation, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, type:%d"
                   ,L"cache callback",L"DetachPostItemForInsertCH::HandleFailureCallback",
                   *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                   (int)*(char *)(*(longlong *)(param_1 + 0x30) + 0x40),
                   *(undefined8 *)(*(longlong *)(param_1 + 0x30) + 0x48),
                   *(undefined8 *)(param_1 + 0x38),iVar2);
  iVar3 = FUN_7ff67410b290(*(undefined8 *)(param_1 + 0x30),*(undefined8 *)(param_1 + 0x38),0);
  lVar1 = *(longlong *)(param_1 + 0x30);
  if (iVar3 == 0) {
    uVar4 = 0x7ff6;
    FUN_7ff674131d20(1,L"CacheCallback.cpp",0x159,
                     L"[%s], %s; succeeded to rollback post item status, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X"
                     ,L"cache callback",L"DetachPostItemForInsertCH::HandleFailureCallback",
                     *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                     (int)*(char *)(lVar1 + 0x40),*(undefined8 *)(lVar1 + 0x48),
                     *(undefined8 *)(param_1 + 0x38),iVar2);
  }
  else {
    uVar4 = 0x7ff6;
    FUN_7ff674131d20(0,L"CacheCallback.cpp",0x155,
                     L"[%s], %s; failed to rollback post item status, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, errorCode:%d"
                     ,L"cache callback",L"DetachPostItemForInsertCH::HandleFailureCallback",
                     *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                     (int)*(char *)(lVar1 + 0x40),*(undefined8 *)(lVar1 + 0x48),
                     *(undefined8 *)(param_1 + 0x38),iVar3);
  }
  FUN_7ff674134520(*(undefined8 *)(param_1 + 0x18),&DAT_7ff674179cd8,0x4c,
                   *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                   CONCAT44(uVar4,0x48));
  FUN_7ff674131d20(3,L"CacheCallback.cpp",0x15e,
                   L"[%s], %s; sent detach post item for insert failure ack, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, failReason:%d"
                   ,L"cache callback",L"DetachPostItemForInsertCH::HandleFailureCallback",
                   *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                   (int)*(char *)(*(longlong *)(param_1 + 0x30) + 0x40),
                   *(undefined8 *)(*(longlong *)(param_1 + 0x30) + 0x48),
                   *(undefined8 *)(param_1 + 0x38),0x48);
  return;
}



// ===== sub_18770  DetachPostItemForUpdateCH__HandleSuccessCallback  size=503 =====

void DetachPostItemForUpdateCH__HandleSuccessCallback
               (longlong param_1,undefined8 param_2,longlong param_3)

{
  undefined8 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined8 uVar5;
  
  uVar1 = *(undefined8 *)(param_3 + 0x20);
  iVar3 = (int)*(char *)(param_3 + 0x18);
  iVar4 = iVar3;
  uVar5 = uVar1;
  FUN_7ff674131d20(1,L"CacheCallback.cpp",400,
                   L"[%s], %s; succeeded to process update cache operation, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, type:%d, key:0x%I64X"
                   ,L"cache callback",L"DetachPostItemForUpdateCH::HandleSuccessCallback",
                   *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                   (int)*(char *)(*(longlong *)(param_1 + 0x30) + 0x40),
                   *(undefined8 *)(*(longlong *)(param_1 + 0x30) + 0x48),
                   *(undefined8 *)(param_1 + 0x38),iVar3,uVar1);
  iVar2 = FUN_7ff67410b290(*(undefined8 *)(param_1 + 0x30),*(undefined8 *)(param_1 + 0x38),1);
  if (iVar2 == 0) {
    FUN_7ff674131d20(1,L"CacheCallback.cpp",0x199,
                     L"[%s], %s; succeeded to finish detach post item, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X"
                     ,L"cache callback",L"DetachPostItemForUpdateCH::HandleSuccessCallback",
                     *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                     (int)*(char *)(*(longlong *)(param_1 + 0x30) + 0x40),
                     *(undefined8 *)(*(longlong *)(param_1 + 0x30) + 0x48),
                     *(undefined8 *)(param_1 + 0x38),iVar4,uVar5);
  }
  else {
    FUN_7ff674131d20(0,L"CacheCallback.cpp",0x195,
                     L"[%s], %s; failed to finish detach post item, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, errorCode:%d"
                     ,L"cache callback",L"DetachPostItemForUpdateCH::HandleSuccessCallback",
                     *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                     (int)*(char *)(*(longlong *)(param_1 + 0x30) + 0x40),
                     *(undefined8 *)(*(longlong *)(param_1 + 0x30) + 0x48),
                     *(undefined8 *)(param_1 + 0x38),iVar2,uVar5);
  }
  FUN_7ff674134520(*(undefined8 *)(param_1 + 0x18),&DAT_7ff674179fdc,0x4e,
                   *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28));
  FUN_7ff674131d20(3,L"CacheCallback.cpp",0x19e,
                   L"[%s], %s; sent detach post item for update success ack, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, type:%d, key:0x%I64X"
                   ,L"cache callback",L"DetachPostItemForUpdateCH::HandleSuccessCallback",
                   *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                   (int)*(char *)(*(longlong *)(param_1 + 0x30) + 0x40),
                   *(undefined8 *)(*(longlong *)(param_1 + 0x30) + 0x48),
                   *(undefined8 *)(param_1 + 0x38),iVar3,uVar1);
  return;
}



// ===== sub_18970  DetachPostItemForUpdateCH__HandleFailureCallback  size=288 =====

void DetachPostItemForUpdateCH__HandleFailureCallback
               (longlong param_1,undefined8 param_2,longlong param_3)

{
  undefined4 uVar1;
  
  uVar1 = 0x7ff6;
  FUN_7ff674131d20(0,L"CacheCallback.cpp",0x1a8,
                   L"[%s], %s; failed to process update cache operation, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, type:%d, key:0x%I64X"
                   ,L"cache callback",L"DetachPostItemForUpdateCH::HandleFailureCallback",
                   *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                   (int)*(char *)(*(longlong *)(param_1 + 0x30) + 0x40),
                   *(undefined8 *)(*(longlong *)(param_1 + 0x30) + 0x48),
                   *(undefined8 *)(param_1 + 0x38),(int)*(char *)(param_3 + 0x18),
                   *(undefined8 *)(param_3 + 0x20));
  FUN_7ff674134520(*(undefined8 *)(param_1 + 0x18),&DAT_7ff674179cd8,0x4f,
                   *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                   CONCAT44(uVar1,0x4d));
  FUN_7ff674131d20(3,L"CacheCallback.cpp",0x1ae,
                   L"[%s], %s; sent detach post item for update failure ack, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, failReason:%d"
                   ,L"cache callback",L"DetachPostItemForUpdateCH::HandleFailureCallback",
                   *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                   (int)*(char *)(*(longlong *)(param_1 + 0x30) + 0x40),
                   *(undefined8 *)(*(longlong *)(param_1 + 0x30) + 0x48),
                   *(undefined8 *)(param_1 + 0x38),0x4d);
  return;
}



// ===== sub_1A710  CachedCooldownTimer__HandleEvent  size=395 =====

undefined8 CachedCooldownTimer__HandleEvent(longlong param_1)

{
  longlong lVar1;
  longlong *plVar2;
  bool bVar3;
  longlong lVar4;
  int iVar5;
  wchar_t *pwVar6;
  undefined8 in_stack_ffffffffffffffe8;
  undefined4 uVar7;
  
  lVar4 = DAT_7ff6742205a0;
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffe8 >> 0x20);
  *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + 5000;
  iVar5 = FUN_7ff674121e40(*(undefined8 *)(lVar4 + 0x8a0));
  lVar4 = DAT_7ff674220a18;
  bVar3 = *(int *)(param_1 + 0x38) < 0x493e1;
  if ((iVar5 != 0) && (bVar3)) {
    FUN_7ff674121ed0(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0));
    FUN_7ff674131d20(1,L"CacheDaemon.cpp",0x21e,L"[%s], %s; cooldowning now, remain:%d",L"cached",
                     L"CachedCooldownTimer::HandleEvent",CONCAT44(uVar7,iVar5));
    FUN_7ff674149c80(*(undefined8 *)(DAT_7ff674220a18 + 0x718),param_1);
    return 1;
  }
  lVar1 = *(longlong *)(DAT_7ff674220a18 + 0x10);
  *(undefined4 *)(DAT_7ff674220a18 + 0x20) = 8;
  if (lVar1 != 0) {
    (*(code *)0x7ffddd12d780)(lVar1 + 0x30);
    *(undefined4 *)(lVar1 + 0x58) = 8;
    (*(code *)0x7ffddd12d880)(lVar1 + 0x30);
  }
  plVar2 = *(longlong **)(lVar4 + 8);
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x40))(plVar2,8);
  }
  pwVar6 = L"false";
  if (!bVar3) {
    pwVar6 = L"true";
  }
  FUN_7ff674131d20(1,L"CacheDaemon.cpp",0x218,L"[%s], %s; cooldown completed, timeover:%s",L"cached"
                   ,L"CachedCooldownTimer::HandleEvent",pwVar6);
  FUN_7ff674081210(param_1,L"CacheDaemon.cpp",0x219);
  return 1;
}



// ===== sub_4CC00  RetrieveFactionStatisticsJob__ComposeResponsePacket  size=1233 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 RetrieveFactionStatisticsJob__ComposeResponsePacket(longlong param_1,undefined8 param_2)

{
  longlong lVar1;
  undefined8 uVar2;
  char cVar3;
  short sVar4;
  longlong lVar5;
  int iVar6;
  undefined1 auStack_188 [32];
  wchar_t *local_168;
  wchar_t *local_160;
  int local_158;
  undefined8 local_150;
  short local_148 [2];
  undefined2 local_144 [2];
  undefined *local_140;
  longlong local_138;
  undefined8 local_130;
  undefined8 local_128;
  undefined8 local_120;
  undefined8 local_118;
  undefined8 local_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined *local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined8 auStack_e0 [3];
  int aiStack_c8 [10];
  int aiStack_a0 [18];
  int local_58;
  ulonglong local_48;
  
  local_100 = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_188;
  local_160 = L"HandleCacheGame_RetrieveFactionStatisticsReq";
  local_168 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xa4,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_144[0] = 0;
  local_148[0] = 1;
  local_140 = &DAT_7ff6741c3880;
  local_138 = 0;
  local_130 = 4;
  local_138 = (**(code **)(*DAT_7ff67421fd50 + 0x20))(DAT_7ff67421fd50,0x40,L"JobContext.cpp",0xac);
  sVar4 = FUN_7ff674132ab0(param_2,&DAT_7ff6741885fc,local_144);
  if (sVar4 == 0) {
    local_160 = L"HandleCacheGame_RetrieveFactionStatisticsReq";
    local_168 = L"cache packet handler";
    FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xac,L"[%s], %s; failed to decompose packet");
    local_148[0] = 2;
  }
  else {
    cVar3 = (**(code **)(local_140 + 8))(&local_140,local_148);
    if ((cVar3 != '\0') &&
       (cVar3 = (**(code **)(local_140 + 0x10))(&local_140,local_148), cVar3 != '\0')) {
      local_120 = 0;
      local_128 = 0;
      local_118 = 0;
      local_110 = 0;
      local_f8 = &DAT_7ff67417a430;
      local_f0 = 0;
      local_e8 = 0;
      FUN_7ff674096fd0(&local_f8,"hCcq;",0);
      local_f8 = &DAT_7ff67419e9b0;
      aiStack_c8[3] = -1;
      local_58 = -1;
      FUN_7ff6741321a0(&local_128);
      sVar4 = FUN_7ff6741323c0(&local_128,&local_f8,1,8);
      if (sVar4 != 0) {
        FUN_7ff67413a200(&local_f8,&local_128);
        iVar6 = 0;
        if (0 < local_130._4_4_) {
          lVar5 = 0;
          do {
            lVar1 = local_138;
            local_168 = *(wchar_t **)(lVar5 + 8 + local_138);
            sVar4 = FUN_7ff6741323c0(&local_128,&local_f8,2,(int)*(char *)(lVar5 + local_138));
            if (sVar4 == 0) {
              local_158 = (int)*(char *)(lVar5 + lVar1);
              local_150 = *(undefined8 *)(lVar5 + 8 + lVar1);
              local_160 = L"RetrieveFactionStatisticsJob::ComposeResponsePacket";
              local_168 = L"job context";
              FUN_7ff674131d20(0,L"JobContext.cpp",0xdc,
                               L"[%s], %s; failed to compose faction statistics list packet, factionId:%d, characterCount:%I64d"
                              );
              local_160 = L"HandleCacheGame_RetrieveFactionStatisticsReq";
              local_168 = L"cache packet handler";
              FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xc0,
                               L"[%s], %s; failed to compose retrieve faction statistics success packet"
                              );
              local_148[0] = 2;
              FUN_7ff674132010(&local_128);
              goto LAB_7ff6740cd003;
            }
            if (local_58 < 0) {
              local_e8 = CONCAT44(aiStack_c8[aiStack_c8[3]] + 1,(undefined4)local_e8);
            }
            else {
              aiStack_a0[(longlong)local_58 * 8] = aiStack_c8[aiStack_c8[3]] + 1;
            }
            *(short *)auStack_e0[aiStack_c8[3]] = *(short *)auStack_e0[aiStack_c8[3]] + 1;
            iVar6 = iVar6 + 1;
            lVar5 = lVar5 + 0x10;
          } while (iVar6 < local_130._4_4_);
        }
        FUN_7ff67413a4d0(&local_f8);
        uVar2 = local_118;
        FUN_7ff674143c80(local_118,*(undefined8 *)(param_1 + 0x108),*(undefined8 *)(param_1 + 0x120)
                        );
        local_108 = uVar2;
        (*(code *)0x7ffddd12d780)(param_1 + 0x18);
        FUN_7ff6741349a0(param_1,&local_108);
        (*(code *)0x7ffddd12d880)(param_1 + 0x18);
        local_160 = L"HandleCacheGame_RetrieveFactionStatisticsReq";
        local_168 = L"cache packet handler";
        FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xc6,
                         L"[%s], %s; sent retrieve faction statistics success ack");
        FUN_7ff674132010(&local_128);
        local_160 = L"HandleCacheGame_RetrieveFactionStatisticsReq";
        local_168 = L"cache packet handler";
        FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xc9,L"[%s], %s; <END PACKET HANDLER>");
        local_140 = &DAT_7ff6741c3880;
        if (local_138 == 0) {
          return 1;
        }
        (**(code **)(*DAT_7ff67421fd50 + 0x38))(DAT_7ff67421fd50,local_138,L"JobContext.cpp",0xb2);
        return 1;
      }
      local_160 = L"HandleCacheGame_RetrieveFactionStatisticsReq";
      local_168 = L"cache packet handler";
      FUN_7ff674131d20(0,L"CachePacketHandler.cpp",0xba,
                       L"[%s], %s; failed to compose retrieve faction statistics success packet");
      local_148[0] = 2;
      FUN_7ff674132010(&local_128);
    }
  }
LAB_7ff6740cd003:
  FUN_7ff674134520(param_1,&DAT_7ff6741884c8,9,(int)local_148[0]);
  local_158 = (int)local_148[0];
  local_160 = L"HandleCacheGame_RetrieveFactionStatisticsReq";
  local_168 = L"cache packet handler";
  FUN_7ff674131d20(3,L"CachePacketHandler.cpp",0xce,
                   L"[%s], %s; sent retrieve faction statistics failure ack, failReason:%d");
  local_160 = L"HandleCacheGame_RetrieveFactionStatisticsReq";
  local_168 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0xd0,L"[%s], %s; <END PACKET HANDLER>");
  local_140 = &DAT_7ff6741c3880;
  if (local_138 != 0) {
    (**(code **)(*DAT_7ff67421fd50 + 0x38))(DAT_7ff67421fd50,local_138,L"JobContext.cpp",0xb2);
  }
  return 1;
}



// ===== sub_65490  RetrieveSeasonContentsRankingRewardJob__ReplyFailure  size=696 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 RetrieveSeasonContentsRankingRewardJob__ReplyFailure(longlong param_1,undefined8 param_2)

{
  char cVar1;
  undefined1 auStack_2a8 [32];
  wchar_t *local_288;
  wchar_t *local_280;
  undefined8 local_278;
  int local_270;
  short local_268 [4];
  longlong local_260;
  undefined8 local_258;
  undefined8 local_250;
  undefined *local_248;
  undefined8 local_240;
  undefined2 local_238;
  longlong local_230;
  undefined2 local_228;
  undefined1 local_220 [488];
  ulonglong local_38;
  
  local_250 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_2a8;
  local_280 = L"HandleCacheGame_RetrieveSeasonContentsRankingRewardReq";
  local_288 = L"cache packet handler";
  local_260 = param_1;
  local_258 = param_2;
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x14fb,L"[%s], %s; <BEGIN PACKET HANDLER>");
  local_268[0] = 1;
  local_248 = &DAT_7ff6741c3c18;
  local_240 = 0;
  local_238 = 0;
  local_230 = 0;
  local_228 = 0;
  FUN_7ff67415857c(local_220,0,0x1e0);
  cVar1 = RetrieveSeasonContentsRankingRewardJob__Initialize(&local_248,&local_258);
  if (cVar1 == '\0') {
    local_280 = L"HandleCacheGame_RetrieveSeasonContentsRankingRewardReq";
    local_288 = L"cache packet handler";
    FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x1503,L"[%s], %s; <END PACKET HANDLER>");
    local_248 = &DAT_7ff6741c3c18;
    if (local_230 != 0) {
      (**(code **)(*DAT_7ff67421fd50 + 0x38))(DAT_7ff67421fd50,local_230,L"JobContext.cpp",0x1271);
    }
    return 0;
  }
  cVar1 = (**(code **)(local_248 + 8))(&local_248,local_268);
  if ((cVar1 == '\0') ||
     (cVar1 = (**(code **)(local_248 + 0x10))(&local_248,local_268), cVar1 == '\0')) {
    if (param_1 == 0) {
      local_278 = local_240;
      local_280 = L"RetrieveSeasonContentsRankingRewardJob::ReplyFailure";
      local_288 = L"job context";
      FUN_7ff674131d20(0,L"JobContext.cpp",0x12e2,
                       L"== CRASH == [%s], %s; invalid session, pcId:0x%I64X");
      local_280 = (wchar_t *)local_240;
      local_288 = L"RetrieveSeasonContentsRankingRewardJob::ReplyFailure";
      FUN_7ff674131110(L"JobContext.cpp",0x12e2,
                       L"== CRASH == [%s], %s; invalid session, pcId:0x%I64X",L"job context");
    }
    else {
      local_288 = (wchar_t *)CONCAT44(local_288._4_4_,(int)local_268[0]);
      FUN_7ff674134520(param_1,&DAT_7ff67418d0c4,0x10c,local_240);
      local_270 = (int)local_268[0];
      local_278 = local_240;
      local_280 = L"RetrieveSeasonContentsRankingRewardJob::ReplyFailure";
      local_288 = L"job context";
      FUN_7ff674131d20(0,L"JobContext.cpp",0x12e8,
                       L"[%s], %s; reply failure, pcId:0x%I64X, failReason:%d");
    }
  }
  else {
    RetrieveSeasonContentsRankingRewardJob__ReplySuccess(&local_248,&local_260);
  }
  local_280 = L"HandleCacheGame_RetrieveSeasonContentsRankingRewardReq";
  local_288 = L"cache packet handler";
  FUN_7ff674131d20(1,L"CachePacketHandler.cpp",0x150c,L"[%s], %s; <END PACKET HANDLER>");
  local_248 = &DAT_7ff6741c3c18;
  if (local_230 != 0) {
    (**(code **)(*DAT_7ff67421fd50 + 0x38))(DAT_7ff67421fd50,local_230,L"JobContext.cpp",0x1271);
  }
  return 1;
}



// ===== sub_71B10  InitializeSeasonContentsScheduleJob__Initialize  size=846 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 InitializeSeasonContentsScheduleJob__Initialize(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  short *psVar2;
  short sVar3;
  undefined8 uVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined1 auStack_d8 [32];
  wchar_t *local_b8;
  wchar_t *local_b0;
  longlong local_a8;
  longlong local_a0;
  int local_98;
  int local_90;
  undefined4 local_88;
  undefined4 local_80;
  undefined4 local_78;
  undefined *local_68;
  char *local_60;
  undefined4 local_58;
  int local_54;
  undefined4 local_50;
  short asStack_48 [4];
  int aiStack_40 [4];
  ulonglong local_30;
  
  local_30 = DAT_7ff674217020 ^ (ulonglong)auStack_d8;
  if (*param_2 == 0) {
    local_a8 = 0;
    local_b0 = L"InitializeSeasonContentsScheduleJob::Initialize";
    local_b8 = L"job context";
    FUN_7ff674131d20(0,L"JobContext.cpp",0x37,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p");
    local_b0 = (wchar_t *)*param_2;
    local_b8 = L"InitializeSeasonContentsScheduleJob::Initialize";
    FUN_7ff674131110(L"JobContext.cpp",0x37,L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",
                     L"job context");
    uVar4 = 0;
  }
  else {
    local_58 = 8;
    local_54 = 1;
    local_50 = 2;
    aiStack_40[3] = -1;
    local_60 = "hCchiii;";
    local_68 = &DAT_7ff67419ea30;
    psVar2 = *(short **)(*param_2 + 8);
    sVar3 = FUN_7ff67413a9a0(&local_68,psVar2 + 2,(ushort)(*psVar2 - 2) - 2);
    iVar5 = (int)sVar3;
    *(int *)(param_1 + 8) = iVar5;
    if ((iVar5 < 0) || (10 < iVar5)) {
      local_a0 = CONCAT44(local_a0._4_4_,10);
      local_a8 = CONCAT44(local_a8._4_4_,iVar5);
      local_b0 = L"InitializeSeasonContentsScheduleJob::Initialize";
      local_b8 = L"job context";
      FUN_7ff674131d20(0,L"JobContext.cpp",0x42,
                       L"[%s], %s; invalid parameter, seasonContentsScheduleListCount:%d, maxSeasonContentsScheduleListCount:%d"
                      );
      uVar4 = 0;
    }
    else {
      iVar6 = 0;
      if (0 < iVar5) {
        puVar7 = (undefined4 *)(param_1 + 0x14);
        do {
          lVar1 = (longlong)iVar6 * 0x10 + 0xc + param_1;
          if (*param_2 == 0) {
LAB_7ff6740f1deb:
            local_a8 = CONCAT44(local_a8._4_4_,iVar6);
            local_b0 = L"InitializeSeasonContentsScheduleJob::Initialize";
            local_b8 = L"job context";
            FUN_7ff674131d20(0,L"JobContext.cpp",0x4a,
                             L"[%s], %s; failed to decompose packet, index:%d");
            return 0;
          }
          local_a8 = lVar1 + 8;
          local_b0 = (wchar_t *)(lVar1 + 4);
          local_a0 = lVar1 + 0xc;
          local_b8 = (wchar_t *)(lVar1 + 2);
          sVar3 = FUN_7ff674132b50(*param_2,&local_68,5);
          if (sVar3 == 0) goto LAB_7ff6740f1deb;
          local_78 = puVar7[1];
          local_90 = (int)*(short *)((longlong)puVar7 + -6);
          local_98 = (int)*(char *)(puVar7 + -2);
          local_80 = *puVar7;
          local_88 = puVar7[-1];
          local_a0 = CONCAT44(local_a0._4_4_,iVar6);
          local_a8 = CONCAT44(local_a8._4_4_,*(undefined4 *)(param_1 + 8));
          local_b0 = L"InitializeSeasonContentsScheduleJob::Initialize";
          local_b8 = L"job context";
          FUN_7ff674131d20(1,L"JobContext.cpp",0x4e,
                           L"[%s], %s; initialize season contents schedule parsed, seasonContentsScheduleListCount:%d, index:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, ratingScoreMin:%d, ratingScoreMax:%d, defaultRatingScore:%d"
                          );
          iVar6 = iVar6 + 1;
          puVar7 = puVar7 + 4;
          local_54 = aiStack_40[aiStack_40[3]] + 1;
          asStack_48[aiStack_40[3]] = asStack_48[aiStack_40[3]] + -1;
        } while (iVar6 < *(int *)(param_1 + 8));
      }
      if ((aiStack_40[3] < 0) || (local_60[aiStack_40[aiStack_40[3]]] != 'C')) {
        FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
        FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
        FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
      }
      (**(code **)(local_68 + 0x38))(&local_68);
      uVar4 = 1;
    }
  }
  return uVar4;
}



// ===== sub_71E60  InitializeSeasonContentsScheduleJob__ReplySuccess  size=221 =====

void InitializeSeasonContentsScheduleJob__ReplySuccess(longlong *param_1)

{
  if (*param_1 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x5a,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"InitializeSeasonContentsScheduleJob::ReplySuccess",0);
    FUN_7ff674131110(L"JobContext.cpp",0x5a,L"== CRASH == [%s], %s; invalid parameter, session:0x%p"
                     ,L"job context",L"InitializeSeasonContentsScheduleJob::ReplySuccess",*param_1);
    return;
  }
  FUN_7ff674134520(*param_1,&DAT_7ff6741885fc,5);
  FUN_7ff674131d20(3,L"JobContext.cpp",0x5f,
                   L"[%s], %s; sent initialize season contents schedule success ack",L"job context",
                   L"InitializeSeasonContentsScheduleJob::ReplySuccess");
  return;
}



// ===== sub_71F40  InitializeSeasonContentsScheduleJob__ReplyFailure  size=237 =====

void InitializeSeasonContentsScheduleJob__ReplyFailure(longlong *param_1,short *param_2)

{
  undefined8 in_stack_ffffffffffffffe8;
  undefined4 uVar1;
  
  uVar1 = (undefined4)((ulonglong)in_stack_ffffffffffffffe8 >> 0x20);
  if (*param_1 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x67,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"InitializeSeasonContentsScheduleJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0x67,L"== CRASH == [%s], %s; invalid parameter, session:0x%p"
                     ,L"job context",L"InitializeSeasonContentsScheduleJob::ReplyFailure",*param_1);
    return;
  }
  FUN_7ff674134520(*param_1,&DAT_7ff6741884c8,6,(int)*param_2);
  FUN_7ff674131d20(3,L"JobContext.cpp",0x6c,
                   L"[%s], %s; sent initialize season contents schedule failure ack, failReason:%d",
                   L"job context",L"InitializeSeasonContentsScheduleJob::ReplyFailure",
                   CONCAT44(uVar1,(int)*param_2));
  return;
}



// ===== sub_72030  InitializeSeasonContentsScheduleJob__verifyParameter  size=318 =====

undefined8
InitializeSeasonContentsScheduleJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  int iVar1;
  short *psVar2;
  longlong lVar3;
  int iVar4;
  
  iVar1 = *(int *)(param_1 + 8);
  if ((iVar1 < 0) || (10 < iVar1)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x76,
                     L"[%s], %s; invalid parameter, seasonContentsScheduleListCount:%d, maxSeasonContentsScheduleListCount:%d"
                     ,L"job context",L"InitializeSeasonContentsScheduleJob::verifyParameter",iVar1,
                     10);
    *param_2 = 4;
    return 0;
  }
  iVar4 = 0;
  if (0 < iVar1) {
    psVar2 = (short *)(param_1 + 0xe);
    do {
      if (((((char)psVar2[-1] < '\0') || (*psVar2 < 0)) || (*(int *)(psVar2 + 1) < 0)) ||
         (((*(int *)(psVar2 + 3) < 0 || (*(int *)(psVar2 + 5) < 0)) ||
          (*(int *)(psVar2 + 3) < *(int *)(psVar2 + 1))))) {
        lVar3 = (longlong)iVar4;
        FUN_7ff674131d20(0,L"JobContext.cpp",0x84,
                         L"[%s], %s; invalid parameter, seasonContentsScheduleListCount:%d, index:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, ratingScoreMin:%d, ratingScoreMax:%d, defaultRatingScore:%d"
                         ,L"job context",L"InitializeSeasonContentsScheduleJob::verifyParameter",
                         iVar1,iVar4,(int)*(char *)(param_1 + 0xc + lVar3 * 0x10),
                         (int)*(short *)(param_1 + 0xe + lVar3 * 0x10),
                         *(undefined4 *)(param_1 + 0x10 + lVar3 * 0x10),
                         *(undefined4 *)(param_1 + 0x14 + lVar3 * 0x10),
                         *(undefined4 *)(param_1 + 0x18 + lVar3 * 0x10));
        *param_2 = 4;
        return 0;
      }
      iVar4 = iVar4 + 1;
      psVar2 = psVar2 + 8;
    } while (iVar4 < iVar1);
  }
  return 1;
}



// ===== sub_72170  InitializeSeasonContentsScheduleJob__handleJob  size=320 =====

undefined8 InitializeSeasonContentsScheduleJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined8 uVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  short *psVar6;
  undefined4 local_res18 [2];
  
  iVar4 = 0;
  local_res18[0] = 0;
  cVar1 = CacheDB__InitializeSeasonContentsSchedule(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x93,
                     L"[%s], %s; failed to initialize season contents schedule, seasonContentsScheduleListCount:%d"
                     ,L"job context",L"InitializeSeasonContentsScheduleJob::handleJob",
                     *(undefined4 *)(param_1 + 8));
    *param_2 = 3;
    uVar2 = 0;
  }
  else {
    iVar5 = *(int *)(param_1 + 8);
    if (0 < iVar5) {
      puVar3 = (undefined4 *)(param_1 + 0x14);
      psVar6 = (short *)(param_1 + 0xac);
      do {
        FUN_7ff674131d20(1,L"JobContext.cpp",0x9a,
                         L"[%s], %s; succeeded to initialize season contents schedule, seasonContentsScheduleListCount:%d, index:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, ratingScoreMin:%d, ratingScoreMax:%d, defaultRatingScore:%d, oldSeasonContentsSchedule:%d"
                         ,L"job context",L"InitializeSeasonContentsScheduleJob::handleJob",iVar5,
                         iVar4,(int)*(char *)(puVar3 + -2),(int)*(short *)((longlong)puVar3 + -6),
                         puVar3[-1],*puVar3,puVar3[1],(int)*psVar6);
        iVar5 = *(int *)(param_1 + 8);
        iVar4 = iVar4 + 1;
        psVar6 = psVar6 + 1;
        puVar3 = puVar3 + 4;
      } while (iVar4 < iVar5);
    }
    uVar2 = 1;
  }
  return uVar2;
}



// ===== sub_72370  RetrieveFactionStatisticsJob__handleJob  size=190 =====

undefined8 RetrieveFactionStatisticsJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = FUN_7ff67409b120(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xb9,
                     L"[%s], %s; failed to retrieve faction statistics, dbRetValue:%d",
                     L"job context",L"RetrieveFactionStatisticsJob::handleJob",local_res18[0]);
    *param_2 = 3;
    return 0;
  }
  FUN_7ff674131d20(1,L"JobContext.cpp",0xbe,
                   L"[%s], %s; succeeded to retrieve faction statistics, factionStatisticsCount:%d",
                   L"job context",L"RetrieveFactionStatisticsJob::handleJob",
                   *(undefined4 *)(param_1 + 0x14));
  return 1;
}



// ===== sub_72430  RetrieveFactionStatisticsJob__addStatistics  size=229 =====

ulonglong RetrieveFactionStatisticsJob__addStatistics(longlong param_1,undefined8 *param_2)

{
  int iVar1;
  undefined8 uVar2;
  longlong lVar3;
  ulonglong uVar4;
  
  if (*(int *)(param_1 + 0x10) <= *(int *)(param_1 + 0x14)) {
    lVar3 = (**(code **)(*DAT_7ff67421fd50 + 0x30))
                      (DAT_7ff67421fd50,*(undefined8 *)(param_1 + 8),
                       (longlong)(*(int *)(param_1 + 0x10) * 2) << 4,
                       (longlong)*(int *)(param_1 + 0x14) << 4,L"JobContext.cpp",0xc5);
    if (lVar3 == 0) {
      uVar4 = FUN_7ff674131d20(0,L"JobContext.cpp",199,
                               L"[%s], %s; failed to realloc faction statistics list, totalCount:%d, currCount:%d"
                               ,L"job context",L"RetrieveFactionStatisticsJob::addStatistics",
                               *(undefined4 *)(param_1 + 0x10),*(undefined4 *)(param_1 + 0x14));
      return uVar4 & 0xffffffffffffff00;
    }
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) << 1;
    *(longlong *)(param_1 + 8) = lVar3;
  }
  iVar1 = *(int *)(param_1 + 0x14);
  lVar3 = *(longlong *)(param_1 + 8);
  *(undefined8 *)(lVar3 + (longlong)iVar1 * 0x10) = *param_2;
  uVar2 = param_2[1];
  *(undefined8 *)(lVar3 + 8 + (longlong)iVar1 * 0x10) = uVar2;
  *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}



// ===== sub_72520  DeleteCharacterJob__verifyParameter  size=109 =====

ulonglong DeleteCharacterJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  if (lVar1 < 1) {
    uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0x107,
                             L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X",
                             L"job context",L"DeleteCharacterJob::verifyParameter",
                             *(undefined8 *)(param_1 + 8),lVar1);
    *param_2 = 0xe;
    return uVar2 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
}



// ===== sub_72590  DeleteCharacterJob__handleJob  size=753 =====

undefined8 DeleteCharacterJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  longlong lVar2;
  int local_res18 [4];
  undefined8 in_stack_ffffffffffffff28;
  undefined4 uVar3;
  undefined8 in_stack_ffffffffffffff38;
  undefined4 uVar4;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffff38 >> 0x20);
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffff28 >> 0x20);
  lVar2 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),*(undefined8 *)(param_1 + 0x10)
                          );
  if (lVar2 != 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x113,
                     L"[%s], %s; character already loaded, tid:0x%I64X, pcId:0x%I64X",L"job context"
                     ,L"DeleteCharacterJob::handleJob",*(undefined8 *)(param_1 + 8),
                     *(undefined8 *)(param_1 + 0x10));
    *param_2 = 0xf;
    FUN_7ff674081210(lVar2,L"JobContext.cpp",0x131);
    return 0;
  }
  local_res18[0] = 0;
  cVar1 = CacheDB__DeleteCharacter(local_res18,param_1);
  if (cVar1 != '\0') {
    FUN_7ff674131d20(1,L"JobContext.cpp",300,
                     L"[%s], %s; succeeded to delete character, tid:0x%I64X, pcId:0x%I64X, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, race:%d, sex:%d, job:%d, characterName:%s, level:%d, masteryLevel:%d"
                     ,L"job context",L"DeleteCharacterJob::handleJob",*(undefined8 *)(param_1 + 8),
                     *(undefined8 *)(param_1 + 0x10),CONCAT44(uVar4,*(undefined4 *)(param_1 + 0x20))
                     ,*(undefined2 *)(param_1 + 0x24),*(undefined2 *)(param_1 + 0x26),
                     *(undefined1 *)(param_1 + 0x28),*(undefined1 *)(param_1 + 0x29),
                     *(undefined1 *)(param_1 + 0x2a),*(undefined1 *)(param_1 + 0x2b),
                     *(undefined1 *)(param_1 + 0x2c),*(undefined1 *)(param_1 + 0x2d),
                     *(undefined1 *)(param_1 + 0x2e),*(undefined1 *)(param_1 + 0x2f),
                     (int)*(char *)(param_1 + 0x30),(int)*(char *)(param_1 + 0x31),
                     (int)*(char *)(param_1 + 0x32),param_1 + 0x34,(int)*(char *)(param_1 + 0x76),
                     (int)*(char *)(param_1 + 0x77));
    return 1;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",0x11a,
                   L"[%s], %s; failed to delete character, dbRetValue:%d, tid:0x%I64X, pcId:0x%I64X"
                   ,L"job context",L"DeleteCharacterJob::handleJob",CONCAT44(uVar3,local_res18[0]),
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10));
  if (local_res18[0] == 2) {
    *param_2 = 0x10;
    return 0;
  }
  if (local_res18[0] == 3) {
    *param_2 = 0x11;
    return 0;
  }
  if (local_res18[0] == 4) {
    *param_2 = 0x12;
    return 0;
  }
  *param_2 = 3;
  return 0;
}



// ===== sub_72890  RestoreCharacterJob__verifyParameter  size=109 =====

ulonglong RestoreCharacterJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  if (lVar1 < 1) {
    uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0x145,
                             L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X",
                             L"job context",L"RestoreCharacterJob::verifyParameter",
                             *(undefined8 *)(param_1 + 8),lVar1);
    *param_2 = 0x13;
    return uVar2 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
}



// ===== sub_72900  RestoreCharacterJob__handleJob  size=382 =====

undefined8 RestoreCharacterJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined2 uVar2;
  longlong lVar3;
  int local_res8 [2];
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar4;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  lVar3 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),*(undefined8 *)(param_1 + 0x10)
                          );
  if (lVar3 != 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x151,
                     L"[%s], %s; character already loaded, tid:0x%I64X, pcId:0x%I64X",L"job context"
                     ,L"RestoreCharacterJob::handleJob",*(undefined8 *)(param_1 + 8),
                     *(undefined8 *)(param_1 + 0x10));
    *param_2 = 0x14;
    FUN_7ff674081210(lVar3,L"JobContext.cpp",0x169);
    return 0;
  }
  local_res8[0] = 0;
  cVar1 = CacheDB__RestoreCharacter(local_res8,param_1);
  if (cVar1 != '\0') {
    FUN_7ff674131d20(1,L"JobContext.cpp",0x164,
                     L"[%s], %s; succeeded to restore character, tid:0x%I64X, pcId:0x%I64X",
                     L"job context",L"RestoreCharacterJob::handleJob",*(undefined8 *)(param_1 + 8),
                     *(undefined8 *)(param_1 + 0x10));
    return 1;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",0x158,
                   L"[%s], %s; failed to restore character, dbRetValue:%d, tid:0x%I64X, pcId:0x%I64X"
                   ,L"job context",L"RestoreCharacterJob::handleJob",CONCAT44(uVar4,local_res8[0]),
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10));
  uVar2 = 3;
  if (local_res8[0] == 2) {
    uVar2 = 0x15;
  }
  *param_2 = uVar2;
  return 0;
}



// ===== sub_72A80  InitializeSeasonContentsCombatRecordJob__verifyParameter  size=231 =====

undefined8
InitializeSeasonContentsCombatRecordJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  short sVar2;
  ushort *puVar3;
  longlong lVar4;
  int iVar5;
  undefined8 uVar6;
  undefined4 uVar7;
  
  if (*(longlong *)(param_1 + 8) < 1) {
    sVar2 = *(short *)(param_1 + 0x16);
    uVar7 = *(undefined4 *)(param_1 + 0x18);
    cVar1 = *(char *)(param_1 + 0x14);
    uVar6 = 0x17f;
LAB_7ff6740f2ab6:
    FUN_7ff674131d20(0,L"JobContext.cpp",uVar6,
                     L"[%s], %s; invalid parameter, pcId:0x%I64X, seasonContentsType:%d, newScheduleNumber:%d, newDefaultRatingScore:%d"
                     ,L"job context",L"InitializeSeasonContentsCombatRecordJob::verifyParameter",
                     *(longlong *)(param_1 + 8),(int)cVar1,(int)sVar2,uVar7);
    *param_2 = 0xae;
    return 0;
  }
  iVar5 = 0;
  if (0 < *(int *)(param_1 + 0x10)) {
    puVar3 = (ushort *)(param_1 + 0x16);
    do {
      if ((((char)puVar3[-1] < '\0') || (0x7fff < *puVar3)) || (*(int *)(puVar3 + 1) < 0)) {
        lVar4 = (longlong)iVar5;
        uVar6 = 0x187;
        sVar2 = *(short *)(param_1 + 0x16 + lVar4 * 0xc);
        uVar7 = *(undefined4 *)(param_1 + (lVar4 * 3 + 6) * 4);
        cVar1 = *(char *)(param_1 + 0x14 + lVar4 * 0xc);
        goto LAB_7ff6740f2ab6;
      }
      iVar5 = iVar5 + 1;
      puVar3 = puVar3 + 6;
    } while (iVar5 < *(int *)(param_1 + 0x10));
  }
  return 1;
}



// ===== sub_72B70  InitializeSeasonContentsCombatRecordJob__handleJob  size=448 =====

undefined8 InitializeSeasonContentsCombatRecordJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined8 uVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 local_res8 [2];
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar5;
  
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  if (*(int *)(param_1 + 0x10) < 1) {
    FUN_7ff674131d20(1,L"JobContext.cpp",0x193,
                     L"[%s], %s; skip to initialize season contents combat record, no init info, pcId:0x%I64X, initCount:%d"
                     ,L"job context",L"InitializeSeasonContentsCombatRecordJob::handleJob",
                     *(undefined8 *)(param_1 + 8),*(int *)(param_1 + 0x10));
    return 1;
  }
  iVar4 = 0;
  local_res8[0] = 0;
  cVar1 = CacheDB__InitializeSeasonContentsCombatRecord(local_res8,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x199,
                     L"[%s], %s; failed to initialize season contents combat record, dbRetValue:%d",
                     L"job context",L"InitializeSeasonContentsCombatRecordJob::handleJob",
                     CONCAT44(uVar5,local_res8[0]));
    *param_2 = 3;
    uVar2 = 0;
  }
  else {
    if (0 < *(int *)(param_1 + 0x10)) {
      puVar3 = (undefined4 *)(param_1 + 0x18);
      do {
        if (*(char *)(puVar3 + 1) == '\0') {
          FUN_7ff674131d20(1,L"JobContext.cpp",0x1a3,
                           L"[%s], %s; skip to initialize season contents combat record, already has lastest schedule number, pcId:0x%I64X, seasonContentsType:%d, newScheduleNumber:%d, newDefaultRatingScore:%d"
                           ,L"job context",L"InitializeSeasonContentsCombatRecordJob::handleJob",
                           *(undefined8 *)(param_1 + 8),(int)*(char *)(puVar3 + -1),
                           (int)*(short *)((longlong)puVar3 + -2),*puVar3);
        }
        else {
          FUN_7ff674131d20(1,L"JobContext.cpp",0x1a0,
                           L"[%s], %s; succeeded to initialize season contents combat record, pcId:0x%I64X, seasonContentsType:%d, newScheduleNumber:%d, newDefaultRatingScore:%d, oldScheduleNumber:%d"
                           ,L"job context",L"InitializeSeasonContentsCombatRecordJob::handleJob",
                           *(undefined8 *)(param_1 + 8),(int)*(char *)(puVar3 + -1),
                           (int)*(short *)((longlong)puVar3 + -2),*puVar3,
                           (int)*(short *)((longlong)puVar3 + 6));
        }
        iVar4 = iVar4 + 1;
        puVar3 = puVar3 + 3;
      } while (iVar4 < *(int *)(param_1 + 0x10));
    }
    uVar2 = 1;
  }
  return uVar2;
}



// ===== sub_72D30  InitializeSeasonContentsTimeAttackRecordJob__verifyParameter  size=185 =====

undefined8
InitializeSeasonContentsTimeAttackRecordJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  short sVar2;
  ushort *puVar3;
  int iVar4;
  undefined8 uVar5;
  
  if (*(longlong *)(param_1 + 8) < 1) {
    sVar2 = *(short *)(param_1 + 0x16);
    cVar1 = *(char *)(param_1 + 0x14);
    uVar5 = 0x1ba;
LAB_7ff6740f2d53:
    FUN_7ff674131d20(0,L"JobContext.cpp",uVar5,
                     L"[%s], %s; invalid parameter, pcId:0x%I64X, seasonContentsType:%d, newScheduleNumber:%d"
                     ,L"job context",L"InitializeSeasonContentsTimeAttackRecordJob::verifyParameter"
                     ,*(longlong *)(param_1 + 8),(int)cVar1,(int)sVar2);
    *param_2 = 0xae;
    return 0;
  }
  iVar4 = 0;
  if (0 < *(int *)(param_1 + 0x10)) {
    puVar3 = (ushort *)(param_1 + 0x16);
    do {
      if (((char)puVar3[-1] < '\0') || (0x7fff < *puVar3)) {
        sVar2 = *(short *)(param_1 + 0x16 + (longlong)iVar4 * 8);
        cVar1 = *(char *)(param_1 + 0x14 + (longlong)iVar4 * 8);
        uVar5 = 0x1c2;
        goto LAB_7ff6740f2d53;
      }
      iVar4 = iVar4 + 1;
      puVar3 = puVar3 + 4;
    } while (iVar4 < *(int *)(param_1 + 0x10));
  }
  return 1;
}



// ===== sub_72DF0  InitializeSeasonContentsTimeAttackRecordJob__handleJob  size=426 =====

undefined8
InitializeSeasonContentsTimeAttackRecordJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined8 uVar2;
  short *psVar3;
  int iVar4;
  undefined4 local_res8 [2];
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar5;
  
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  if (*(int *)(param_1 + 0x10) < 1) {
    FUN_7ff674131d20(1,L"JobContext.cpp",0x1ce,
                     L"[%s], %s; skip to initialize season contents best record, no init info, pcId:0x%I64X, initCount:%d"
                     ,L"job context",L"InitializeSeasonContentsTimeAttackRecordJob::handleJob",
                     *(undefined8 *)(param_1 + 8),*(int *)(param_1 + 0x10));
    return 1;
  }
  iVar4 = 0;
  local_res8[0] = 0;
  cVar1 = CacheDB__InitializeSeasonContentsTimeAttackRecord(local_res8,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1d4,
                     L"[%s], %s; failed to initialize season contents best record, dbRetValue:%d",
                     L"job context",L"InitializeSeasonContentsTimeAttackRecordJob::handleJob",
                     CONCAT44(uVar5,local_res8[0]));
    *param_2 = 3;
    uVar2 = 0;
  }
  else {
    if (0 < *(int *)(param_1 + 0x10)) {
      psVar3 = (short *)(param_1 + 0x16);
      do {
        if ((char)psVar3[1] == '\0') {
          FUN_7ff674131d20(1,L"JobContext.cpp",0x1de,
                           L"[%s], %s; skip to initialize season contents best record, already has lastest schedule number, pcId:0x%I64X, seasonContentsType:%d, newScheduleNumber:%d"
                           ,L"job context",L"InitializeSeasonContentsTimeAttackRecordJob::handleJob"
                           ,*(undefined8 *)(param_1 + 8),(int)(char)psVar3[-1],(int)*psVar3);
        }
        else {
          FUN_7ff674131d20(1,L"JobContext.cpp",0x1db,
                           L"[%s], %s; succeeded to initialize season contents best record, pcId:0x%I64X, seasonContentsType:%d, newScheduleNumber:%d, oldScheduleNumber:%d"
                           ,L"job context",L"InitializeSeasonContentsTimeAttackRecordJob::handleJob"
                           ,*(undefined8 *)(param_1 + 8),(int)(char)psVar3[-1],(int)*psVar3,
                           (int)psVar3[2]);
        }
        iVar4 = iVar4 + 1;
        psVar3 = psVar3 + 4;
      } while (iVar4 < *(int *)(param_1 + 0x10));
    }
    uVar2 = 1;
  }
  return uVar2;
}



// ===== sub_72FA0  InitializeTrainingSkillJob__verifyParameter  size=380 =====

ulonglong InitializeTrainingSkillJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  ulonglong uVar2;
  int iVar3;
  undefined8 uVar4;
  longlong lVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  
  cVar1 = *(char *)(param_1 + 8);
  if (cVar1 == '\0') {
    return 1;
  }
  if (cVar1 == '\x01') {
    lVar5 = *(longlong *)(param_1 + 0x10);
    if ((((((0 < lVar5) && (0 < *(int *)(param_1 + 0x18))) && (0 < *(int *)(param_1 + 0x1c))) &&
         ((0 < *(int *)(param_1 + 0x20) && (0 < *(int *)(param_1 + 0x24))))) &&
        ((0 < *(int *)(param_1 + 0x28) &&
         ((0 < *(int *)(param_1 + 0x2c) && (0 < *(int *)(param_1 + 0x30))))))) &&
       ((0 < *(int *)(param_1 + 0x34) &&
        ((0 < *(int *)(param_1 + 0x38) && (0 < *(int *)(param_1 + 0x3c))))))) {
      return 1;
    }
    uVar15 = *(undefined4 *)(param_1 + 0x3c);
    uVar4 = 0x215;
    uVar14 = *(undefined4 *)(param_1 + 0x38);
    uVar13 = *(undefined4 *)(param_1 + 0x34);
    uVar12 = *(undefined4 *)(param_1 + 0x30);
    uVar11 = *(undefined4 *)(param_1 + 0x2c);
    uVar10 = *(undefined4 *)(param_1 + 0x28);
    uVar9 = *(undefined4 *)(param_1 + 0x24);
    uVar8 = *(undefined4 *)(param_1 + 0x20);
    uVar7 = *(undefined4 *)(param_1 + 0x1c);
    uVar6 = *(undefined4 *)(param_1 + 0x18);
    iVar3 = 1;
  }
  else {
    iVar3 = (int)cVar1;
    uVar15 = *(undefined4 *)(param_1 + 0x3c);
    uVar14 = *(undefined4 *)(param_1 + 0x38);
    uVar13 = *(undefined4 *)(param_1 + 0x34);
    uVar12 = *(undefined4 *)(param_1 + 0x30);
    uVar11 = *(undefined4 *)(param_1 + 0x2c);
    uVar10 = *(undefined4 *)(param_1 + 0x28);
    uVar9 = *(undefined4 *)(param_1 + 0x24);
    uVar8 = *(undefined4 *)(param_1 + 0x20);
    uVar7 = *(undefined4 *)(param_1 + 0x1c);
    uVar6 = *(undefined4 *)(param_1 + 0x18);
    lVar5 = *(longlong *)(param_1 + 0x10);
    uVar4 = 0x202;
  }
  uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",uVar4,
                           L"[%s], %s; invalid parameter, initialize:%d, pcId:0x%I64X, blade_master:%d, kungfu_fighter:%d, force_master:%d, shooter:%d, destroyer:%d, summoner:%d, assassin:%d, sword_master:%d, warlock:%d, soul_fighter:%d"
                           ,L"job context",L"InitializeTrainingSkillJob::verifyParameter",iVar3,
                           lVar5,uVar6,uVar7,uVar8,uVar9,uVar10,uVar11,uVar12,uVar13,uVar14,uVar15);
  *param_2 = 0xae;
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_73120  InitializeTrainingSkillJob__handleJob  size=238 =====

undefined8 InitializeTrainingSkillJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res8 [2];
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar2;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar3;
  
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  uVar2 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  if (*(char *)(param_1 + 8) != '\0') {
    local_res8[0] = 0;
    cVar1 = CacheDB__InitializeTrainingSkill(local_res8,param_1);
    if (cVar1 == '\0') {
      FUN_7ff674131d20(0,L"JobContext.cpp",0x224,
                       L"[%s], %s; failed to initialize training skill, dbRetValue:%d, pcId:0x%I64X"
                       ,L"job context",L"InitializeTrainingSkillJob::handleJob",
                       CONCAT44(uVar2,local_res8[0]),*(undefined8 *)(param_1 + 0x10));
      *param_2 = 3;
      return 0;
    }
    if (*(char *)(param_1 + 0x40) != '\0') {
      FUN_7ff674131d20(1,L"JobContext.cpp",0x22a,
                       L"[%s], %s; succeeded to initialize training skill, pcId:0x%I64X, oldSkillVersion:%d, newSkillVersion:%d"
                       ,L"job context",L"InitializeTrainingSkillJob::handleJob",
                       *(undefined8 *)(param_1 + 0x10),
                       CONCAT44(uVar3,*(undefined4 *)(param_1 + 0x44)),
                       *(undefined4 *)(param_1 + 0x48));
    }
  }
  return 1;
}



// ===== sub_73210  InitializeRandomStoreJob__verifyParameter  size=321 =====

undefined8 InitializeRandomStoreJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  short *psVar2;
  uint uVar3;
  int iVar4;
  undefined8 uVar5;
  longlong lVar6;
  undefined8 uVar7;
  
  cVar1 = *(char *)(param_1 + 8);
  if (cVar1 == '\0') {
    return 1;
  }
  if (cVar1 == '\x01') {
    lVar6 = *(longlong *)(param_1 + 0x10);
    if ((0 < lVar6) && (-1 < *(longlong *)(param_1 + 0x18))) {
      uVar3 = 0;
      psVar2 = (short *)(param_1 + 0x20);
      do {
        if (*psVar2 < 1) {
          FUN_7ff674131d20(0,L"JobContext.cpp",600,
                           L"[%s], %s; invalid parameter, initialize:%d, pcId:0x%I64X, newScheduleNumber:%I64d, randomStoreNumber:%d, newSlotCount:%d"
                           ,L"job context",L"InitializeRandomStoreJob::verifyParameter",1,lVar6,
                           *(longlong *)(param_1 + 0x18),uVar3 + 1,(int)*psVar2);
          *param_2 = 0xae;
          return 0;
        }
        uVar3 = uVar3 + 1;
        psVar2 = psVar2 + 1;
      } while (uVar3 < 2);
      return 1;
    }
    uVar7 = *(undefined8 *)(param_1 + 0x18);
    uVar5 = 0x251;
    iVar4 = 1;
  }
  else {
    uVar7 = *(undefined8 *)(param_1 + 0x18);
    iVar4 = (int)cVar1;
    lVar6 = *(longlong *)(param_1 + 0x10);
    uVar5 = 0x247;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",uVar5,
                   L"[%s], %s; invalid parameter, initialize:%d, pcId:0x%I64X, newScheduleNumber:%I64d"
                   ,L"job context",L"InitializeRandomStoreJob::verifyParameter",iVar4,lVar6,uVar7);
  *param_2 = 0xae;
  return 0;
}



// ===== sub_73360  InitializeRandomStoreJob__handleJob  size=267 =====

undefined8 InitializeRandomStoreJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res8 [2];
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar2;
  
  uVar2 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  if (*(char *)(param_1 + 8) != '\0') {
    local_res8[0] = 0;
    cVar1 = CacheDB__InitializeRandomStore(local_res8,param_1);
    if (cVar1 == '\0') {
      FUN_7ff674131d20(0,L"JobContext.cpp",0x268,
                       L"[%s], %s; failed to initialize random store, dbRetValue:%d, initialize:%d, pcId:0x%I64X, newScheduleNumber:%I64d"
                       ,L"job context",L"InitializeRandomStoreJob::handleJob",local_res8[0],
                       CONCAT44(uVar2,(int)*(char *)(param_1 + 8)),*(undefined8 *)(param_1 + 0x10),
                       *(undefined8 *)(param_1 + 0x18));
      *param_2 = 3;
      return 0;
    }
    if (*(char *)(param_1 + 0x24) != '\0') {
      FUN_7ff674131d20(1,L"JobContext.cpp",0x26e,
                       L"[%s], %s; succeeded to initialize random store, initialize:%d, pcId:0x%I64X, newScheduleNumber:%I64d, oldScheduleNumber:%I64d"
                       ,L"job context",L"InitializeRandomStoreJob::handleJob",
                       (int)*(char *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                       *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x28));
    }
  }
  return 1;
}



// ===== sub_73470  InitializeDuelBotTrainingRoomScoreJob__verifyParameter  size=178 =====

undefined8
InitializeDuelBotTrainingRoomScoreJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  short sVar2;
  int iVar3;
  undefined8 uVar4;
  longlong lVar5;
  
  cVar1 = *(char *)(param_1 + 8);
  if (cVar1 == '\0') {
    return 1;
  }
  if (cVar1 == '\x01') {
    lVar5 = *(longlong *)(param_1 + 0x10);
    if ((0 < lVar5) && (0 < *(short *)(param_1 + 0x18))) {
      return 1;
    }
    sVar2 = *(short *)(param_1 + 0x18);
    uVar4 = 0x295;
    iVar3 = 1;
  }
  else {
    sVar2 = *(short *)(param_1 + 0x18);
    iVar3 = (int)cVar1;
    lVar5 = *(longlong *)(param_1 + 0x10);
    uVar4 = 0x28b;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",uVar4,
                   L"[%s], %s; invalid parameter, initialize:%d, pcId:0x%I64X, duelBotTrainingRoomVersion:%d"
                   ,L"job context",L"InitializeDuelBotTrainingRoomScoreJob::verifyParameter",iVar3,
                   lVar5,(int)sVar2);
  *param_2 = 0xae;
  return 0;
}



// ===== sub_73530  InitializeDuelBotTrainingRoomScoreJob__handleJob  size=238 =====

undefined8 InitializeDuelBotTrainingRoomScoreJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res8 [2];
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar2;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar3;
  
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  uVar2 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  if (*(char *)(param_1 + 8) != '\0') {
    local_res8[0] = 0;
    cVar1 = CacheDB__InitializeDuelBotTrainingRoomScore(local_res8,param_1);
    if (cVar1 == '\0') {
      FUN_7ff674131d20(0,L"JobContext.cpp",0x2a4,
                       L"[%s], %s; failed to initialize duel bot training room score, dbRetValue:%d, pcId:0x%I64X"
                       ,L"job context",L"InitializeDuelBotTrainingRoomScoreJob::handleJob",
                       CONCAT44(uVar2,local_res8[0]),*(undefined8 *)(param_1 + 0x10));
      *param_2 = 3;
      return 0;
    }
    if (*(char *)(param_1 + 0x1a) != '\0') {
      FUN_7ff674131d20(1,L"JobContext.cpp",0x2aa,
                       L"[%s], %s; succeeded to initialize duel bot training room score, pcId:0x%I64X, oldVersion:%d, newVersion:%d"
                       ,L"job context",L"InitializeDuelBotTrainingRoomScoreJob::handleJob",
                       *(undefined8 *)(param_1 + 0x10),
                       CONCAT44(uVar3,*(undefined4 *)(param_1 + 0x1c)),
                       *(undefined4 *)(param_1 + 0x20));
    }
  }
  return 1;
}



// ===== sub_736F0  PreLoadSeasonContentsCombatRecordJob__Initialize  size=339 =====

bool PreLoadSeasonContentsCombatRecordJob__Initialize(longlong param_1,longlong *param_2)

{
  short sVar1;
  undefined *local_38;
  undefined *local_30;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x2cc,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"PreLoadSeasonContentsCombatRecordJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0x2cc,L"== CRASH == [%s], %s; invalid parameter, packet:0x%p"
                     ,L"job context",L"PreLoadSeasonContentsCombatRecordJob::Initialize",*param_2);
  }
  local_30 = &DAT_7ff674179fdc;
  local_28 = 3;
  local_38 = &DAT_7ff67419e9f0;
  local_24 = 1;
  local_20 = 2;
  sVar1 = FUN_7ff674132b50(*param_2,&local_38,2,param_1 + 8,(undefined8 *)(param_1 + 0x10));
  if (sVar1 != 0) {
    FUN_7ff674131d20(1,L"JobContext.cpp",0x2d9,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64x, pcid:0x%I64x",L"job context",
                     L"PreLoadSeasonContentsCombatRecordJob::Initialize",
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10));
  }
  else {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x2d5,
                     L"[%s], %s; failed to decompose pre load season contents combat record packet",
                     L"job context",L"PreLoadSeasonContentsCombatRecordJob::Initialize");
  }
  return sVar1 != 0;
}



// ===== sub_73850  PreLoadSeasonContentsCombatRecordJob__ReplySuccess  size=674 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void PreLoadSeasonContentsCombatRecordJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_178 [32];
  wchar_t *local_158;
  wchar_t *local_150;
  undefined8 local_148;
  undefined8 local_140;
  undefined2 local_138 [4];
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
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_178;
  if (*param_2 == 0) {
    local_148 = 0;
    local_150 = L"PreLoadSeasonContentsCombatRecordJob::ReplySuccess";
    local_158 = L"job context";
    FUN_7ff674131d20(0,L"JobContext.cpp",0x2e1,
                     L"== CRASH == [%s], %s; invalid paraemter, session:0x%p");
    local_150 = (wchar_t *)*param_2;
    local_158 = L"PreLoadSeasonContentsCombatRecordJob::ReplySuccess";
    FUN_7ff674131110(L"JobContext.cpp",0x2e1,
                     L"== CRASH == [%s], %s; invalid paraemter, session:0x%p",L"job context");
  }
  else {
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
    local_f8 = 0xe2;
    FUN_7ff674096fd0(&local_e0,"hiqqCchiiiiiiii;",2);
    local_120 = &local_100;
    FUN_7ff674132240(&local_120,&local_e0);
    sVar2 = FUN_7ff674097190(local_128,2,*(undefined8 *)(param_1 + 8),
                             *(undefined8 *)(param_1 + 0x10));
    if (sVar2 == 0) {
      local_140 = *(undefined8 *)(param_1 + 0x10);
      local_148 = *(undefined8 *)(param_1 + 8);
      local_150 = L"PreLoadSeasonContentsCombatRecordJob::ReplySuccess";
      local_158 = L"job context";
      FUN_7ff674131d20(0,L"JobContext.cpp",0x2ec,
                       L"[%s], %s; failed to compose pre load season contents combat record step1gameTid:0x%I64x, pcid:0x%I64x"
                      );
      local_138[0] = 2;
      PreLoadSeasonContentsCombatRecordJob__ReplyFailure(param_1,param_2,local_138);
    }
    else {
      cVar1 = FUN_7ff6740f3c20(param_1,local_128);
      if (cVar1 == '\0') {
        local_140 = *(undefined8 *)(param_1 + 0x10);
        local_148 = *(undefined8 *)(param_1 + 8);
        local_150 = L"PreLoadSeasonContentsCombatRecordJob::ReplySuccess";
        local_158 = L"job context";
        FUN_7ff674131d20(0,L"JobContext.cpp",0x2f3,
                         L"[%s], %s; failed to compose pre load season contents combat record step2gameTid:0x%I64x, pcid:0x%I64x"
                        );
        local_138[0] = 2;
        PreLoadSeasonContentsCombatRecordJob__ReplyFailure(param_1,param_2,local_138);
      }
      else {
        if (local_120 != (undefined **)0x0) {
          (**(code **)(*local_120 + 8))(local_120,local_118);
        }
        FUN_7ff674134550(*param_2,&local_120);
        local_150 = L"PreLoadSeasonContentsCombatRecordJob::ReplySuccess";
        local_158 = L"job context";
        FUN_7ff674131d20(3,L"JobContext.cpp",0x2fb,
                         L"[%s], %s; sent pre load season contents combat record success ack");
      }
    }
    FUN_7ff674132010(&local_120);
  }
  return;
}



// ===== sub_73B00  PreLoadSeasonContentsCombatRecordJob__ReplyFailure  size=278 =====

void PreLoadSeasonContentsCombatRecordJob__ReplyFailure
               (longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x304,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"PreLoadSeasonContentsCombatRecordJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0x304,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"PreLoadSeasonContentsCombatRecordJob::ReplyFailure",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,&DAT_7ff674179cd8,0xe3,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),(int)*param_3);
  FUN_7ff674131d20(3,L"JobContext.cpp",0x309,
                   L"[%s], %s; sent pre load season contents combat record failure ack, gameTid:0x%I64x, pcid:0x%I64x, failReason:%d"
                   ,L"job context",L"PreLoadSeasonContentsCombatRecordJob::ReplyFailure",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),(int)*param_3);
  return;
}



// ===== sub_73D00  PreLoadSeasonContentsCombatRecordJob__verifyParameter  size=116 =====

undefined8
PreLoadSeasonContentsCombatRecordJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if ((*(longlong *)(param_1 + 8) == 0) || (*(longlong *)(param_1 + 0x10) == 0)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x329,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64x, pcid:0x%I64x",L"job context",
                     L"PreLoadSeasonContentsCombatRecordJob::verifyParameter",
                     *(longlong *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10));
    *param_2 = 4;
    return 0;
  }
  return 1;
}



// ===== sub_73D80  PreLoadSeasonContentsCombatRecordJob__handleJob  size=154 =====

undefined8 PreLoadSeasonContentsCombatRecordJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__PreLoadSeasonContentsCombatRecord(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x337,
                     L"[%s], %s; failed to pre load season contents combat record, dbRetValue:%d, gameTid:0x%I64x, pcid:0x%I64x"
                     ,L"job context",L"PreLoadSeasonContentsCombatRecordJob::handleJob",
                     local_res18[0],*(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_73F60  InitializeCharacterJob__verifyParameter  size=109 =====

ulonglong InitializeCharacterJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  if (lVar1 < 1) {
    uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0x34e,
                             L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X",
                             L"job context",L"InitializeCharacterJob::verifyParameter",
                             *(undefined8 *)(param_1 + 8),lVar1);
    *param_2 = 0xae;
    return uVar2 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
}



// ===== sub_73FD0  InitializeCharacterJob__handleJob  size=421 =====

bool InitializeCharacterJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  longlong lVar2;
  
  lVar2 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),*(undefined8 *)(param_1 + 0x10)
                          );
  if (lVar2 == 0) {
    *(undefined8 *)(param_1 + 0x20) = *(undefined8 *)(param_1 + 0x10);
    cVar1 = (**(code **)(*(longlong *)(param_1 + 0x18) + 8))(param_1 + 0x18,param_2);
    if (cVar1 != '\0') {
      cVar1 = (**(code **)(*(longlong *)(param_1 + 0x18) + 0x10))(param_1 + 0x18,param_2);
      if (cVar1 != '\0') {
        *(undefined8 *)(param_1 + 0xb0) = *(undefined8 *)(param_1 + 0x10);
        cVar1 = (**(code **)(*(longlong *)(param_1 + 0xa8) + 8))(param_1 + 0xa8,param_2);
        if (cVar1 != '\0') {
          cVar1 = (**(code **)(*(longlong *)(param_1 + 0xa8) + 0x10))(param_1 + 0xa8,param_2);
          if (cVar1 != '\0') {
            *(undefined8 *)(param_1 + 0x120) = *(undefined8 *)(param_1 + 0x10);
            cVar1 = (**(code **)(*(longlong *)(param_1 + 0x110) + 8))(param_1 + 0x110,param_2);
            if (cVar1 != '\0') {
              cVar1 = (**(code **)(*(longlong *)(param_1 + 0x110) + 0x10))(param_1 + 0x110,param_2);
              if (cVar1 != '\0') {
                *(undefined8 *)(param_1 + 0x170) = *(undefined8 *)(param_1 + 0x10);
                cVar1 = FUN_7ff6740f1ad0(param_1 + 0x160,param_2);
                if (cVar1 != '\0') {
                  *(undefined8 *)(param_1 + 0x1a0) = *(undefined8 *)(param_1 + 0x10);
                  cVar1 = FUN_7ff6740f1ad0(param_1 + 400,param_2);
                  return cVar1 != '\0';
                }
              }
            }
          }
        }
      }
    }
  }
  else {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x35a,
                     L"[%s], %s; character already loaded, tid:0x%I64X, pcId:0x%I64X",L"job context"
                     ,L"InitializeCharacterJob::handleJob",*(undefined8 *)(param_1 + 8),
                     *(undefined8 *)(param_1 + 0x10));
    *param_2 = 0xaf;
    FUN_7ff674081210(lVar2,L"JobContext.cpp",0x35c);
  }
  return false;
}



// ===== sub_74180  UnloadCharacterJob__verifyParameter  size=109 =====

ulonglong UnloadCharacterJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  if (lVar1 < 1) {
    uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0x386,
                             L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X",
                             L"job context",L"UnloadCharacterJob::verifyParameter",
                             *(undefined8 *)(param_1 + 8),lVar1);
    *param_2 = 0x1a;
    return uVar2 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
}



// ===== sub_741F0  UnloadCharacterJob__handleJob  size=211 =====

undefined8 UnloadCharacterJob__handleJob(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  
  lVar1 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),*(undefined8 *)(param_1 + 0x10)
                          );
  if (lVar1 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x392,L"[%s], %s; no such pc, tid:0x%I64X, pcId:0x%I64X",
                     L"job context",L"UnloadCharacterJob::handleJob",*(undefined8 *)(param_1 + 8),
                     *(undefined8 *)(param_1 + 0x10));
    *param_2 = 0x1b;
    return 0;
  }
  FUN_7ff674121cd0(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),*(undefined8 *)(param_1 + 0x10));
  FUN_7ff674081210(lVar1,L"JobContext.cpp",0x398);
  return 1;
}



// ===== sub_742D0  RetrieveCharacterInfoJob__verifyParameter  size=146 =====

ulonglong RetrieveCharacterInfoJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  short sVar1;
  ulonglong uVar2;
  longlong lVar3;
  short *psVar4;
  
  lVar3 = -1;
  psVar4 = (short *)(param_1 + 0x10);
  do {
    if (lVar3 == 0) break;
    lVar3 = lVar3 + -1;
    sVar1 = *psVar4;
    psVar4 = psVar4 + 1;
  } while (sVar1 != 0);
  if (lVar3 == -2) {
    uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0x3b6,
                             L"[%s], %s; invalid parameter, gameTid:0x%I64X, characterName:%s, searchPurpose:%d"
                             ,L"job context",L"RetrieveCharacterInfoJob::verifyParameter",
                             *(undefined8 *)(param_1 + 8),(short *)(param_1 + 0x10),
                             (int)*(char *)(param_1 + 0x52));
    *param_2 = 0x1c;
    return uVar2 & 0xffffffffffffff00;
  }
  return 1;
}



// ===== sub_74370  RetrieveCharacterInfoJob__handleJob  size=189 =====

undefined8 RetrieveCharacterInfoJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__RetrieveCharacterInfo(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x3c2,
                     L"[%s], %s; failed to retrieve character info, dbRetValue:%d, gameTid:0x%I64X, characterName:%s, searchPurpose:%d"
                     ,L"job context",L"RetrieveCharacterInfoJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),param_1 + 0x10,(int)*(char *)(param_1 + 0x52));
    *param_2 = 3;
    return 0;
  }
  if (*(char *)(param_1 + 0x62) == '\0') {
    *param_2 = 0x1d;
    return 0;
  }
  return 1;
}



// ===== sub_74430  RetrieveBuilderRightJob__verifyParameter  size=109 =====

ulonglong RetrieveBuilderRightJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  if (lVar1 < 1) {
    uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0x3e2,
                             L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X",
                             L"job context",L"RetrieveBuilderRightJob::verifyParameter",
                             *(undefined8 *)(param_1 + 8),lVar1);
    *param_2 = 0x1e;
    return uVar2 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
}



// ===== sub_744A0  RetrieveBuilderRightJob__handleJob  size=181 =====

undefined8 RetrieveBuilderRightJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__RetrieveBuilderRight(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x3ee,
                     L"[%s], %s; failed to retrieve builder right, dbRetValue:%d, tid:0x%I64X, pcId:0x%I64X"
                     ,L"job context",L"RetrieveBuilderRightJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10));
    *param_2 = 3;
    return 0;
  }
  if (*(char *)(param_1 + 0x5c) == '\0') {
    *param_2 = 0x1f;
    return 0;
  }
  return 1;
}



// ===== sub_74610  LoadUncompletedPropertyTransactionListJob__verifyParameter  size=90 =====

ulonglong LoadUncompletedPropertyTransactionListJob__verifyParameter(longlong param_1)

{
  ulonglong uVar1;
  
  if (*(longlong *)(param_1 + 0x18) == 0) {
    return 1;
  }
  uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x415,
                           L"[%s], %s; already loaded, transactionType:%d, resultSetSize:%d",
                           L"job context",
                           L"LoadUncompletedPropertyTransactionListJob::verifyParameter",
                           *(undefined4 *)(param_1 + 8),*(longlong *)(param_1 + 0x18));
  return uVar1 & 0xffffffffffffff00;
}



// ===== sub_74670  LoadUncompletedPropertyTransactionListJob__handleJob  size=116 =====

undefined8 LoadUncompletedPropertyTransactionListJob__handleJob(longlong param_1)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__LoadUncompletedPropertyTransactionList(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x420,
                     L"[%s], %s; failed to load uncompleted property transaction list, dbRetValue:%d, transactionType:%d"
                     ,L"job context",L"LoadUncompletedPropertyTransactionListJob::handleJob",
                     local_res18[0],*(undefined4 *)(param_1 + 8));
    return 0;
  }
  return 1;
}



// ===== sub_746F0  RepairPropertyTransactionJob__handleJob  size=972 =====

undefined8 RepairPropertyTransactionJob__handleJob(undefined8 param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  char cVar2;
  longlong lVar3;
  longlong *plVar4;
  longlong *plVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  longlong **local_res18;
  int local_res20;
  undefined8 in_stack_ffffffffffffff78;
  undefined4 uVar9;
  undefined8 in_stack_ffffffffffffff80;
  undefined4 uVar10;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar12;
  undefined8 uVar11;
  undefined *local_60;
  int local_58;
  longlong *local_50;
  undefined8 local_48;
  
  iVar8 = 0;
  iVar7 = 0;
  iVar6 = 1;
  do {
    if ((iVar6 - 2U < 0x12) && (lVar3 = FUN_7ff67410cd80(iVar6 + -2), lVar3 != 0)) {
      local_60 = &DAT_7ff6741c38b0;
      local_48 = 0;
      local_58 = iVar6;
      local_50 = (longlong *)
                 (**(code **)(*DAT_7ff67421fd50 + 0x18))
                           (DAT_7ff67421fd50,0x18,
                            L"E:\\DailyBuild01\\CacheDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                           );
      *local_50 = (longlong)local_50;
      local_50[1] = (longlong)local_50;
      cVar2 = (**(code **)(local_60 + 8))(&local_60,param_2);
      if ((cVar2 == '\0') ||
         (cVar2 = (**(code **)(local_60 + 0x10))(&local_60,param_2), cVar2 == '\0')) {
        local_60 = &DAT_7ff6741c38b0;
        plVar5 = (longlong *)*local_50;
        plVar4 = local_50;
        if (plVar5 != local_50) {
          do {
            if (plVar5[2] != 0) {
              (**(code **)(*DAT_7ff67421fd50 + 0x38))
                        (DAT_7ff67421fd50,plVar5[2],L"JobContext.cpp",0x40c);
              plVar4 = local_50;
            }
            plVar5 = (longlong *)*plVar5;
          } while (plVar5 != plVar4);
        }
        FUN_7ff67410a8c0(&local_50);
      }
      else {
        local_res20 = iVar8 + (int)local_48;
        plVar5 = (longlong *)*local_50;
        plVar4 = local_50;
        if (plVar5 != local_50) {
          do {
            uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffff80 >> 0x20);
            uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffff78 >> 0x20);
            uVar12 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
            puVar1 = (undefined8 *)plVar5[2];
            if (puVar1 != (undefined8 *)0x0) {
              local_res18 = (longlong **)((ulonglong)local_res18 & 0xffffffff00000000);
              cVar2 = CacheDB__RepairPropertyTransaction(&local_res18,lVar3,*puVar1,iVar6,puVar1[1])
              ;
              in_stack_ffffffffffffff88 = puVar1[1];
              if (cVar2 == '\0') {
                uVar11 = CONCAT44(uVar12,iVar6);
                in_stack_ffffffffffffff80 = *puVar1;
                in_stack_ffffffffffffff78 = CONCAT44(uVar9,local_res18._0_4_);
                FUN_7ff674131d20(0,L"JobContext.cpp",0x445,
                                 L"[%s], %s; failed to repair property transaction, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X"
                                 ,L"job context",L"RepairPropertyTransactionJob::handleJob",
                                 in_stack_ffffffffffffff78,in_stack_ffffffffffffff80,uVar11,
                                 in_stack_ffffffffffffff88);
                in_stack_ffffffffffffff88 = uVar11;
              }
              else {
                in_stack_ffffffffffffff80 = CONCAT44(uVar10,iVar6);
                in_stack_ffffffffffffff78 = *puVar1;
                FUN_7ff674131d20(1,L"JobContext.cpp",0x448,
                                 L"[%s], %s; repaired, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X"
                                 ,L"job context",L"RepairPropertyTransactionJob::handleJob",
                                 in_stack_ffffffffffffff78,in_stack_ffffffffffffff80,
                                 in_stack_ffffffffffffff88);
                iVar7 = iVar7 + 1;
              }
              plVar4 = local_50;
            }
            plVar5 = (longlong *)*plVar5;
          } while (plVar5 != plVar4);
        }
        iVar8 = local_res20;
        local_60 = &DAT_7ff6741c38b0;
        plVar5 = (longlong *)*plVar4;
        if (plVar5 != plVar4) {
          do {
            if (plVar5[2] != 0) {
              (**(code **)(*DAT_7ff67421fd50 + 0x38))
                        (DAT_7ff67421fd50,plVar5[2],L"JobContext.cpp",0x40c);
              plVar4 = local_50;
            }
            plVar5 = (longlong *)*plVar5;
          } while (plVar5 != plVar4);
        }
        local_res18 = &local_50;
        plVar5 = (longlong *)*plVar4;
        *plVar4 = (longlong)plVar4;
        local_50[1] = (longlong)local_50;
        local_48 = 0;
        if (plVar5 != local_50) {
          do {
            plVar4 = (longlong *)*plVar5;
            (**(code **)(*DAT_7ff67421fd50 + 0x38))
                      (DAT_7ff67421fd50,plVar5,
                       L"E:\\DailyBuild01\\CacheDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                       ,0x40);
            plVar5 = plVar4;
          } while (plVar4 != local_50);
        }
        (**(code **)(*DAT_7ff67421fd50 + 0x38))
                  (DAT_7ff67421fd50,local_50,
                   L"E:\\DailyBuild01\\CacheDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                   ,0x40);
      }
      local_60 = &DAT_7ff67417bc70;
    }
    uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffff80 >> 0x20);
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0x16);
  if (iVar8 != iVar7) {
    FUN_7ff674131110(L"JobContext.cpp",0x44f,
                     L"[%s], %s; some property transactions were not repaired, loaded:%d, repaired:%d"
                     ,L"job context",L"RepairPropertyTransactionJob::handleJob",iVar8,iVar7);
    FUN_7ff674131d20(0,L"JobContext.cpp",0x44f,
                     L"[%s], %s; some property transactions were not repaired, loaded:%d, repaired:%d"
                     ,L"job context",L"RepairPropertyTransactionJob::handleJob",iVar8,
                     CONCAT44(uVar9,iVar7));
  }
  FUN_7ff674131d20(3,L"JobContext.cpp",0x451,L"[%s], %s; repair completed, loaded:%d, repaired:%d",
                   L"job context",L"RepairPropertyTransactionJob::handleJob",iVar8,iVar7);
  return 1;
}



// ===== sub_74AC0  FinishWarehouseItemAcquisitionJob__verifyParameter  size=121 =====

undefined8 FinishWarehouseItemAcquisitionJob__verifyParameter(longlong param_1)

{
  if (((*(longlong *)(param_1 + 0x10) == 0) || (*(longlong *)(param_1 + 0x18) == 0)) ||
     (*(int *)(param_1 + 0x20) < 1)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x46a,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, resultList:0x%p, resultCount:%d"
                     ,L"job context",L"FinishWarehouseItemAcquisitionJob::verifyParameter",
                     *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x20));
    return 0;
  }
  return 1;
}



// ===== sub_74B40  FinishWarehouseItemAcquisitionJob__handleJob  size=1116 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FinishWarehouseItemAcquisitionJob__handleJob(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  longlong lVar3;
  longlong lVar4;
  int iVar5;
  undefined1 auStack_108 [32];
  wchar_t *local_e8;
  wchar_t *local_e0;
  undefined8 local_d8;
  undefined *local_d0;
  undefined8 *local_c8;
  undefined8 local_c0;
  undefined8 local_b8;
  undefined8 local_b0;
  undefined4 local_a8;
  undefined1 local_98 [8];
  int local_90 [2];
  undefined4 local_88 [2];
  longlong local_80;
  undefined4 local_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  ulonglong local_30;
  
  local_60 = 0xfffffffffffffffe;
  local_30 = DAT_7ff674217020 ^ (ulonglong)auStack_108;
  local_90[0] = 0;
  iVar5 = 0;
  if (0 < *(int *)(param_1 + 0x20)) {
    lVar4 = 0;
    do {
      lVar1 = *(longlong *)(param_1 + 0x18);
      local_98[0] = *(undefined1 *)(lVar4 + 8 + lVar1);
      local_68 = *(undefined8 *)(lVar4 + lVar1);
      local_88[0] = 1;
      local_70 = *(undefined8 *)(param_1 + 0x10);
      lVar3 = FUN_7ff6741351b0(1);
      local_78 = 10;
      local_80 = lVar3;
      if (lVar3 == 0) {
        local_d8._0_4_ = 1;
        local_e0 = L"CacheDB::EndPropertyTransaction";
        local_e8 = L"cache db";
        FUN_7ff674131d20(0,L"CacheDB.cpp",0xc98,L"[%s], %s; failed to acquire transaction, dbId:%d")
        ;
LAB_7ff6740f4eda:
        local_c8 = (undefined8 *)&DAT_7ff6741a8920;
        if (*(char *)(lVar4 + 8 + lVar1) != '\0') {
          local_c8 = (undefined8 *)&DAT_7ff6741a8918;
        }
        local_a8 = *(undefined4 *)(param_1 + 0x20);
        local_b0 = *(undefined8 *)(param_1 + 0x18);
        local_b8 = *(undefined8 *)(param_1 + 0x10);
        local_c0 = *(undefined8 *)(param_1 + 8);
        local_d0 = *(undefined **)(lVar4 + lVar1);
        local_d8 = CONCAT44(local_d8._4_4_,local_90[0]);
        local_e0 = L"FinishWarehouseItemAcquisitionJob::handleJob";
        local_e8 = L"job context";
        FUN_7ff674131d20(0,L"JobContext.cpp",0x478,
                         L"[%s], %s; failed to finish to warehouse item acquisition, dbRetValue:%d, dbId:0x%I64X, rollback:%s, gameTid:0x%I64X, pcId:0x%I64X, resultList:0x%p, resultCount:%d"
                        );
      }
      else {
        cVar2 = DbTransaction__Prepare____Not_initialized
                          (lVar3,L"{?=CALL dbo.usp_EndPropertyTransaction(?,?,?,?)}");
        if (cVar2 == '\0') {
          local_d8._0_4_ = 0x74180c60;
          local_d8._4_4_ = 0x7ff6;
          local_e0 = L"CacheDB::EndPropertyTransaction";
          local_e8 = L"cache db";
          FUN_7ff674131d20(0,L"CacheDB.cpp",0xc9e,L"[%s], %s; failed to prepare sql, query:%s");
          goto LAB_7ff6740f4ece;
        }
        local_58 = 0;
        local_50 = 0;
        local_48 = 0;
        local_40 = 0;
        local_38 = 0;
        local_c8 = &local_58;
        local_d0 = (undefined *)CONCAT44(local_d0._4_4_,0xfffffff0);
        local_d8._0_4_ = 4;
        local_e0 = (wchar_t *)0x0;
        local_e8 = (wchar_t *)0x0;
        cVar2 = DbTransaction__BindParam____Not_initialized(lVar3,1,4,local_90);
        if (cVar2 == '\0') {
LAB_7ff6740f4ea1:
          local_e0 = L"CacheDB::EndPropertyTransaction";
          local_e8 = L"cache db";
          FUN_7ff674131d20(0,L"CacheDB.cpp",0xcc1,L"[%s], %s; failed to bind sql");
LAB_7ff6740f4ece:
          FUN_7ff6741352f0(lVar3);
          local_80 = 0;
          goto LAB_7ff6740f4eda;
        }
        local_c8 = &local_50;
        local_d0 = (undefined *)CONCAT44(local_d0._4_4_,0xffffffe7);
        local_d8._0_4_ = -5;
        local_e0 = (wchar_t *)0x0;
        local_e8 = (wchar_t *)0x0;
        cVar2 = DbTransaction__BindParam____Not_initialized(lVar3,2,1,&local_70);
        if (cVar2 == '\0') goto LAB_7ff6740f4ea1;
        local_c8 = &local_48;
        local_d0 = (undefined *)CONCAT44(local_d0._4_4_,0xfffffff0);
        local_d8._0_4_ = 4;
        local_e0 = (wchar_t *)0x0;
        local_e8 = (wchar_t *)0x0;
        cVar2 = DbTransaction__BindParam____Not_initialized(lVar3,3,1,local_88);
        if (cVar2 == '\0') goto LAB_7ff6740f4ea1;
        local_c8 = &local_40;
        local_d0 = (undefined *)CONCAT44(local_d0._4_4_,0xffffffe7);
        local_d8._0_4_ = -5;
        local_e0 = (wchar_t *)0x0;
        local_e8 = (wchar_t *)0x0;
        cVar2 = DbTransaction__BindParam____Not_initialized(lVar3,4,1,&local_68);
        if (cVar2 == '\0') goto LAB_7ff6740f4ea1;
        local_c8 = &local_38;
        local_d0 = (undefined *)CONCAT44(local_d0._4_4_,0xfffffff9);
        local_d8._0_4_ = -7;
        local_e0 = (wchar_t *)0x0;
        local_e8 = (wchar_t *)0x0;
        cVar2 = DbTransaction__BindParam____Not_initialized(lVar3,5,1,local_98);
        if (cVar2 == '\0') goto LAB_7ff6740f4ea1;
        cVar2 = DbTransaction__Execute____Not_initialized(lVar3);
        if (cVar2 == '\0') {
          local_d8._0_4_ = local_90[0];
          local_e0 = L"CacheDB::EndPropertyTransaction";
          local_e8 = L"cache db";
          FUN_7ff674131d20(0,L"CacheDB.cpp",0xcb7,
                           L"[%s], %s; failed to execute stored procedure, dbRetValue:%d");
          goto LAB_7ff6740f4ece;
        }
        if (local_90[0] != 0) goto LAB_7ff6740f4ece;
        FUN_7ff6741352f0(lVar3);
        local_80 = 0;
        local_d0 = &DAT_7ff6741a8920;
        if (*(char *)(lVar4 + 8 + lVar1) != '\0') {
          local_d0 = &DAT_7ff6741a8918;
        }
        local_b0 = CONCAT44(local_b0._4_4_,*(undefined4 *)(param_1 + 0x20));
        local_b8 = *(undefined8 *)(param_1 + 0x18);
        local_c0 = *(undefined8 *)(param_1 + 0x10);
        local_c8 = *(undefined8 **)(param_1 + 8);
        local_d8 = *(undefined8 *)(lVar4 + lVar1);
        local_e0 = L"FinishWarehouseItemAcquisitionJob::handleJob";
        local_e8 = L"job context";
        FUN_7ff674131d20(1,L"JobContext.cpp",0x47a,
                         L"[%s], %s; succeeded to finish to warehouse item acquisition, dbId:0x%I64X, rollback:%s, gameTid:0x%I64X, pcId:0x%I64X, resultList:0x%p, resultCount:%d"
                        );
      }
      iVar5 = iVar5 + 1;
      lVar4 = lVar4 + 0x10;
    } while (iVar5 < *(int *)(param_1 + 0x20));
  }
  return 1;
}



// ===== sub_75080  LoadUncompletedWarehouseItemAcquisitionJob__verifyParameter  size=102 =====

undefined8
LoadUncompletedWarehouseItemAcquisitionJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (*(longlong *)(param_1 + 0x10) == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x4cd,L"[%s], %s; invalid parameter, pcId:0x%I64X",
                     L"job context",L"LoadUncompletedWarehouseItemAcquisitionJob::verifyParameter",0
                    );
    *param_2 = 0xb0;
    return 0;
  }
  return 1;
}



// ===== sub_750F0  LoadUncompletedWarehouseItemAcquisitionJob__handleJob  size=230 =====

ulonglong LoadUncompletedWarehouseItemAcquisitionJob__handleJob
                    (longlong param_1,undefined2 *param_2)

{
  char cVar1;
  ulonglong uVar2;
  undefined4 local_res8 [2];
  
  local_res8[0] = 0;
  *param_2 = 1;
  cVar1 = FUN_7ff6740a8c00(local_res8,*(undefined8 *)(param_1 + 0x10),param_1 + 0x18,param_1 + 0x20)
  ;
  if (cVar1 == '\0') {
    uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0x4db,
                             L"[%s], %s; failed to load property transaction log list, dbRetValue:%d, pcId:0x%I64X, transactionType:%d"
                             ,L"job context",
                             L"LoadUncompletedWarehouseItemAcquisitionJob::handleJob",local_res8[0],
                             *(undefined8 *)(param_1 + 0x10),1);
    *param_2 = 3;
    uVar2 = uVar2 & 0xffffffffffffff00;
  }
  else {
    FUN_7ff674131d20(1,L"JobContext.cpp",0x4e0,
                     L"[%s], %s; succeeded to load property transaction log, count:%d",
                     L"job context",L"LoadUncompletedWarehouseItemAcquisitionJob::handleJob",
                     *(undefined4 *)(param_1 + 0x20));
    uVar2 = 1;
  }
  return uVar2;
}



// ===== sub_75350  LoadGuildListJob__verifyParameter  size=114 =====

undefined8 LoadGuildListJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (*(longlong *)(param_1 + 0x10) < 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x51d,
                     L"[%s], %s; invalid parameter, searchCount:%d, searchKey:0x%I64X, loadedGuildCount:%d"
                     ,L"job context",L"LoadGuildListJob::verifyParameter",
                     *(undefined4 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                     *(undefined4 *)(param_1 + 0x20));
    *param_2 = 0x61;
    return 0;
  }
  return 1;
}



// ===== sub_753D0  LoadGuildListJob__handleJob  size=805 =====

undefined8 LoadGuildListJob__handleJob(longlong param_1,undefined2 *param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  char cVar3;
  int *piVar4;
  longlong *plVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  longlong lVar9;
  undefined4 local_res18 [2];
  int *local_res20;
  undefined8 in_stack_ffffffffffffff90;
  undefined4 uVar10;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar11;
  undefined8 uVar12;
  
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar12 = 0xfffffffffffffffe;
  iVar8 = 0;
  local_res18[0] = 0;
  cVar3 = FUN_7ff6740a38f0(local_res18,param_1);
  if (cVar3 == '\0') {
    FUN_7ff674131110(L"JobContext.cpp",0x529,
                     L"[%s], %s; failed to load guild list, dbRetValue:%d, searchCount:%d, searchKey:0x%I64X, loadedGuildCount:%d"
                     ,L"job context",L"LoadGuildListJob::handleJob",CONCAT44(uVar10,local_res18[0]),
                     *(undefined4 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     CONCAT44(uVar11,*(undefined4 *)(param_1 + 0x20)));
    FUN_7ff674131d20(0,L"JobContext.cpp",0x529,
                     L"[%s], %s; failed to load guild list, dbRetValue:%d, searchCount:%d, searchKey:0x%I64X, loadedGuildCount:%d"
                     ,L"job context",L"LoadGuildListJob::handleJob",local_res18[0],
                     *(undefined4 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined4 *)(param_1 + 0x20),uVar12);
    *param_2 = 3;
LAB_7ff6740f54b3:
    uVar12 = 0;
  }
  else {
    lVar9 = *(longlong *)(param_1 + 0x20);
    if (lVar9 != 0) {
      local_res20 = (int *)(**(code **)(*DAT_7ff67421fd50 + 0x18))
                                     (DAT_7ff67421fd50,lVar9 * 0x30 + 8,L"JobContext.cpp",0x530);
      if (local_res20 == (int *)0x0) {
        piVar7 = (int *)0x0;
      }
      else {
        *local_res20 = (int)lVar9;
        piVar7 = local_res20 + 2;
        _eh_vector_constructor_iterator_
                  (piVar7,0x30,(int)lVar9,(_func_void_void_ptr *)&LAB_7ff6740f7300,FUN_7ff6740f7320)
        ;
      }
      *(int **)(param_1 + 0x30) = piVar7;
      lVar9 = *(longlong *)(param_1 + 0x20);
      local_res20 = (int *)(**(code **)(*DAT_7ff67421fd50 + 0x18))
                                     (DAT_7ff67421fd50,lVar9 * 0x30 + 8,L"JobContext.cpp",0x531);
      piVar7 = local_res20;
      if (local_res20 == (int *)0x0) {
        piVar4 = (int *)0x0;
      }
      else {
        iVar6 = (int)lVar9;
        *local_res20 = iVar6;
        piVar4 = local_res20 + 2;
        _eh_vector_constructor_iterator_
                  (piVar4,0x30,iVar6,(_func_void_void_ptr *)&LAB_7ff6740f75d0,FUN_7ff6740f75f0);
      }
      *(int **)(param_1 + 0x38) = piVar4;
      plVar5 = (longlong *)**(longlong **)(param_1 + 0x18);
      if (plVar5 != *(longlong **)(param_1 + 0x18)) {
        lVar9 = 0;
        do {
          plVar2 = (longlong *)plVar5[2];
          if (plVar2 == (longlong *)0x0) {
            uVar10 = 0x7ff6;
            FUN_7ff674131d20(0,L"JobContext.cpp",0x537,
                             L"== CRASH == [%s], %s; null guild info in guild list, loaderIndex:%d, searchCount:%d, searchKey:0x%I64X, loadedGuildCount:%d"
                             ,L"job context",L"LoadGuildListJob::handleJob",iVar8,
                             *(undefined4 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                             *(undefined4 *)(param_1 + 0x20),uVar12,piVar7);
            FUN_7ff674131110(L"JobContext.cpp",0x537,
                             L"== CRASH == [%s], %s; null guild info in guild list, loaderIndex:%d, searchCount:%d, searchKey:0x%I64X, loadedGuildCount:%d"
                             ,L"job context",L"LoadGuildListJob::handleJob",CONCAT44(uVar10,iVar8),
                             *(undefined4 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                             *(undefined4 *)(param_1 + 0x20));
          }
          else {
            plVar1 = (longlong *)(lVar9 + *(longlong *)(param_1 + 0x30));
            plVar1[1] = *plVar2;
            cVar3 = (**(code **)(*plVar1 + 8))(plVar1,param_2);
            if ((cVar3 == '\0') ||
               (cVar3 = (**(code **)(*plVar1 + 0x10))(plVar1,param_2), cVar3 == '\0'))
            goto LAB_7ff6740f54b3;
            plVar1 = (longlong *)(lVar9 + *(longlong *)(param_1 + 0x38));
            plVar1[1] = *plVar2;
            cVar3 = (**(code **)(*plVar1 + 8))(plVar1,param_2);
            if ((cVar3 == '\0') ||
               (cVar3 = (**(code **)(*plVar1 + 0x10))(plVar1,param_2), cVar3 == '\0'))
            goto LAB_7ff6740f54b3;
          }
          plVar5 = (longlong *)*plVar5;
          iVar8 = iVar8 + 1;
          lVar9 = lVar9 + 0x30;
        } while (plVar5 != (longlong *)*(longlong *)(param_1 + 0x18));
      }
    }
    uVar12 = 1;
  }
  return uVar12;
}



// ===== sub_759B0  LoadGuildMemberListJob__pushContext  size=498 =====

ulonglong LoadGuildMemberListJob__pushContext(longlong param_1,longlong param_2)

{
  undefined2 uVar1;
  longlong lVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  
  lVar2 = *(longlong *)(param_1 + 0x10);
  if (((lVar2 == 0) || (*(longlong *)(lVar2 + 0x60) == 0)) || (*(longlong *)(lVar2 + 0x68) == 0)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x586,
                     L"== CRASH == [%s], %s; invalid header node, header:0x%p, prev:0x%p, next:0x%p"
                     ,L"job context",L"LoadGuildMemberListJob::pushContext",lVar2,
                     *(undefined8 *)(lVar2 + 0x60),*(undefined8 *)(lVar2 + 0x68));
    lVar2 = *(longlong *)(param_1 + 0x10);
    uVar4 = FUN_7ff674131110(L"JobContext.cpp",0x586,
                             L"== CRASH == [%s], %s; invalid header node, header:0x%p, prev:0x%p, next:0x%p"
                             ,L"job context",L"LoadGuildMemberListJob::pushContext",lVar2,
                             *(undefined8 *)(lVar2 + 0x60),*(undefined8 *)(lVar2 + 0x68));
    return uVar4 & 0xffffffffffffff00;
  }
  puVar3 = (undefined8 *)
           (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x70,L"JobContext.cpp",0x58a);
  if (puVar3 == (undefined8 *)0x0) {
    puVar3 = (undefined8 *)0x0;
  }
  else {
    *puVar3 = &DAT_7ff674187398;
    puVar3[1] = *(undefined8 *)(param_2 + 8);
    *(undefined1 *)(puVar3 + 2) = *(undefined1 *)(param_2 + 0x10);
    *(undefined2 *)((longlong)puVar3 + 0x12) = *(undefined2 *)(param_2 + 0x12);
    *(undefined2 *)((longlong)puVar3 + 0x14) = *(undefined2 *)(param_2 + 0x14);
    *(undefined2 *)((longlong)puVar3 + 0x16) = *(undefined2 *)(param_2 + 0x16);
    puVar3[3] = *(undefined8 *)(param_2 + 0x18);
    puVar3[4] = *(undefined8 *)(param_2 + 0x20);
    puVar3[5] = *(undefined8 *)(param_2 + 0x28);
    puVar3[6] = *(undefined8 *)(param_2 + 0x30);
    puVar3[7] = *(undefined8 *)(param_2 + 0x38);
    puVar3[8] = *(undefined8 *)(param_2 + 0x40);
    puVar3[9] = *(undefined8 *)(param_2 + 0x48);
    puVar3[10] = *(undefined8 *)(param_2 + 0x50);
    *(undefined2 *)(puVar3 + 0xb) = *(undefined2 *)(param_2 + 0x58);
    *(undefined2 *)((longlong)puVar3 + 0x5a) = *(undefined2 *)(param_2 + 0x5a);
    *(undefined1 *)((longlong)puVar3 + 0x5c) = *(undefined1 *)(param_2 + 0x5c);
    uVar1 = *(undefined2 *)(param_2 + 0x5e);
    puVar3[0xc] = 0;
    *(undefined2 *)((longlong)puVar3 + 0x5e) = uVar1;
    puVar3[0xd] = 0;
  }
  lVar2 = *(longlong *)(param_1 + 0x10);
  if (*(longlong *)(lVar2 + 0x60) == lVar2) {
    *(undefined8 **)(lVar2 + 0x68) = puVar3;
    puVar3[0xc] = *(undefined8 *)(param_1 + 0x10);
  }
  else {
    *(undefined8 **)(*(longlong *)(lVar2 + 0x60) + 0x68) = puVar3;
    puVar3[0xc] = *(undefined8 *)(*(longlong *)(param_1 + 0x10) + 0x60);
  }
  puVar3[0xd] = *(undefined8 *)(param_1 + 0x10);
  lVar2 = *(longlong *)(param_1 + 0x10);
  *(undefined8 **)(lVar2 + 0x60) = puVar3;
  *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0x18) + 1;
  return CONCAT71((int7)((ulonglong)lVar2 >> 8),1);
}



// ===== sub_75BB0  LoadGuildMemberListJob__ComposeResponsePacket  size=707 =====

undefined8 LoadGuildMemberListJob__ComposeResponsePacket(longlong param_1,longlong param_2)

{
  ushort uVar1;
  short sVar2;
  int iVar3;
  ulonglong uVar4;
  longlong lVar5;
  short *psVar6;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar9;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar10;
  
  if (param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x5a2,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"LoadGuildMemberListJob::ComposeResponsePacket",0);
    FUN_7ff674131110(L"JobContext.cpp",0x5a2,L"== CRASH == [%s], %s; invalid parameter, packet:0x%p"
                     ,L"job context",L"LoadGuildMemberListJob::ComposeResponsePacket",0);
    return 0;
  }
  lVar5 = *(longlong *)(param_1 + 0x10);
  if (((lVar5 == 0) || (*(longlong *)(lVar5 + 0x60) == 0)) || (*(longlong *)(lVar5 + 0x68) == 0)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x5a6,
                     L"== CRASH == [%s], %s; invalid header node, header:0x%p, prev:0x%p, next:0x%p"
                     ,L"job context",L"LoadGuildMemberListJob::ComposeResponsePacket",lVar5,
                     *(undefined8 *)(lVar5 + 0x60),*(undefined8 *)(lVar5 + 0x68));
    lVar5 = *(longlong *)(param_1 + 0x10);
    FUN_7ff674131110(L"JobContext.cpp",0x5a6,
                     L"== CRASH == [%s], %s; invalid header node, header:0x%p, prev:0x%p, next:0x%p"
                     ,L"job context",L"LoadGuildMemberListJob::ComposeResponsePacket",lVar5,
                     *(undefined8 *)(lVar5 + 0x60),*(undefined8 *)(lVar5 + 0x68));
    return 0;
  }
  FUN_7ff6740cc460(param_2);
  lVar5 = *(longlong *)(*(longlong *)(param_1 + 0x10) + 0x68);
  if (lVar5 != *(longlong *)(param_1 + 0x10)) {
    do {
      uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
      uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
      uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
      uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
      uVar1 = FUN_7ff6740cc510();
      uVar4 = 0xffffffffffffffff;
      psVar6 = (short *)(lVar5 + 0x18);
      do {
        if (uVar4 == 0) break;
        uVar4 = uVar4 - 1;
        sVar2 = *psVar6;
        psVar6 = psVar6 + 1;
      } while (sVar2 != 0);
      if ((ulonglong)uVar1 <= ~uVar4 * 2 + 0x14) {
        FUN_7ff674132240(param_2 + 8,param_2 + 0x48);
      }
      in_stack_ffffffffffffffc8 = CONCAT44(uVar10,(int)*(short *)(lVar5 + 0x5a));
      in_stack_ffffffffffffffb8 = CONCAT44(uVar9,(int)*(short *)(lVar5 + 0x16));
      in_stack_ffffffffffffffb0 = CONCAT44(uVar8,(int)*(short *)(lVar5 + 0x14));
      in_stack_ffffffffffffffa8 = CONCAT44(uVar7,(int)*(short *)(lVar5 + 0x12));
      sVar2 = FUN_7ff674097190(param_2,9,*(undefined8 *)(lVar5 + 8),(int)*(char *)(lVar5 + 0x10),
                               in_stack_ffffffffffffffa8,in_stack_ffffffffffffffb0,
                               in_stack_ffffffffffffffb8,(short *)(lVar5 + 0x18),
                               in_stack_ffffffffffffffc8,(int)*(char *)(lVar5 + 0x5c),
                               (int)*(short *)(lVar5 + 0x5e));
      if (sVar2 == 0) {
        FUN_7ff674131d20(0,L"JobContext.cpp",0x5c2,
                         L"[%s], %s; failed to compose guild member list packet, guildId:0x%I64X, pcId:0x%I64X"
                         ,L"job context",L"LoadGuildMemberListJob::ComposeResponsePacket",
                         *(undefined8 *)(param_1 + 8),*(undefined8 *)(lVar5 + 8));
        return 0;
      }
      iVar3 = *(int *)(param_2 + 0x78 + (longlong)*(int *)(param_2 + 0x84) * 4) + 1;
      if (*(int *)(param_2 + 0xe8) < 0) {
        *(int *)(param_2 + 0x5c) = iVar3;
      }
      else {
        *(int *)((longlong)*(int *)(param_2 + 0xe8) * 0x20 + 0xa0 + param_2) = iVar3;
      }
      psVar6 = *(short **)(param_2 + 0x60 + (longlong)*(int *)(param_2 + 0x84) * 8);
      *psVar6 = *psVar6 + 1;
      lVar5 = *(longlong *)(lVar5 + 0x68);
    } while (lVar5 != *(longlong *)(param_1 + 0x10));
  }
  FUN_7ff67413a4d0(param_2 + 0x48);
  return 1;
}



// ===== sub_75E80  LoadGuildMemberListJob__verifyParameter  size=107 =====

undefined8 LoadGuildMemberListJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (*(longlong *)(param_1 + 8) < 1) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x5d1,
                     L"[%s], %s; invalid parameter, guildId:0x%I64X, loadedGuildMemberCount:%d",
                     L"job context",L"LoadGuildMemberListJob::verifyParameter",
                     *(longlong *)(param_1 + 8),*(undefined4 *)(param_1 + 0x18));
    *param_2 = 0x62;
    return 0;
  }
  return 1;
}



// ===== sub_75EF0  LoadGuildMemberListJob__handleJob  size=152 =====

undefined8 LoadGuildMemberListJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = FUN_7ff6740a41f0(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x5dd,
                     L"[%s], %s; failed to load guild member list, dbRetValue:%d, guildId:0x%I64X, loadedGuildMemberCount:%d"
                     ,L"job context",L"LoadGuildMemberListJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined4 *)(param_1 + 0x18));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_75F90  UpdateGuildFlagBearerJob__Initialize  size=354 =====

undefined8 UpdateGuildFlagBearerJob__Initialize(longlong param_1,longlong *param_2)

{
  short sVar1;
  undefined *local_28;
  char *local_20;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x5fa,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"UpdateGuildFlagBearerJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0x5fa,L"== CRASH == [%s], %s; invalid parameter, packet:0x%p"
                     ,L"job context",L"UpdateGuildFlagBearerJob::Initialize",*param_2);
    return 0;
  }
  local_20 = "hqqcqqi";
  local_18 = 7;
  local_28 = &DAT_7ff67419e9f0;
  local_14 = 1;
  local_10 = 2;
  sVar1 = FUN_7ff674132b50(*param_2,&local_28,6,param_1 + 8,param_1 + 0x10,param_1 + 0x18,
                           param_1 + 0x20,param_1 + 0x28,param_1 + 0x30);
  if (sVar1 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x608,
                     L"[%s], %s; failed to decompose update guild flag bearer packet",L"job context"
                     ,L"UpdateGuildFlagBearerJob::Initialize");
    return 0;
  }
  return 1;
}



// ===== sub_76100  UpdateGuildFlagBearerJob__ReplySuccess  size=341 =====

void UpdateGuildFlagBearerJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x612,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateGuildFlagBearerJob::ReplySuccess",0);
    FUN_7ff674131110(L"JobContext.cpp",0x612,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateGuildFlagBearerJob::ReplySuccess",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hqqcqqq",0x6f,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),(int)*(char *)(param_1 + 0x18),
                   *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x38));
  FUN_7ff674131d20(3,L"JobContext.cpp",0x617,
                   L"[%s], %s; sent update guild flag bearer success ack,guildId:0x%I64X, pcId:0x%I64X, seasonContentsType:%d, currentFlagBearer:0x%I64X, newFlagBearer:0x%I64x, updateLimitDuration:%d, updateLimitTime:0x%I64d"
                   ,L"job context",L"UpdateGuildFlagBearerJob::ReplySuccess",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   (int)*(char *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                   *(undefined8 *)(param_1 + 0x28),*(undefined4 *)(param_1 + 0x30),
                   *(undefined8 *)(param_1 + 0x38));
  return;
}



// ===== sub_76260  UpdateGuildFlagBearerJob__ReplyFailure  size=323 =====

void UpdateGuildFlagBearerJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x61f,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateGuildFlagBearerJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0x61f,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateGuildFlagBearerJob::ReplyFailure",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hqqcE",0x70,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),(int)*(char *)(param_1 + 0x18),(int)*param_3);
  FUN_7ff674131d20(3,L"JobContext.cpp",0x624,
                   L"[%s], %s; sent update guild flag bearer failure ack, guildId:0x%I64X, pcId:0x%I64X, seasonContentsType:%d, currentFlagBearer:0x%I64X, newFlagBearer:0x%I64x, updateLimitDuration:%d, failReason:%d"
                   ,L"job context",L"UpdateGuildFlagBearerJob::ReplyFailure",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   (int)*(char *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                   *(undefined8 *)(param_1 + 0x28),*(undefined4 *)(param_1 + 0x30),(int)*param_3);
  return;
}



// ===== sub_763B0  UpdateGuildFlagBearerJob__verifyParameter  size=179 =====

undefined8 UpdateGuildFlagBearerJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if ((((*(longlong *)(param_1 + 8) == 0) || (*(longlong *)(param_1 + 0x10) == 0)) ||
      (*(char *)(param_1 + 0x18) < '\x01')) ||
     (((*(longlong *)(param_1 + 0x20) == 0 || (*(longlong *)(param_1 + 0x28) == 0)) ||
      (*(int *)(param_1 + 0x30) < 0)))) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x632,
                     L"[%s], %s; invalid parameter, guildId:0x%I64X, pcId:0x%I64X, seasonContentsType:%d, currentFlagBearer:0x%I64X, newFlagBearer:0x%I64x, updateLimitDuration:%d"
                     ,L"job context",L"UpdateGuildFlagBearerJob::verifyParameter",
                     *(longlong *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     (int)*(char *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                     *(undefined8 *)(param_1 + 0x28),*(undefined4 *)(param_1 + 0x30));
    *param_2 = 4;
    return 0;
  }
  return 1;
}



// ===== sub_76470  UpdateGuildFlagBearerJob__handleJob  size=202 =====

undefined8 UpdateGuildFlagBearerJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__UpdateGuildFlagBearer(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x640,
                     L"[%s], %s; failed to update guild flag bearer, dbRetValue:%d, guildId:0x%I64X, pcId:0x%I64X, seasonContentsType:%d, currentFlagBearer:0x%I64X, newFlagBearer:0x%I64x, updateLimitDuration:%d"
                     ,L"job context",L"UpdateGuildFlagBearerJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     (int)*(char *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                     *(undefined8 *)(param_1 + 0x28),*(undefined4 *)(param_1 + 0x30));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_76540  CreateGuildJob__verifyParameter  size=296 =====

ulonglong CreateGuildJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  short sVar1;
  ulonglong uVar2;
  longlong lVar3;
  short *psVar4;
  
  if (((0 < *(longlong *)(param_1 + 0x10)) && ('\0' < *(char *)(param_1 + 0x18))) &&
     ('\0' < *(char *)(param_1 + 0x19))) {
    lVar3 = -1;
    psVar4 = (short *)(param_1 + 0x1a);
    do {
      if (lVar3 == 0) break;
      lVar3 = lVar3 + -1;
      sVar1 = *psVar4;
      psVar4 = psVar4 + 1;
    } while (sVar1 != 0);
    if ((lVar3 != -2) && (0 < *(longlong *)(param_1 + 0x60))) {
      lVar3 = -1;
      psVar4 = (short *)(param_1 + 0x1b8);
      do {
        if (lVar3 == 0) break;
        lVar3 = lVar3 + -1;
        sVar1 = *psVar4;
        psVar4 = psVar4 + 1;
      } while (sVar1 != 0);
      if (lVar3 != -2) {
        return 1;
      }
    }
  }
  uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0x662,
                           L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, guildType:%d, faction:%d, guildName:%s, guildLeaderPcId:0x%I64X, guildLeaderName:%s, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d"
                           ,L"job context",L"CreateGuildJob::verifyParameter",
                           *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                           (int)*(char *)(param_1 + 0x18),(int)*(char *)(param_1 + 0x19),
                           param_1 + 0x1a,*(undefined8 *)(param_1 + 0x60),param_1 + 0x1b8,
                           *(undefined4 *)(param_1 + 0x18c),*(undefined4 *)(param_1 + 400),
                           *(undefined4 *)(param_1 + 0x194),*(undefined4 *)(param_1 + 0x198));
  *param_2 = 100;
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_76670  CreateGuildJob__handleJob  size=272 =====

undefined8 CreateGuildJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__CreateGuild(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x66e,
                     L"[%s], %s; failed to create guild, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, guildType:%d, faction:%d, guildName:%s, guildLeaderPcId:0x%I64X, guildLeaderName:%s, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d"
                     ,L"job context",L"CreateGuildJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     (int)*(char *)(param_1 + 0x18),(int)*(char *)(param_1 + 0x19),param_1 + 0x1a,
                     *(undefined8 *)(param_1 + 0x60),param_1 + 0x1b8,
                     *(undefined4 *)(param_1 + 0x18c),*(undefined4 *)(param_1 + 400),
                     *(undefined4 *)(param_1 + 0x194),*(undefined4 *)(param_1 + 0x198));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_76780  DeleteGuildJob__verifyParameter  size=125 =====

undefined8 DeleteGuildJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if ((*(longlong *)(param_1 + 0x10) < 1) || (*(longlong *)(param_1 + 0x18) < 1)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x689,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X",
                     L"job context",L"DeleteGuildJob::verifyParameter",*(undefined8 *)(param_1 + 8),
                     *(longlong *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18));
    *param_2 = 0x65;
    return 0;
  }
  return 1;
}



// ===== sub_76800  DeleteGuildJob__handleJob  size=163 =====

undefined8 DeleteGuildJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__DeleteGuild(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x695,
                     L"[%s], %s; failed to delete guild, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X"
                     ,L"job context",L"DeleteGuildJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_768B0  JoinGuildJob__verifyParameter  size=156 =====

undefined8 JoinGuildJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if ((((*(longlong *)(param_1 + 0x10) < 1) || (*(longlong *)(param_1 + 0x18) < 1)) ||
      (*(char *)(param_1 + 0x20) < '\x01')) || (*(char *)(param_1 + 0x21) < '\x01')) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x6b4,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d, joinType:%d"
                     ,L"job context",L"JoinGuildJob::verifyParameter",*(undefined8 *)(param_1 + 8),
                     *(longlong *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                     (int)*(char *)(param_1 + 0x20),(int)*(char *)(param_1 + 0x21));
    *param_2 = 0x66;
    return 0;
  }
  return 1;
}



// ===== sub_76950  JoinGuildJob__handleJob  size=188 =====

undefined8 JoinGuildJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__JoinGuild(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x6bf,
                     L"[%s], %s; failed to join guild, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d, joinType:%d"
                     ,L"job context",L"JoinGuildJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),(int)*(char *)(param_1 + 0x20),
                     (int)*(char *)(param_1 + 0x21));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_76A10  LeaveGuildJob__verifyParameter  size=159 =====

undefined8 LeaveGuildJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (((*(longlong *)(param_1 + 0x10) < 1) || (*(longlong *)(param_1 + 0x18) < 1)) ||
     (*(char *)(param_1 + 0x22) == '\0')) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x6e1,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, banishMemberLimitCount:%d, banishMemberCountDailyResetTime:%d, withdrawalReason:%d"
                     ,L"job context",L"LeaveGuildJob::verifyParameter",*(undefined8 *)(param_1 + 8),
                     *(longlong *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                     (int)*(char *)(param_1 + 0x20),(int)*(char *)(param_1 + 0x21),
                     (int)*(char *)(param_1 + 0x22));
    *param_2 = 0x67;
    return 0;
  }
  return 1;
}



// ===== sub_76AB0  LeaveGuildJob__handleJob  size=217 =====

undefined8 LeaveGuildJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined2 uVar2;
  int local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__LeaveGuild(local_res18,param_1);
  if (cVar1 != '\0') {
    return 1;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",0x6ec,
                   L"[%s], %s; failed to leave guild, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, banishMemberLimitCount:%d, banishMemberCountDailyResetTime:%d, withdrawalReason:%d"
                   ,L"job context",L"LeaveGuildJob::handleJob",local_res18[0],
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),(int)*(char *)(param_1 + 0x20),
                   (int)*(char *)(param_1 + 0x21),(int)*(char *)(param_1 + 0x22));
  uVar2 = 3;
  if (local_res18[0] == 2) {
    uVar2 = 0x68;
  }
  *param_2 = uVar2;
  return 0;
}



// ===== sub_76B90  DelegateGuildLeaderJob__verifyParameter  size=141 =====

undefined8 DelegateGuildLeaderJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (((*(longlong *)(param_1 + 0x10) < 1) || (*(longlong *)(param_1 + 0x18) < 1)) ||
     (*(longlong *)(param_1 + 0x20) < 1)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x710,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, oldLeaderPcId:0x%I64X, newLeaderPcId:0x%I64X"
                     ,L"job context",L"DelegateGuildLeaderJob::verifyParameter",
                     *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20));
    *param_2 = 0x69;
    return 0;
  }
  return 1;
}



// ===== sub_76C20  DelegateGuildLeaderJob__handleJob  size=175 =====

undefined8 DelegateGuildLeaderJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__DelegateGuildLeader(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x71b,
                     L"[%s], %s; failed to delegate guild leader, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, oldLeaderPcId:0x%I64X, newLeaderPcId:0x%I64X"
                     ,L"job context",L"DelegateGuildLeaderJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_76CD0  UpdateGuildLevelJob__verifyParameter  size=386 =====

undefined8 UpdateGuildLevelJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  int iVar1;
  longlong lVar2;
  int *piVar3;
  longlong lVar4;
  int iVar5;
  
  lVar2 = *(longlong *)(param_1 + 0x10);
  if ((((lVar2 == 0) || (*(longlong *)(param_1 + 0x18) == 0)) ||
      (*(char *)(param_1 + 0x62) < '\x01')) ||
     ((iVar1 = *(int *)(param_1 + 0xdc), iVar1 < 1 || (*(int *)(param_1 + 0xe0) == 0)))) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x743,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, guildId:0x%I64X, variation:%d"
                     ,L"job context",L"UpdateGuildLevelJob::verifyParameter",
                     *(undefined8 *)(param_1 + 8),lVar2,*(undefined8 *)(param_1 + 0x18),
                     (int)*(char *)(param_1 + 0x62));
LAB_7ff6740f6e35:
    *param_2 = 0x6a;
    return 0;
  }
  iVar5 = 0;
  if (0 < iVar1) {
    piVar3 = (int *)(param_1 + 0x6c);
    do {
      if (((short)piVar3[-1] < 0) || (*piVar3 < 1)) {
        lVar4 = (longlong)iVar5;
        FUN_7ff674131d20(0,L"JobContext.cpp",0x74b,
                         L"[%s], %s; invalid item, index:%d, itemDataId:%u, itemLevel:%d, itemAmount:%d"
                         ,L"job context",L"UpdateGuildLevelJob::verifyParameter",
                         L"gameTid:0x%I64X, pcId:0x%I64X, guildId:0x%I64X, variation:%d",iVar5,
                         *(undefined4 *)(param_1 + 100 + lVar4 * 0xc),
                         (int)*(short *)(param_1 + 0x68 + lVar4 * 0xc),
                         *(undefined4 *)(param_1 + (lVar4 * 3 + 0x1b) * 4),
                         *(undefined8 *)(param_1 + 8),lVar2,*(longlong *)(param_1 + 0x18),
                         (int)*(char *)(param_1 + 0x62));
        goto LAB_7ff6740f6e35;
      }
      iVar5 = iVar5 + 1;
      piVar3 = piVar3 + 3;
    } while (iVar5 < iVar1);
  }
  return 1;
}



// ===== sub_76E60  UpdateGuildLevelJob__handleJob  size=191 =====

undefined8 UpdateGuildLevelJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined2 uVar2;
  int local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__UpdateGuildLevel(local_res18,param_1);
  if (cVar1 != '\0') {
    return 1;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",0x758,
                   L"[%s], %s; failed to update guild level, dbRetValue:%d, gameTid:0x%I64X, pcId:0x%I64X, guildId:0x%I64X, variation:%d"
                   ,L"job context",L"UpdateGuildLevelJob::handleJob",local_res18[0],
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),(int)*(char *)(param_1 + 0x62));
  uVar2 = 3;
  if (local_res18[0] == 2) {
    uVar2 = 0x6b;
  }
  *param_2 = uVar2;
  return 0;
}



// ===== sub_76F20  UpdateGuildNotificationMessageJob__verifyParameter  size=118 =====

undefined8 UpdateGuildNotificationMessageJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (*(longlong *)(param_1 + 0x10) < 1) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x779,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, notificationMessage:%s"
                     ,L"job context",L"UpdateGuildNotificationMessageJob::verifyParameter",
                     *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),param_1 + 0x18);
    *param_2 = 0x6c;
    return 0;
  }
  return 1;
}



// ===== sub_76FA0  UpdateGuildNotificationMessageJob__handleJob  size=163 =====

undefined8 UpdateGuildNotificationMessageJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__UpdateGuildNotificationMessage(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x784,
                     L"[%s], %s; failed to update guild notification message, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, notificationMessage:%s"
                     ,L"job context",L"UpdateGuildNotificationMessageJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),param_1 + 0x18);
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_77050  UpdateGuildGradeAuthorityJob__verifyParameter  size=137 =====

undefined8 UpdateGuildGradeAuthorityJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (*(longlong *)(param_1 + 0x10) < 1) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x7a1,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d"
                     ,L"job context",L"UpdateGuildGradeAuthorityJob::verifyParameter",
                     *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                     *(undefined4 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x1c),
                     *(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24));
    *param_2 = 0x6d;
    return 0;
  }
  return 1;
}



// ===== sub_770E0  UpdateGuildGradeAuthorityJob__handleJob  size=195 =====

undefined8 UpdateGuildGradeAuthorityJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__UpdateGuildGradeAuthority(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x7ac,
                     L"[%s], %s; failed to update guild grade authority, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d"
                     ,L"job context",L"UpdateGuildGradeAuthorityJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined4 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x1c),
                     *(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_771B0  UpdateGuildMemberGradeJob__verifyParameter  size=145 =====

ulonglong UpdateGuildMemberGradeJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  
  if ((((*(longlong *)(param_1 + 0x10) < 1) || (*(longlong *)(param_1 + 0x18) < 1)) ||
      (*(char *)(param_1 + 0x20) < '\x02')) || ('\x05' < *(char *)(param_1 + 0x20))) {
    uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x7c9,
                             L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d"
                             ,L"job context",L"UpdateGuildMemberGradeJob::verifyParameter",
                             *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                             *(undefined8 *)(param_1 + 0x18),(int)*(char *)(param_1 + 0x20));
    *param_2 = 0x6e;
    return uVar1 & 0xffffffffffffff00;
  }
  return 1;
}



// ===== sub_77250  UpdateGuildMemberGradeJob__handleJob  size=174 =====

undefined8 UpdateGuildMemberGradeJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__UpdateGuildMemberGrade(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x7d4,
                     L"[%s], %s; failed to update guild member grade, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d"
                     ,L"job context",L"UpdateGuildMemberGradeJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),(int)*(char *)(param_1 + 0x20));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_774C0  LoadGuildBankBalanceListJob__verifyParameter  size=102 =====

undefined8 LoadGuildBankBalanceListJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (*(longlong *)(param_1 + 8) == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x806,L"[%s], %s; invalid parameter, guildId:0x%I64X",
                     L"job context",L"LoadGuildBankBalanceListJob::verifyParameter",0);
    *param_2 = 0x61;
    return 0;
  }
  return 1;
}



// ===== sub_77530  LoadGuildBankBalanceListJob__handleJob  size=145 =====

undefined8 LoadGuildBankBalanceListJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = FUN_7ff6740a99e0(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x812,
                     L"[%s], %s; failed to load guild bank balance list, dbRetValue:%d, guildId:0x%I64X"
                     ,L"job context",L"LoadGuildBankBalanceListJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_77790  LoadGuildCombatRecordListJob__verifyParameter  size=102 =====

undefined8 LoadGuildCombatRecordListJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (*(longlong *)(param_1 + 8) == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x846,L"[%s], %s; invalid parameter, guildId:0x%I64X",
                     L"job context",L"LoadGuildCombatRecordListJob::verifyParameter",0);
    *param_2 = 4;
    return 0;
  }
  return 1;
}



// ===== sub_77800  LoadGuildCombatRecordListJob__handleJob  size=145 =====

undefined8 LoadGuildCombatRecordListJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = FUN_7ff6740c1b00(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x853,
                     L"[%s], %s; failed to load guild combat record list, dbRetValue:%d, guildId:%I64X"
                     ,L"job context",L"LoadGuildCombatRecordListJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_77C40  LoadGuildCraftListJob__verifyParameter  size=102 =====

undefined8 LoadGuildCraftListJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (*(longlong *)(param_1 + 8) == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x8a9,L"[%s], %s; invalid parameter, guildId:0x%I64X",
                     L"job context",L"LoadGuildCraftListJob::verifyParameter",0);
    *param_2 = 99;
    return 0;
  }
  return 1;
}



// ===== sub_77CB0  LoadGuildCraftListJob__handleJob  size=933 =====

undefined8 LoadGuildCraftListJob__handleJob(longlong param_1,undefined2 *param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong *plVar4;
  char cVar5;
  int iVar6;
  longlong lVar7;
  int *piVar8;
  longlong *plVar9;
  longlong lVar10;
  undefined4 local_res18 [2];
  int *local_res20;
  undefined8 uVar11;
  
  uVar11 = 0xfffffffffffffffe;
  lVar10 = 0;
  local_res18[0] = 0;
  cVar5 = FUN_7ff6740a9e20(local_res18,param_1);
  if (cVar5 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x8b5,
                     L"[%s], %s; failed to load guild craft list, dbRetValue:%d, guildId:0x%I64X",
                     L"job context",L"LoadGuildCraftListJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),uVar11);
    *param_2 = 3;
LAB_7ff6740f7d3b:
    uVar11 = 0;
  }
  else {
    if (*(longlong *)(param_1 + 0x10) != *(longlong *)(param_1 + 0x18)) {
      lVar7 = *(longlong *)(param_1 + 0x18) - *(longlong *)(param_1 + 0x10) >> 3;
      local_res20 = (int *)(**(code **)(*DAT_7ff67421fd50 + 0x18))
                                     (DAT_7ff67421fd50,lVar7 * 0x20 + 8,L"JobContext.cpp",0x8bb);
      if (local_res20 == (int *)0x0) {
        piVar8 = (int *)0x0;
      }
      else {
        iVar6 = (int)lVar7;
        *local_res20 = iVar6;
        piVar8 = local_res20 + 2;
        _eh_vector_constructor_iterator_
                  (piVar8,0x20,iVar6,(_func_void_void_ptr *)&LAB_7ff6740f8ae0,FUN_7ff6740f9ee0);
      }
      *(int **)(param_1 + 0x30) = piVar8;
      lVar7 = *(longlong *)(param_1 + 0x18) - *(longlong *)(param_1 + 0x10) >> 3;
      local_res20 = (int *)(**(code **)(*DAT_7ff67421fd50 + 0x18))
                                     (DAT_7ff67421fd50,lVar7 * 0x30 + 8,L"JobContext.cpp",0x8bc);
      if (local_res20 == (int *)0x0) {
        piVar8 = (int *)0x0;
      }
      else {
        iVar6 = (int)lVar7;
        *local_res20 = iVar6;
        piVar8 = local_res20 + 2;
        _eh_vector_constructor_iterator_
                  (piVar8,0x30,iVar6,(_func_void_void_ptr *)&LAB_7ff6740f8810,FUN_7ff6740f8830);
      }
      *(int **)(param_1 + 0x38) = piVar8;
      lVar7 = *(longlong *)(param_1 + 0x18) - *(longlong *)(param_1 + 0x10) >> 3;
      local_res20 = (int *)(**(code **)(*DAT_7ff67421fd50 + 0x18))
                                     (DAT_7ff67421fd50,lVar7 * 0x30 + 8,L"JobContext.cpp",0x8bd);
      if (local_res20 == (int *)0x0) {
        piVar8 = (int *)0x0;
      }
      else {
        iVar6 = (int)lVar7;
        *local_res20 = iVar6;
        piVar8 = local_res20 + 2;
        _eh_vector_constructor_iterator_
                  (piVar8,0x30,iVar6,(_func_void_void_ptr *)&LAB_7ff6740f8250,FUN_7ff6740f8270);
      }
      *(int **)(param_1 + 0x40) = piVar8;
      lVar7 = *(longlong *)(param_1 + 0x18) - *(longlong *)(param_1 + 0x10) >> 3;
      local_res20 = (int *)(**(code **)(*DAT_7ff67421fd50 + 0x18))
                                     (DAT_7ff67421fd50,lVar7 * 0x30 + 8,L"JobContext.cpp",0x8be);
      if (local_res20 == (int *)0x0) {
        piVar8 = (int *)0x0;
      }
      else {
        iVar6 = (int)lVar7;
        *local_res20 = iVar6;
        piVar8 = local_res20 + 2;
        _eh_vector_constructor_iterator_
                  (piVar8,0x30,iVar6,(_func_void_void_ptr *)&LAB_7ff6740f8520,FUN_7ff6740f8540);
      }
      *(int **)(param_1 + 0x48) = piVar8;
      plVar9 = *(longlong **)(param_1 + 0x10);
      if (plVar9 != *(longlong **)(param_1 + 0x18)) {
        lVar7 = 0;
        do {
          plVar4 = (longlong *)*plVar9;
          if (plVar4 != (longlong *)0x0) {
            plVar1 = (longlong *)(lVar7 + *(longlong *)(param_1 + 0x30));
            plVar2 = (longlong *)(lVar10 + *(longlong *)(param_1 + 0x38));
            plVar3 = (longlong *)(lVar10 + *(longlong *)(param_1 + 0x40));
            local_res20 = (int *)(lVar10 + *(longlong *)(param_1 + 0x48));
            plVar1[1] = *plVar4;
            plVar2[1] = *plVar4;
            plVar3[1] = *plVar4;
            *(longlong *)((longlong)local_res20 + 8) = *plVar4;
            cVar5 = (**(code **)(*plVar1 + 8))(plVar1,param_2);
            if (cVar5 == '\0') goto LAB_7ff6740f7d3b;
            cVar5 = (**(code **)(*plVar1 + 0x10))(plVar1,param_2);
            if (cVar5 == '\0') goto LAB_7ff6740f7d3b;
            cVar5 = (**(code **)(*plVar2 + 8))(plVar2,param_2);
            if (cVar5 == '\0') goto LAB_7ff6740f7d3b;
            cVar5 = (**(code **)(*plVar2 + 0x10))(plVar2,param_2);
            if (cVar5 == '\0') goto LAB_7ff6740f7d3b;
            cVar5 = (**(code **)(*plVar3 + 8))(plVar3,param_2);
            if (cVar5 == '\0') goto LAB_7ff6740f7d3b;
            cVar5 = (**(code **)(*plVar3 + 0x10))(plVar3,param_2);
            if (cVar5 == '\0') goto LAB_7ff6740f7d3b;
            cVar5 = FUN_7ff6740f1ad0(local_res20,param_2);
            if (cVar5 == '\0') goto LAB_7ff6740f7d3b;
          }
          plVar9 = plVar9 + 1;
          lVar7 = lVar7 + 0x20;
          lVar10 = lVar10 + 0x30;
        } while (plVar9 != *(longlong **)(param_1 + 0x18));
      }
    }
    uVar11 = 1;
  }
  return uVar11;
}



// ===== sub_78410  LoadGuildCraftNormalMaterialListJob__verifyParameter  size=102 =====

undefined8
LoadGuildCraftNormalMaterialListJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (*(longlong *)(param_1 + 8) == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x90d,L"[%s], %s; invalid parameter, craftId:0x%I64X",
                     L"job context",L"LoadGuildCraftNormalMaterialListJob::verifyParameter",0);
    *param_2 = 99;
    return 0;
  }
  return 1;
}



// ===== sub_78480  LoadGuildCraftNormalMaterialListJob__handleJob  size=145 =====

undefined8 LoadGuildCraftNormalMaterialListJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__LoadGuildCraftNormalMaterialList(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x919,
                     L"[%s], %s; failed to load guild craft normal material list, dbRetValue:%d, craftId:%I64X"
                     ,L"job context",L"LoadGuildCraftNormalMaterialListJob::handleJob",
                     local_res18[0],*(undefined8 *)(param_1 + 8));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_78700  LoadGuildCraftBrandMaterialListJob__verifyParameter  size=102 =====

undefined8 LoadGuildCraftBrandMaterialListJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (*(longlong *)(param_1 + 8) == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x94d,L"[%s], %s; invalid parameter, craftId:0x%I64X",
                     L"job context",L"LoadGuildCraftBrandMaterialListJob::verifyParameter",0);
    *param_2 = 99;
    return 0;
  }
  return 1;
}



// ===== sub_78770  LoadGuildCraftBrandMaterialListJob__handleJob  size=145 =====

undefined8 LoadGuildCraftBrandMaterialListJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = FUN_7ff6740aa8d0(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x959,
                     L"[%s], %s; failed to load guild craft brand material list, dbRetValue:%d, craftId:%I64X"
                     ,L"job context",L"LoadGuildCraftBrandMaterialListJob::handleJob",local_res18[0]
                     ,*(undefined8 *)(param_1 + 8));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_789D0  LoadGuildCraftAssentientListJob__verifyParameter  size=102 =====

undefined8 LoadGuildCraftAssentientListJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (*(longlong *)(param_1 + 8) == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x98e,L"[%s], %s; invalid parameter, craftId:0x%I64X",
                     L"job context",L"LoadGuildCraftAssentientListJob::verifyParameter",0);
    *param_2 = 99;
    return 0;
  }
  return 1;
}



// ===== sub_78A40  LoadGuildCraftAssentientListJob__handleJob  size=145 =====

undefined8 LoadGuildCraftAssentientListJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = FUN_7ff6740aad10(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x99a,
                     L"[%s], %s; failed to load guild craft assentient list, dbRetValue:%d, craftId:0x%I64X"
                     ,L"job context",L"LoadGuildCraftAssentientListJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_78B90  LoadGuildCraftProductJob__verifyParameter  size=102 =====

undefined8 LoadGuildCraftProductJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (*(longlong *)(param_1 + 8) == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x9c2,L"[%s], %s; invalid parameter, craftId:0x%I64X",
                     L"job context",L"LoadGuildCraftProductJob::verifyParameter",0);
    *param_2 = 99;
    return 0;
  }
  return 1;
}



// ===== sub_78C00  LoadGuildCraftProductJob__handleJob  size=145 =====

undefined8 LoadGuildCraftProductJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = FUN_7ff6740ab170(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x9ce,
                     L"[%s], %s; failed to load guild craft product, dbRetValue:%d, craftId:0x%I64X"
                     ,L"job context",L"LoadGuildCraftProductJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_78E30  GuildUniformContext__ComposeResponsePacket  size=1320 =====

undefined8 GuildUniformContext__ComposeResponsePacket(longlong param_1,longlong param_2)

{
  short sVar1;
  undefined8 uVar2;
  int iVar3;
  ulonglong uVar4;
  undefined4 *puVar5;
  short *psVar6;
  longlong lVar7;
  undefined8 *puVar8;
  ulonglong uVar9;
  wchar_t *pwVar10;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar11;
  
  uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  if (*(short **)(param_2 + 0x10) == (short *)0x0) {
    uVar9 = 0;
  }
  else {
    uVar9 = (ulonglong)(4000 - (int)**(short **)(param_2 + 0x10));
  }
  uVar4 = 0xffffffffffffffff;
  psVar6 = (short *)(param_1 + 200);
  do {
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    sVar1 = *psVar6;
    psVar6 = psVar6 + 1;
  } while (sVar1 != 0);
  if ((uVar9 & 0xffff) <= ~uVar4 * 2 + 0x19) {
    FUN_7ff674132240(param_2 + 8,param_2 + 0x48);
  }
  pwVar10 = *(wchar_t **)(param_1 + 0x150);
  sVar1 = FUN_7ff674097190(param_2,5,*(undefined8 *)(param_1 + 0x18),param_1 + 200,pwVar10,
                           *(undefined8 *)(param_1 + 0x158),
                           CONCAT44(uVar11,(int)*(char *)(param_1 + 0x160)));
  if (sVar1 == 0) {
LAB_7ff6740f9301:
    FUN_7ff674131d20(0,L"JobContext.cpp",0xa42,
                     L"[%s], %s; failed to compose guild uniform context response packet, uniformId:0x%I64X"
                     ,L"job context",L"GuildUniformContext::ComposeResponsePacket",
                     *(undefined8 *)(param_1 + 0x18));
    uVar2 = 0;
  }
  else {
    if ((*(short **)(param_2 + 0x10) == (short *)0x0) ||
       ((ushort)(4000U - **(short **)(param_2 + 0x10)) < 0x1d)) {
      FUN_7ff674132240(param_2 + 8,param_2 + 0x48);
    }
    if ((*(short **)(param_2 + 0x10) == (short *)0x0) ||
       ((ushort)(4000U - **(short **)(param_2 + 0x10)) < 2)) {
      FUN_7ff674132240(param_2 + 8,param_2 + 0x48);
    }
    FUN_7ff67413a200(param_2 + 0x48,param_2 + 8);
    lVar7 = 0;
    do {
      sVar1 = FUN_7ff674097190(param_2,1,(int)*(char *)(param_1 + 0x20 + lVar7));
      if (sVar1 == 0) goto LAB_7ff6740f9301;
      iVar3 = *(int *)(param_2 + 0x78 + (longlong)*(int *)(param_2 + 0x84) * 4) + 1;
      if (*(int *)(param_2 + 0xe8) < 0) {
        *(int *)(param_2 + 0x5c) = iVar3;
      }
      else {
        *(int *)((longlong)*(int *)(param_2 + 0xe8) * 0x20 + 0xa0 + param_2) = iVar3;
      }
      lVar7 = lVar7 + 1;
      psVar6 = *(short **)(param_2 + 0x60 + (longlong)*(int *)(param_2 + 0x84) * 8);
      *psVar6 = *psVar6 + 1;
    } while (lVar7 < 0x1c);
    FUN_7ff67413a4d0(param_2 + 0x48);
    if ((*(short **)(param_2 + 0x10) == (short *)0x0) ||
       ((ushort)(4000U - **(short **)(param_2 + 0x10)) < 0x1d)) {
      FUN_7ff674132240(param_2 + 8,param_2 + 0x48);
    }
    if ((*(short **)(param_2 + 0x10) == (short *)0x0) ||
       ((ushort)(4000U - **(short **)(param_2 + 0x10)) < 2)) {
      FUN_7ff674132240(param_2 + 8,param_2 + 0x48);
    }
    FUN_7ff67413a200(param_2 + 0x48,param_2 + 8);
    lVar7 = 0;
    do {
      sVar1 = FUN_7ff674097190(param_2,1,(int)*(char *)(param_1 + 0x3c + lVar7));
      if (sVar1 == 0) goto LAB_7ff6740f9301;
      iVar3 = *(int *)(param_2 + 0x78 + (longlong)*(int *)(param_2 + 0x84) * 4) + 1;
      if (*(int *)(param_2 + 0xe8) < 0) {
        *(int *)(param_2 + 0x5c) = iVar3;
      }
      else {
        *(int *)((longlong)*(int *)(param_2 + 0xe8) * 0x20 + 0xa0 + param_2) = iVar3;
      }
      lVar7 = lVar7 + 1;
      psVar6 = *(short **)(param_2 + 0x60 + (longlong)*(int *)(param_2 + 0x84) * 8);
      *psVar6 = *psVar6 + 1;
    } while (lVar7 < 0x1c);
    FUN_7ff67413a4d0(param_2 + 0x48);
    if ((*(short **)(param_2 + 0x10) == (short *)0x0) ||
       ((ushort)(4000U - **(short **)(param_2 + 0x10)) < 0x71)) {
      FUN_7ff674132240(param_2 + 8,param_2 + 0x48);
    }
    if ((*(short **)(param_2 + 0x10) == (short *)0x0) ||
       ((ushort)(4000U - **(short **)(param_2 + 0x10)) < 2)) {
      FUN_7ff674132240(param_2 + 8,param_2 + 0x48);
    }
    FUN_7ff67413a200(param_2 + 0x48,param_2 + 8);
    lVar7 = 0;
    puVar5 = (undefined4 *)(param_1 + 0x58);
    do {
      sVar1 = FUN_7ff674097190(param_2,1,*puVar5);
      if (sVar1 == 0) goto LAB_7ff6740f9301;
      iVar3 = *(int *)(param_2 + 0x78 + (longlong)*(int *)(param_2 + 0x84) * 4) + 1;
      if (*(int *)(param_2 + 0xe8) < 0) {
        *(int *)(param_2 + 0x5c) = iVar3;
      }
      else {
        *(int *)((longlong)*(int *)(param_2 + 0xe8) * 0x20 + 0xa0 + param_2) = iVar3;
      }
      lVar7 = lVar7 + 1;
      puVar5 = puVar5 + 1;
      psVar6 = *(short **)(param_2 + 0x60 + (longlong)*(int *)(param_2 + 0x84) * 8);
      *psVar6 = *psVar6 + 1;
    } while (lVar7 < 0x1c);
    FUN_7ff67413a4d0(param_2 + 0x48);
    if ((*(short **)(param_2 + 0x10) == (short *)0x0) ||
       ((ushort)(4000U - **(short **)(param_2 + 0x10)) < 2)) {
      FUN_7ff674132240(param_2 + 8,param_2 + 0x48);
    }
    FUN_7ff67413a200(param_2 + 0x48,param_2 + 8);
    puVar8 = *(undefined8 **)(param_1 + 0x168);
    if (puVar8 != *(undefined8 **)(param_1 + 0x170)) {
      do {
        uVar11 = (undefined4)((ulonglong)pwVar10 >> 0x20);
        puVar5 = (undefined4 *)*puVar8;
        if (puVar5 == (undefined4 *)0x0) {
          FUN_7ff674131d20(0,L"JobContext.cpp",0xa34,
                           L"== CRASH == [%s], %s; material is null, material:0x%p, uniformId:0x%I64X"
                           ,L"job context",L"GuildUniformContext::ComposeResponsePacket",0,
                           *(undefined8 *)(param_1 + 0x18));
          pwVar10 = L"GuildUniformContext::ComposeResponsePacket";
          FUN_7ff674131110(L"JobContext.cpp",0xa34,
                           L"== CRASH == [%s], %s; material is null, material:0x%p, uniformId:0x%I64X"
                           ,L"job context",L"GuildUniformContext::ComposeResponsePacket",0,
                           *(undefined8 *)(param_1 + 0x18));
        }
        else {
          if (param_2 == 0) goto LAB_7ff6740f9301;
          if ((*(short **)(param_2 + 0x10) == (short *)0x0) ||
             ((ushort)(4000U - **(short **)(param_2 + 0x10)) < 10)) {
            FUN_7ff674132240(param_2 + 8,param_2 + 0x48);
          }
          pwVar10 = (wchar_t *)CONCAT44(uVar11,puVar5[2]);
          sVar1 = FUN_7ff674097190(param_2,3,*puVar5,(int)*(short *)(puVar5 + 1),pwVar10);
          if (sVar1 == 0) goto LAB_7ff6740f9301;
          if (*(int *)(param_2 + 0xe8) < 0) {
            *(int *)(param_2 + 0x5c) =
                 *(int *)(param_2 + 0x78 + (longlong)*(int *)(param_2 + 0x84) * 4) + 1;
          }
          else {
            *(int *)((longlong)*(int *)(param_2 + 0xe8) * 0x20 + 0xa0 + param_2) =
                 *(int *)(param_2 + 0x78 + (longlong)*(int *)(param_2 + 0x84) * 4) + 1;
          }
          psVar6 = *(short **)(param_2 + 0x60 + (longlong)*(int *)(param_2 + 0x84) * 8);
          *psVar6 = *psVar6 + 1;
        }
        puVar8 = puVar8 + 1;
      } while (puVar8 != *(undefined8 **)(param_1 + 0x170));
    }
    FUN_7ff67413a4d0(param_2 + 0x48);
    uVar2 = 1;
  }
  return uVar2;
}



// ===== sub_79460  LoadGuildUniformListJob__verifyParameter  size=100 =====

ulonglong LoadGuildUniformListJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  lVar1 = *(longlong *)(param_1 + 8);
  if (lVar1 < 1) {
    uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0xa60,
                             L"[%s], %s; invalid parameter, guildId:0x%I64X",L"job context",
                             L"LoadGuildUniformListJob::verifyParameter",lVar1);
    *param_2 = 99;
    return uVar2 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
}



// ===== sub_794D0  LoadGuildUniformListJob__handleJob  size=490 =====

undefined8 LoadGuildUniformListJob__handleJob(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  char cVar2;
  longlong *plVar3;
  undefined4 local_res18 [4];
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar4;
  undefined8 uVar5;
  undefined *local_40;
  undefined8 local_38;
  longlong local_30;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar5 = 0xfffffffffffffffe;
  local_res18[0] = 0;
  cVar2 = FUN_7ff6740ab5c0(local_res18,param_1);
  if (cVar2 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xa6c,
                     L"[%s], %s; failed to load guild uniform list, dbRetValue:%d, guildId:0x%I64X",
                     L"job context",L"LoadGuildUniformListJob::handleJob",
                     CONCAT44(uVar4,local_res18[0]),*(undefined8 *)(param_1 + 8),uVar5);
    *param_2 = 3;
    uVar5 = 0;
  }
  else {
    plVar3 = *(longlong **)(param_1 + 0x10);
    if (plVar3 != *(longlong **)(param_1 + 0x18)) {
      do {
        lVar1 = *plVar3;
        if (lVar1 == 0) {
          FUN_7ff674131d20(0,L"JobContext.cpp",0xa74,
                           L"== CRASH == [%s], %s; uniform context is null, uniformContext:0x%p, guildId:0x%I64X"
                           ,L"job context",L"LoadGuildUniformListJob::handleJob",0,
                           *(undefined8 *)(param_1 + 8),uVar5);
          FUN_7ff674131110(L"JobContext.cpp",0xa74,
                           L"== CRASH == [%s], %s; uniform context is null, uniformContext:0x%p, guildId:0x%I64X"
                           ,L"job context",L"LoadGuildUniformListJob::handleJob",0,
                           *(undefined8 *)(param_1 + 8));
        }
        else if (*(char *)(lVar1 + 0x160) == '\x01') {
          local_38 = *(undefined8 *)(lVar1 + 0x18);
          local_40 = &DAT_7ff6741c3ab0;
          local_30 = lVar1;
          FUN_7ff674081130(lVar1,L"JobContext.cpp",0xaa1);
          cVar2 = (**(code **)(local_40 + 8))(&local_40,param_2);
          if ((cVar2 == '\0') ||
             (cVar2 = (**(code **)(local_40 + 0x10))(&local_40,param_2), cVar2 == '\0')) {
            local_40 = &DAT_7ff6741c3ab0;
            if (local_30 != 0) {
              FUN_7ff674081210(local_30,L"JobContext.cpp",0xaa7);
            }
            return 0;
          }
          local_40 = &DAT_7ff6741c3ab0;
          if (local_30 != 0) {
            FUN_7ff674081210(local_30,L"JobContext.cpp",0xaa7);
          }
        }
        plVar3 = plVar3 + 1;
      } while (plVar3 != *(longlong **)(param_1 + 0x18));
    }
    uVar5 = 1;
  }
  return uVar5;
}



// ===== sub_796C0  LoadGuildUniformListJob__ComposeResponsePacket  size=350 =====

undefined8 LoadGuildUniformListJob__ComposeResponsePacket(longlong param_1,longlong param_2)

{
  short *psVar1;
  char cVar2;
  int iVar3;
  longlong *plVar4;
  
  if ((*(short **)(param_2 + 0x10) == (short *)0x0) ||
     ((ushort)(4000U - **(short **)(param_2 + 0x10)) < 2)) {
    FUN_7ff674132240(param_2 + 8,param_2 + 0x48);
  }
  FUN_7ff67413a200(param_2 + 0x48,param_2 + 8);
  plVar4 = *(longlong **)(param_1 + 0x10);
  if (plVar4 != *(longlong **)(param_1 + 0x18)) {
    do {
      if (*plVar4 == 0) {
        FUN_7ff674131d20(0,L"JobContext.cpp",0xa88,
                         L"== CRASH == [%s], %s; uniform context is null, uniformContext:0x%p, guildId:0x%I64X"
                         ,L"job context",L"LoadGuildUniformListJob::ComposeResponsePacket",0,
                         *(undefined8 *)(param_1 + 8));
        FUN_7ff674131110(L"JobContext.cpp",0xa88,
                         L"== CRASH == [%s], %s; uniform context is null, uniformContext:0x%p, guildId:0x%I64X"
                         ,L"job context",L"LoadGuildUniformListJob::ComposeResponsePacket",0,
                         *(undefined8 *)(param_1 + 8));
      }
      else {
        cVar2 = GuildUniformContext__ComposeResponsePacket(*plVar4,param_2);
        if (cVar2 == '\0') {
          return 0;
        }
        iVar3 = *(int *)(param_2 + 0x78 + (longlong)*(int *)(param_2 + 0x84) * 4) + 1;
        if (*(int *)(param_2 + 0xe8) < 0) {
          *(int *)(param_2 + 0x5c) = iVar3;
        }
        else {
          *(int *)((longlong)*(int *)(param_2 + 0xe8) * 0x20 + 0xa0 + param_2) = iVar3;
        }
        psVar1 = *(short **)(param_2 + 0x60 + (longlong)*(int *)(param_2 + 0x84) * 8);
        *psVar1 = *psVar1 + 1;
      }
      plVar4 = plVar4 + 1;
    } while (plVar4 != *(longlong **)(param_1 + 0x18));
  }
  FUN_7ff67413a4d0(param_2 + 0x48);
  return 1;
}



// ===== sub_798E0  LoadGuildUniformMaterialListJob__verifyParameter  size=100 =====

ulonglong LoadGuildUniformMaterialListJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  lVar1 = *(longlong *)(param_1 + 8);
  if (lVar1 < 1) {
    uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0xaaf,
                             L"[%s], %s; invalid parameter, uniformId:0x%I64X",L"job context",
                             L"LoadGuildUniformMaterialListJob::verifyParameter",lVar1);
    *param_2 = 99;
    return uVar2 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
}



// ===== sub_79950  LoadGuildUniformMaterialListJob__handleJob  size=145 =====

undefined8 LoadGuildUniformMaterialListJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = FUN_7ff6740abdf0(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xabb,
                     L"[%s], %s; failed to load guild uniform material list, dbRetValue:%d, uniformId:0x%I64X"
                     ,L"job context",L"LoadGuildUniformMaterialListJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_799F0  LoadGuildContentsListJob__verifyParameter  size=109 =====

ulonglong LoadGuildContentsListJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  if (lVar1 < 1) {
    uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0xad2,
                             L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X",
                             L"job context",L"LoadGuildContentsListJob::verifyParameter",
                             *(undefined8 *)(param_1 + 8),lVar1);
    *param_2 = 99;
    return uVar2 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
}



// ===== sub_79AF0  DepositInGuildBankByManagerJob__verifyParameter  size=201 =====

ulonglong DepositInGuildBankByManagerJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  short sVar1;
  ulonglong uVar2;
  bool bVar3;
  
  if ((((0 < *(longlong *)(param_1 + 0x18)) && (-1 < *(int *)(param_1 + 0x20))) &&
      (sVar1 = *(short *)(param_1 + 0x24), -1 < sVar1)) &&
     ((0 < *(longlong *)(param_1 + 0x28) && (0 < *(longlong *)(param_1 + 0x30))))) {
    if (*(int *)(param_1 + 0x20) == 0) {
      bVar3 = sVar1 == 0;
    }
    else {
      bVar3 = 0 < sVar1;
    }
    if (bVar3) {
      return 1;
    }
  }
  uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0xb0b,
                           L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d, itemAmountLimit:%I64d"
                           ,L"job context",L"DepositInGuildBankByManagerJob::verifyParameter",
                           *(undefined8 *)(param_1 + 0x10),*(longlong *)(param_1 + 0x18),
                           *(undefined4 *)(param_1 + 0x20),(int)*(short *)(param_1 + 0x24),
                           *(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x30));
  *param_2 = 0x72;
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_79BC0  DepositInGuildBankByManagerJob__handleJob  size=309 =====

undefined8 DepositInGuildBankByManagerJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined2 uVar2;
  int local_res18 [4];
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar3;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar4;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar5;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  local_res18[0] = 0;
  cVar1 = CacheDB__DepositInGuildBankByManager(local_res18,param_1);
  if (cVar1 != '\0') {
    FUN_7ff674131d20(1,L"JobContext.cpp",0xb23,
                     L"[%s], %s; succeeded to deposit in guild bank by manager, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d, itemAmountLimit:%I64d"
                     ,L"job context",L"DepositInGuildBankByManagerJob::handleJob",
                     *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                     CONCAT44(uVar4,*(undefined4 *)(param_1 + 0x20)),(int)*(short *)(param_1 + 0x24)
                     ,*(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x30));
    return 1;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",0xb17,
                   L"[%s], %s; failed to deposit in guild bank by manager, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d, itemAmountLimit:%I64d"
                   ,L"job context",L"DepositInGuildBankByManagerJob::handleJob",
                   CONCAT44(uVar3,local_res18[0]),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x20),
                   CONCAT44(uVar5,(int)*(short *)(param_1 + 0x24)),*(undefined8 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x30));
  uVar2 = 3;
  if (local_res18[0] == 2) {
    uVar2 = 0x73;
  }
  *param_2 = uVar2;
  return 0;
}



// ===== sub_79D00  WithdrawFromGuildBankByManagerJob__verifyParameter  size=185 =====

ulonglong WithdrawFromGuildBankByManagerJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  short sVar1;
  ulonglong uVar2;
  bool bVar3;
  
  if ((((0 < *(longlong *)(param_1 + 0x18)) && (-1 < *(int *)(param_1 + 0x20))) &&
      (sVar1 = *(short *)(param_1 + 0x24), -1 < sVar1)) && (0 < *(longlong *)(param_1 + 0x28))) {
    if (*(int *)(param_1 + 0x20) == 0) {
      bVar3 = sVar1 == 0;
    }
    else {
      bVar3 = 0 < sVar1;
    }
    if (bVar3) {
      return 1;
    }
  }
  uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0xb3e,
                           L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d"
                           ,L"job context",L"WithdrawFromGuildBankByManagerJob::verifyParameter",
                           *(undefined8 *)(param_1 + 0x10),*(longlong *)(param_1 + 0x18),
                           *(undefined4 *)(param_1 + 0x20),(int)*(short *)(param_1 + 0x24),
                           *(undefined8 *)(param_1 + 0x28));
  *param_2 = 0x74;
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_79DC0  WithdrawFromGuildBankByManagerJob__handleJob  size=285 =====

undefined8 WithdrawFromGuildBankByManagerJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined2 uVar2;
  int local_res18 [4];
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar3;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar4;
  undefined8 in_stack_ffffffffffffffe8;
  undefined4 uVar5;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffe8 >> 0x20);
  local_res18[0] = 0;
  cVar1 = CacheDB__WithdrawFromGuildBankByManager(local_res18,param_1);
  if (cVar1 != '\0') {
    FUN_7ff674131d20(1,L"JobContext.cpp",0xb56,
                     L"[%s], %s; succeeded to withdraw from guild bank by manager, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d"
                     ,L"job context",L"WithdrawFromGuildBankByManagerJob::handleJob",
                     *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                     CONCAT44(uVar4,*(undefined4 *)(param_1 + 0x20)),(int)*(short *)(param_1 + 0x24)
                     ,*(undefined8 *)(param_1 + 0x28));
    return 1;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",0xb4a,
                   L"[%s], %s; failed to withdraw from guild bank by manager, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d"
                   ,L"job context",L"WithdrawFromGuildBankByManagerJob::handleJob",
                   CONCAT44(uVar3,local_res18[0]),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x20),
                   CONCAT44(uVar5,(int)*(short *)(param_1 + 0x24)),*(undefined8 *)(param_1 + 0x28));
  uVar2 = 3;
  if (local_res18[0] == 2) {
    uVar2 = 0x75;
  }
  *param_2 = uVar2;
  return 0;
}



// ===== sub_79EF0  AbandonGuildCraftJob__verifyParameter  size=184 =====

ulonglong AbandonGuildCraftJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  
  if ((((*(longlong *)(param_1 + 0x10) == 0) || (*(longlong *)(param_1 + 0x18) == 0)) ||
      (*(longlong *)(param_1 + 0x20) == 0)) ||
     (((*(char *)(param_1 + 0x28) < '\x01' || ('\x02' < *(char *)(param_1 + 0x28))) ||
      ((*(char *)(param_1 + 0x29) < '\x01' || ('\x02' < *(char *)(param_1 + 0x29))))))) {
    uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0xb79,
                             L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcId:0x%I64X, craftScale:%d, contractType:%d"
                             ,L"job context",L"AbandonGuildCraftJob::verifyParameter",
                             *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                             *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                             (int)*(char *)(param_1 + 0x28),(int)*(char *)(param_1 + 0x29));
    *param_2 = 0x81;
    return uVar1 & 0xffffffffffffff00;
  }
  return 1;
}



// ===== sub_79FB0  AbandonGuildCraftJob__handleJob  size=311 =====

undefined8 AbandonGuildCraftJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined2 uVar2;
  int local_res18 [4];
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar3;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar4;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  local_res18[0] = 0;
  cVar1 = CacheDB__AbandonGuildCraft(local_res18,param_1);
  if (cVar1 != '\0') {
    FUN_7ff674131d20(1,L"JobContext.cpp",0xb91,
                     L"[%s], %s; succeeded to abandon guild craft, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcId:0x%I64X, craftScale:%d, contractType:%d"
                     ,L"job context",L"AbandonGuildCraftJob::handleJob",*(undefined8 *)(param_1 + 8)
                     ,*(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                     *(undefined8 *)(param_1 + 0x20),CONCAT44(uVar4,(int)*(char *)(param_1 + 0x28)),
                     (int)*(char *)(param_1 + 0x29));
    return 1;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",0xb85,
                   L"[%s], %s; failed to abandon guild craft, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcId:0x%I64X, craftScale:%d, contractType:%d"
                   ,L"job context",L"AbandonGuildCraftJob::handleJob",CONCAT44(uVar3,local_res18[0])
                   ,*(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                   (int)*(char *)(param_1 + 0x28),(int)*(char *)(param_1 + 0x29));
  uVar2 = 3;
  if (local_res18[0] == 2) {
    uVar2 = 0x82;
  }
  *param_2 = uVar2;
  return 0;
}



// ===== sub_7A0F0  AssentGuildCraftJob__verifyParameter  size=174 =====

undefined8 AssentGuildCraftJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if ((((*(longlong *)(param_1 + 0x10) == 0) || (*(longlong *)(param_1 + 0x18) == 0)) ||
      (*(longlong *)(param_1 + 0x68) == 0)) ||
     ((*(char *)(param_1 + 0x70) < '\x01' || (*(char *)(param_1 + 0x71) < '\x01')))) {
    *param_2 = 0x78;
    FUN_7ff674131d20(0,L"JobContext.cpp",0xbb4,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, craftId:0x%I64X, craftUnionType:%d, assentQuota:%d"
                     ,L"job context",L"AssentGuildCraftJob::verifyParameter",
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),param_1 + 0x20,*(undefined8 *)(param_1 + 0x68),
                     (int)*(char *)(param_1 + 0x70),(int)*(char *)(param_1 + 0x71));
    return 0;
  }
  return 1;
}



// ===== sub_7A1A0  AssentGuildCraftJob__handleJob  size=340 =====

ulonglong AssentGuildCraftJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  ulonglong uVar2;
  undefined4 local_res10 [2];
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar3;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar4;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  *param_2 = 1;
  local_res10[0] = 0;
  cVar1 = CacheDB__AssentGuildCraft(local_res10,param_1);
  if (cVar1 == '\0') {
    uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0xbc1,
                             L"[%s], %s; failed to assent guild craft, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, craftId:0x%I64X, craftUnionType:%d, assentQuota:%d"
                             ,L"job context",L"AssentGuildCraftJob::handleJob",
                             CONCAT44(uVar3,local_res10[0]),*(undefined8 *)(param_1 + 8),
                             *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                             param_1 + 0x20,*(undefined8 *)(param_1 + 0x68),
                             (int)*(char *)(param_1 + 0x70),(int)*(char *)(param_1 + 0x71));
    *param_2 = 3;
    return uVar2 & 0xffffffffffffff00;
  }
  FUN_7ff674131d20(1,L"JobContext.cpp",0xbc6,
                   L"[%s], %s; succeeded to assent guild craft, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, craftId:0x%I64X, craftUnionType:%d, assentQuota:%d"
                   ,L"job context",L"AssentGuildCraftJob::handleJob",*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),param_1 + 0x20,
                   *(undefined8 *)(param_1 + 0x68),CONCAT44(uVar4,(int)*(char *)(param_1 + 0x70)),
                   (int)*(char *)(param_1 + 0x71));
  return 1;
}



// ===== sub_7A300  MakeGuildCraftJob__verifyParameter  size=194 =====

undefined8 MakeGuildCraftJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if ((((*(longlong *)(param_1 + 0x58) == 0) || (*(longlong *)(param_1 + 0x60) == 0)) ||
      (*(int *)(param_1 + 0x68) < 1)) ||
     (((*(int *)(param_1 + 0x6c) == 0 || (*(short *)(param_1 + 0x70) < 1)) ||
      (*(int *)(param_1 + 0x74) < 1)))) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xbec,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcName:%s, craftId:0x%I64X, guildId:0x%I64X, makeTimeInSeconds:%d, productDataId:%u, productLevel:%d, productAmount:%d"
                     ,L"job context",L"MakeGuildCraftJob::verifyParameter",
                     *(undefined8 *)(param_1 + 8),param_1 + 0x10,*(longlong *)(param_1 + 0x58),
                     *(undefined8 *)(param_1 + 0x60),*(undefined4 *)(param_1 + 0x68),
                     *(undefined4 *)(param_1 + 0x6c),(int)*(short *)(param_1 + 0x70),
                     *(undefined4 *)(param_1 + 0x74));
    *param_2 = 0x7d;
    return 0;
  }
  return 1;
}



// ===== sub_7A3D0  MakeGuildCraftJob__handleJob  size=341 =====

undefined8 MakeGuildCraftJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar2;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar3;
  
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar2 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  local_res18[0] = 0;
  cVar1 = CacheDB__MakeGuildCraft(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xbf8,
                     L"[%s], %s; failed to make guild craft, dbRetValue:%d, gameTid:0x%I64X, pcName:%s, craftId:0x%I64X, guildId:0x%I64X, makeTimeInSeconds:%d, productDataId:%u, productLevel:%d, productAmount:%d"
                     ,L"job context",L"MakeGuildCraftJob::handleJob",CONCAT44(uVar2,local_res18[0]),
                     *(undefined8 *)(param_1 + 8),param_1 + 0x10,*(undefined8 *)(param_1 + 0x58),
                     *(undefined8 *)(param_1 + 0x60),*(undefined4 *)(param_1 + 0x68),
                     *(undefined4 *)(param_1 + 0x6c),(int)*(short *)(param_1 + 0x70),
                     *(undefined4 *)(param_1 + 0x74));
    *param_2 = 3;
    return 0;
  }
  FUN_7ff674131d20(1,L"JobContext.cpp",0xbfd,
                   L"[%s], %s; succeeded to make guild craft, gameTid:0x%I64X, pcName:%s, craftId:0x%I64X, guildId:0x%I64X, makeTimeInSeconds:%d, productDataId:%u, productLevel:%d, productAmount:%d"
                   ,L"job context",L"MakeGuildCraftJob::handleJob",*(undefined8 *)(param_1 + 8),
                   param_1 + 0x10,*(undefined8 *)(param_1 + 0x58),*(undefined8 *)(param_1 + 0x60),
                   CONCAT44(uVar3,*(undefined4 *)(param_1 + 0x68)),*(undefined4 *)(param_1 + 0x6c),
                   (int)*(short *)(param_1 + 0x70),*(undefined4 *)(param_1 + 0x74));
  return 1;
}



// ===== sub_7A530  FinishGuildCraftJob__verifyParameter  size=116 =====

ulonglong FinishGuildCraftJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  if ((lVar1 == 0) || (*(longlong *)(param_1 + 0x18) == 0)) {
    uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0xc18,
                             L"[%s], %s; invalid parameter, gameTid:0x%I64X, craftId:0x%I64X",
                             L"job context",L"FinishGuildCraftJob::verifyParameter",
                             *(undefined8 *)(param_1 + 8),lVar1);
    *param_2 = 0x7d;
    return uVar2 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
}



// ===== sub_7A5B0  FinishGuildCraftJob__handleJob  size=215 =====

undefined8 FinishGuildCraftJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar2;
  
  uVar2 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  local_res18[0] = 0;
  cVar1 = CacheDB__FinishGuildCraft(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xc24,
                     L"[%s], %s; failed to finish guild craft, dbRetValue:%d, gameTid:0x%I64X, craftId:0x%I64X"
                     ,L"job context",L"FinishGuildCraftJob::handleJob",
                     CONCAT44(uVar2,local_res18[0]),*(undefined8 *)(param_1 + 8),
                     *(undefined8 *)(param_1 + 0x10));
    *param_2 = 3;
    return 0;
  }
  FUN_7ff674131d20(1,L"JobContext.cpp",0xc29,
                   L"[%s], %s; succeeded to finish guild craft, gameTid:0x%I64X, craftId:0x%I64X",
                   L"job context",L"FinishGuildCraftJob::handleJob",*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10));
  return 1;
}



// ===== sub_7A770  ContractGuildUniformJob__Initialize  size=2488 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 ContractGuildUniformJob__Initialize(longlong param_1,longlong *param_2)

{
  undefined8 *puVar1;
  undefined4 *puVar2;
  longlong lVar3;
  longlong lVar4;
  short *psVar5;
  short sVar6;
  short sVar7;
  undefined8 uVar8;
  int iVar9;
  wchar_t *pwVar10;
  undefined1 auStack_108 [32];
  wchar_t *local_e8;
  wchar_t *local_e0;
  longlong local_d8;
  undefined8 local_d0;
  undefined4 *local_c8;
  longlong local_c0;
  undefined4 local_b8;
  int local_b0;
  undefined4 local_a8;
  undefined8 *local_98;
  undefined8 *local_90;
  undefined8 *local_88;
  undefined *local_80;
  char *local_78;
  undefined4 local_70;
  int local_6c;
  uint local_68;
  short asStack_60 [4];
  int aiStack_58 [4];
  ulonglong local_48;
  
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_108;
  if (*param_2 == 0) {
    local_d8 = 0;
    local_e0 = L"ContractGuildUniformJob::Initialize";
    local_e8 = L"job context";
    FUN_7ff674131d20(0,L"JobContext.cpp",0xc4d,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p");
    local_e0 = (wchar_t *)*param_2;
    local_e8 = L"ContractGuildUniformJob::Initialize";
    FUN_7ff674131110(L"JobContext.cpp",0xc4d,L"== CRASH == [%s], %s; invalid parameter, packet:0x%p"
                     ,L"job context");
    return 0;
  }
  local_98 = (undefined8 *)(param_1 + 8);
  local_78 = "hqqqsiCc;Cc;Ci;Cihi;";
  puVar1 = (undefined8 *)(param_1 + 0x18);
  local_80 = &DAT_7ff67419ea30;
  local_e8 = (wchar_t *)(param_1 + 0x10);
  puVar2 = (undefined4 *)(param_1 + 0x14c);
  local_d0 = 0x41;
  lVar3 = param_1 + 200;
  local_70 = 0x14;
  local_6c = 1;
  local_68 = 2;
  aiStack_58[3] = -1;
  local_e0 = (wchar_t *)puVar1;
  local_d8 = lVar3;
  local_c8 = puVar2;
  local_90 = (undefined8 *)local_e8;
  local_88 = puVar1;
  sVar6 = FUN_7ff674132b50(*param_2,&local_80,5,local_98);
  if (sVar6 == 0) {
    local_e0 = L"ContractGuildUniformJob::Initialize";
    local_e8 = L"job context";
    FUN_7ff674131d20(0,L"JobContext.cpp",0xc57,L"[%s], %s; failed to decompose packet");
    return 0;
  }
  lVar4 = *param_2;
  if (lVar4 == 0) {
    FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\PacketUtil.cpp",0xf1,&DAT_7ff674178378);
  }
  psVar5 = *(short **)(lVar4 + 8);
  sVar6 = FUN_7ff67413a9a0(&local_80,(longlong)psVar5 + (ulonglong)local_68 + 2,
                           (ushort)(*psVar5 - 2) - local_68);
  local_b0 = (int)sVar6;
  local_c0 = lVar3;
  if (local_b0 != 0x1c) {
    local_b8 = *puVar2;
    local_a8 = 0x1c;
    local_c8 = (undefined4 *)*puVar1;
    local_d0 = *local_90;
    local_d8 = *local_98;
    local_e0 = L"ContractGuildUniformJob::Initialize";
    local_e8 = L"job context";
    FUN_7ff674131d20(0,L"JobContext.cpp",0xc5e,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, baseParamCount:%d, maxParamCount:%d"
                    );
    return 0;
  }
  iVar9 = 0;
  do {
    sVar6 = FUN_7ff674132b50(*param_2,&local_80,1,(longlong)iVar9 + 0x20 + param_1);
    if (sVar6 == 0) {
      pwVar10 = 
      L"[%s], %s; failed to decompose packet; base param, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d"
      ;
      uVar8 = 0xc64;
      goto LAB_7ff6740fb0a1;
    }
    iVar9 = iVar9 + 1;
    local_6c = aiStack_58[aiStack_58[3]] + 1;
    asStack_60[aiStack_58[3]] = asStack_60[aiStack_58[3]] + -1;
  } while (iVar9 < 0x1c);
  if ((aiStack_58[3] < 0) || (local_78[aiStack_58[aiStack_58[3]]] != 'C')) {
    FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
  }
  (**(code **)(local_80 + 0x38))(&local_80);
  lVar3 = *param_2;
  aiStack_58[3] = aiStack_58[3] + -1;
  if (lVar3 == 0) {
    FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\PacketUtil.cpp",0xf1,&DAT_7ff674178378);
  }
  psVar5 = *(short **)(lVar3 + 8);
  sVar6 = FUN_7ff67413a9a0(&local_80,(longlong)psVar5 + (ulonglong)local_68 + 2,
                           (ushort)(*psVar5 - 2) - local_68);
  local_b0 = (int)sVar6;
  if (local_b0 != 0x1c) {
    local_b8 = *puVar2;
    local_a8 = 0x1c;
    local_c8 = (undefined4 *)*puVar1;
    local_d0 = *local_90;
    local_d8 = *local_98;
    local_e0 = L"ContractGuildUniformJob::Initialize";
    local_e8 = L"job context";
    FUN_7ff674131d20(0,L"JobContext.cpp",0xc6e,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, uniformParamCount:%d, maxParamCount:%d"
                    );
    return 0;
  }
  iVar9 = 0;
  do {
    sVar6 = FUN_7ff674132b50(*param_2,&local_80,1,(longlong)iVar9 + 0x3c + param_1);
    if (sVar6 == 0) {
      pwVar10 = 
      L"[%s], %s; failed to decompose packet; uniform param, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d"
      ;
      uVar8 = 0xc74;
      goto LAB_7ff6740fb0a1;
    }
    iVar9 = iVar9 + 1;
    local_6c = aiStack_58[aiStack_58[3]] + 1;
    asStack_60[aiStack_58[3]] = asStack_60[aiStack_58[3]] + -1;
  } while (iVar9 < 0x1c);
  if ((aiStack_58[3] < 0) || (local_78[aiStack_58[aiStack_58[3]]] != 'C')) {
    FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
  }
  (**(code **)(local_80 + 0x38))(&local_80);
  lVar3 = *param_2;
  aiStack_58[3] = aiStack_58[3] + -1;
  if (lVar3 == 0) {
    FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\PacketUtil.cpp",0xf1,&DAT_7ff674178378);
  }
  psVar5 = *(short **)(lVar3 + 8);
  sVar6 = FUN_7ff67413a9a0(&local_80,(longlong)psVar5 + (ulonglong)local_68 + 2,
                           (ushort)(*psVar5 - 2) - local_68);
  local_b0 = (int)sVar6;
  if (local_b0 != 0x1c) {
    local_b8 = *puVar2;
    local_a8 = 0x1c;
    local_c8 = (undefined4 *)*puVar1;
    local_d0 = *local_90;
    local_d8 = *local_98;
    local_e0 = L"ContractGuildUniformJob::Initialize";
    local_e8 = L"job context";
    FUN_7ff674131d20(0,L"JobContext.cpp",0xc7e,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, recipeIdCount:%d, maxRecipeIdCount:%d"
                    );
    return 0;
  }
  iVar9 = 0;
  do {
    sVar6 = FUN_7ff674132b50(*param_2,&local_80,1,param_1 + 0x58 + (longlong)iVar9 * 4);
    if (sVar6 == 0) {
      pwVar10 = 
      L"[%s], %s; failed to decompose packet; recipe id, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d"
      ;
      uVar8 = 0xc84;
LAB_7ff6740fb0a1:
      local_b8 = *puVar2;
      local_c8 = (undefined4 *)*puVar1;
      goto LAB_7ff6740fb0ac;
    }
    iVar9 = iVar9 + 1;
    local_6c = aiStack_58[aiStack_58[3]] + 1;
    asStack_60[aiStack_58[3]] = asStack_60[aiStack_58[3]] + -1;
  } while (iVar9 < 0x1c);
  if ((aiStack_58[3] < 0) || (local_78[aiStack_58[aiStack_58[3]]] != 'C')) {
    FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
  }
  (**(code **)(local_80 + 0x38))(&local_80);
  lVar3 = *param_2;
  aiStack_58[3] = aiStack_58[3] + -1;
  if (lVar3 == 0) {
    FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\PacketUtil.cpp",0xf1,&DAT_7ff674178378);
  }
  psVar5 = *(short **)(lVar3 + 8);
  sVar6 = FUN_7ff67413a9a0(&local_80,(longlong)psVar5 + (ulonglong)local_68 + 2,
                           (ushort)(*psVar5 - 2) - local_68);
  local_b0 = (int)sVar6;
  if (9 < (int)sVar6 - 1U) {
    local_b8 = *puVar2;
    local_a8 = 10;
    local_c8 = (undefined4 *)*local_88;
    local_d0 = *local_90;
    local_d8 = *local_98;
    local_e0 = L"ContractGuildUniformJob::Initialize";
    local_e8 = L"job context";
    FUN_7ff674131d20(0,L"JobContext.cpp",0xc8f,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, paymentItemCount:%d, maxPaymentItemCount:%d"
                    );
    return 0;
  }
  uVar8 = (**(code **)(*DAT_7ff67421fd50 + 0x20))
                    (DAT_7ff67421fd50,(longlong)sVar6 * 0xc,L"JobContext.cpp",0xc93);
  *(int *)(param_1 + 0x158) = local_b0;
  iVar9 = 0;
  *(undefined8 *)(param_1 + 0x150) = uVar8;
  if (0 < sVar6) {
    do {
      lVar3 = *(longlong *)(param_1 + 0x150) + (longlong)iVar9 * 0xc;
      if (*param_2 == 0) {
LAB_7ff6740fafe1:
        local_b8 = *puVar2;
        pwVar10 = 
        L"[%s], %s; failed to decompose packet; payment, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d"
        ;
        uVar8 = 0xc98;
        local_c8 = (undefined4 *)*local_88;
LAB_7ff6740fb0ac:
        local_d0 = *local_90;
        local_d8 = *local_98;
        local_e0 = L"ContractGuildUniformJob::Initialize";
        local_e8 = L"job context";
        FUN_7ff674131d20(0,L"JobContext.cpp",uVar8,pwVar10);
        return 0;
      }
      local_e8 = (wchar_t *)(lVar3 + 4);
      local_e0 = (wchar_t *)(lVar3 + 8);
      sVar7 = FUN_7ff674132b50(*param_2,&local_80,3);
      if (sVar7 == 0) goto LAB_7ff6740fafe1;
      iVar9 = iVar9 + 1;
      local_6c = aiStack_58[aiStack_58[3]] + 1;
      asStack_60[aiStack_58[3]] = asStack_60[aiStack_58[3]] + -1;
    } while (iVar9 < sVar6);
  }
  if ((aiStack_58[3] < 0) || (local_78[aiStack_58[aiStack_58[3]]] != 'C')) {
    FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
    FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
    FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
  }
  (**(code **)(local_80 + 0x38))(&local_80);
  local_b0 = *(undefined4 *)(param_1 + 0x158);
  aiStack_58[3] = aiStack_58[3] + -1;
  local_b8 = *puVar2;
  local_c8 = *(undefined4 **)(param_1 + 0x18);
  local_d0 = *(undefined8 *)(param_1 + 0x10);
  local_d8 = *(undefined8 *)(param_1 + 8);
  local_e0 = L"ContractGuildUniformJob::Initialize";
  local_e8 = L"job context";
  FUN_7ff674131d20(1,L"JobContext.cpp",0xc9f,
                   L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, paymentItemCount:%d"
                  );
  return 1;
}



// ===== sub_7B130  ContractGuildUniformJob__ReplySuccess  size=350 =====

void ContractGuildUniformJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xca7,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"ContractGuildUniformJob::ReplySuccess",0);
    FUN_7ff674131110(L"JobContext.cpp",0xca7,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"ContractGuildUniformJob::ReplySuccess",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hqqqqq",0xae,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x160),
                   *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x168));
  FUN_7ff674131d20(3,L"JobContext.cpp",0xcac,
                   L"[%s], %s; sent contract guild uniform success ack, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, uniformId:0x%I64X, registrationTime:%I64d"
                   ,L"job context",L"ContractGuildUniformJob::ReplySuccess",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),param_1 + 200,*(undefined4 *)(param_1 + 0x14c),
                   *(undefined8 *)(param_1 + 0x160),*(undefined8 *)(param_1 + 0x168));
  return;
}



// ===== sub_7B290  ContractGuildUniformJob__ReplyFailure  size=318 =====

void ContractGuildUniformJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xcb2,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"ContractGuildUniformJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0xcb2,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"ContractGuildUniformJob::ReplyFailure",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hqqqE",0xaf,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),(int)*param_3);
  FUN_7ff674131d20(3,L"JobContext.cpp",0xcb7,
                   L"[%s], %s; sent contract guild uniform failure ack, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, failReason:%d"
                   ,L"job context",L"ContractGuildUniformJob::ReplyFailure",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),param_1 + 200,*(undefined4 *)(param_1 + 0x14c),
                   (int)*param_3);
  return;
}



// ===== sub_7B3D0  ContractGuildUniformJob__verifyParameter  size=228 =====

ulonglong ContractGuildUniformJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  short sVar1;
  int iVar2;
  ulonglong uVar3;
  longlong lVar4;
  short *psVar5;
  
  if ((0 < *(longlong *)(param_1 + 0x10)) && (0 < *(longlong *)(param_1 + 0x18))) {
    lVar4 = -1;
    psVar5 = (short *)(param_1 + 200);
    do {
      if (lVar4 == 0) break;
      lVar4 = lVar4 + -1;
      sVar1 = *psVar5;
      psVar5 = psVar5 + 1;
    } while (sVar1 != 0);
    if ((((lVar4 != -2) && (0 < *(int *)(param_1 + 0x14c))) && (0 < *(int *)(param_1 + 0x158))) &&
       ((iVar2 = *(int *)(param_1 + 0x170), 0 < iVar2 && (iVar2 < 0x16)))) {
      return CONCAT71((uint7)(uint3)((uint)iVar2 >> 8),1);
    }
  }
  uVar3 = FUN_7ff674131d20(0,L"JobContext.cpp",0xcc2,
                           L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, paymentItemCount:%d"
                           ,L"job context",L"ContractGuildUniformJob::verifyParameter",
                           *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                           *(undefined8 *)(param_1 + 0x18),param_1 + 200,
                           *(undefined4 *)(param_1 + 0x14c),*(undefined4 *)(param_1 + 0x158));
  *param_2 = 0x83;
  return uVar3 & 0xffffffffffffff00;
}



// ===== sub_7B4C0  ContractGuildUniformJob__handleJob  size=331 =====

undefined8 ContractGuildUniformJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined2 uVar2;
  int local_res18 [4];
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar3;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar4;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar5;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  local_res18[0] = 0;
  cVar1 = CacheDB__ContractGuildUniform(local_res18,param_1);
  if (cVar1 != '\0') {
    FUN_7ff674131d20(1,L"JobContext.cpp",0xcda,
                     L"[%s], %s; succeeded to contract guild uniform, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, uniformId:0x%I64X, registrationTime:%I64d"
                     ,L"job context",L"ContractGuildUniformJob::handleJob",
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),param_1 + 200,
                     CONCAT44(uVar4,*(undefined4 *)(param_1 + 0x14c)),
                     *(undefined8 *)(param_1 + 0x160),*(undefined8 *)(param_1 + 0x168));
    return 1;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",0xcce,
                   L"[%s], %s; failed to contract guild uniform, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d"
                   ,L"job context",L"ContractGuildUniformJob::handleJob",
                   CONCAT44(uVar3,local_res18[0]),*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),param_1 + 200,
                   CONCAT44(uVar5,*(undefined4 *)(param_1 + 0x14c)));
  uVar2 = 3;
  if (local_res18[0] == 2) {
    uVar2 = 0x84;
  }
  *param_2 = uVar2;
  return 0;
}



// ===== sub_7B610  AbandonGuildUniformJob__Initialize  size=356 =====

bool AbandonGuildUniformJob__Initialize(longlong param_1,longlong *param_2)

{
  short sVar1;
  undefined2 local_res10 [4];
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xcef,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"AbandonGuildUniformJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0xcef,L"== CRASH == [%s], %s; invalid parameter, packet:0x%p"
                     ,L"job context",L"AbandonGuildUniformJob::Initialize",*param_2);
    return false;
  }
  local_res10[0] = 0;
  sVar1 = FUN_7ff674132ab0(*param_2,"hqqqq",local_res10,(undefined8 *)(param_1 + 8),
                           (undefined8 *)(param_1 + 0x10),(undefined8 *)(param_1 + 0x18),
                           (undefined8 *)(param_1 + 0x20));
  if (sVar1 != 0) {
    FUN_7ff674131d20(1,L"JobContext.cpp",0xcfc,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X"
                     ,L"job context",L"AbandonGuildUniformJob::Initialize",
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20));
  }
  else {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xcf9,L"[%s], %s; failed to decompose packet",
                     L"job context",L"AbandonGuildUniformJob::Initialize");
  }
  return sVar1 != 0;
}



// ===== sub_7B780  AbandonGuildUniformJob__ReplySuccess  size=294 =====

void AbandonGuildUniformJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xd04,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"AbandonGuildUniformJob::ReplySuccess",0);
    FUN_7ff674131110(L"JobContext.cpp",0xd04,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"AbandonGuildUniformJob::ReplySuccess",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hqqqq",0xb4,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                   *(undefined8 *)(param_1 + 0x20));
  FUN_7ff674131d20(3,L"JobContext.cpp",0xd09,
                   L"[%s], %s; sent abandon guild uniform success ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X"
                   ,L"job context",L"AbandonGuildUniformJob::ReplySuccess",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20));
  return;
}



// ===== sub_7B8B0  AbandonGuildUniformJob__ReplyFailure  size=314 =====

void AbandonGuildUniformJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xd0f,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"AbandonGuildUniformJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0xd0f,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"AbandonGuildUniformJob::ReplyFailure",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hqqqqE",0xb5,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                   *(undefined8 *)(param_1 + 0x20),(int)*param_3);
  FUN_7ff674131d20(3,L"JobContext.cpp",0xd14,
                   L"[%s], %s; sent abandon guild uniform failure ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X, failReason:%d"
                   ,L"job context",L"AbandonGuildUniformJob::ReplyFailure",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),(int)*param_3);
  return;
}



// ===== sub_7B9F0  AbandonGuildUniformJob__verifyParameter  size=141 =====

undefined8 AbandonGuildUniformJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (((*(longlong *)(param_1 + 0x10) < 1) || (*(longlong *)(param_1 + 0x18) < 1)) ||
     (*(longlong *)(param_1 + 0x20) < 1)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xd1c,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X"
                     ,L"job context",L"AbandonGuildUniformJob::verifyParameter",
                     *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20));
    *param_2 = 0x87;
    return 0;
  }
  return 1;
}



// ===== sub_7BA80  AbandonGuildUniformJob__handleJob  size=267 =====

undefined8 AbandonGuildUniformJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined2 uVar2;
  int local_res18 [4];
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar3;
  
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  local_res18[0] = 0;
  cVar1 = CacheDB__AbandonGuildUniform(local_res18,param_1);
  if (cVar1 != '\0') {
    FUN_7ff674131d20(1,L"JobContext.cpp",0xd34,
                     L"[%s], %s; succeeded to abandon guild uniform, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X"
                     ,L"job context",L"AbandonGuildUniformJob::handleJob",
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20));
    return 1;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",0xd28,
                   L"[%s], %s; failed to abandon guild uniform, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X"
                   ,L"job context",L"AbandonGuildUniformJob::handleJob",
                   CONCAT44(uVar3,local_res18[0]),*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                   *(undefined8 *)(param_1 + 0x20));
  uVar2 = 3;
  if (local_res18[0] == 2) {
    uVar2 = 0x88;
  }
  *param_2 = uVar2;
  return 0;
}



// ===== sub_7BB90  MakeGuildUniformJob__Initialize  size=354 =====

bool MakeGuildUniformJob__Initialize(longlong param_1,longlong *param_2)

{
  short sVar1;
  undefined2 local_res10 [4];
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xd4b,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"MakeGuildUniformJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0xd4b,L"== CRASH == [%s], %s; invalid parameter, packet:0x%p"
                     ,L"job context",L"MakeGuildUniformJob::Initialize",*param_2);
    return false;
  }
  local_res10[0] = 0;
  sVar1 = FUN_7ff674132ab0(*param_2,"hqqqi",local_res10,(undefined8 *)(param_1 + 8),
                           (undefined8 *)(param_1 + 0x10),(undefined8 *)(param_1 + 0x18),
                           (undefined4 *)(param_1 + 0x20));
  if (sVar1 != 0) {
    FUN_7ff674131d20(1,L"JobContext.cpp",0xd58,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, craftDuration:%d"
                     ,L"job context",L"MakeGuildUniformJob::Initialize",*(undefined8 *)(param_1 + 8)
                     ,*(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                     *(undefined4 *)(param_1 + 0x20));
  }
  else {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xd55,L"[%s], %s; failed to decompose packet",
                     L"job context",L"MakeGuildUniformJob::Initialize");
  }
  return sVar1 != 0;
}



// ===== sub_7BD00  MakeGuildUniformJob__ReplySuccess  size=319 =====

void MakeGuildUniformJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xd60,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"MakeGuildUniformJob::ReplySuccess",0);
    FUN_7ff674131110(L"JobContext.cpp",0xd60,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"MakeGuildUniformJob::ReplySuccess",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hqqqqq",0xb7,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                   *(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x30));
  FUN_7ff674131d20(3,L"JobContext.cpp",0xd65,
                   L"[%s], %s; sent make guild uniform success ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, craftDuration:%d, craftStartTime:%I64d, craftEndTime:%I64d"
                   ,L"job context",L"MakeGuildUniformJob::ReplySuccess",*(undefined8 *)(param_1 + 8)
                   ,*(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                   *(undefined4 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x30));
  return;
}



// ===== sub_7BE40  MakeGuildUniformJob__ReplyFailure  size=303 =====

void MakeGuildUniformJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xd6b,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"MakeGuildUniformJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0xd6b,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"MakeGuildUniformJob::ReplyFailure",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hqqqE",0xb8,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),(int)*param_3);
  FUN_7ff674131d20(3,L"JobContext.cpp",0xd70,
                   L"[%s], %s; sent make guild uniform failure ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, craftDuration:%d, failReason:%d"
                   ,L"job context",L"MakeGuildUniformJob::ReplyFailure",*(undefined8 *)(param_1 + 8)
                   ,*(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                   *(undefined4 *)(param_1 + 0x20),(int)*param_3);
  return;
}



// ===== sub_7BF70  MakeGuildUniformJob__verifyParameter  size=138 =====

undefined8 MakeGuildUniformJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (((*(longlong *)(param_1 + 0x10) < 1) || (*(longlong *)(param_1 + 0x18) < 1)) ||
     (*(int *)(param_1 + 0x20) < 1)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xd78,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, craftDuration:%d"
                     ,L"job context",L"MakeGuildUniformJob::verifyParameter",
                     *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x20));
    *param_2 = 0x89;
    return 0;
  }
  return 1;
}



// ===== sub_7C000  MakeGuildUniformJob__handleJob  size=272 =====

undefined8 MakeGuildUniformJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar2;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar3;
  undefined8 in_stack_ffffffffffffffe8;
  undefined4 uVar4;
  
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  uVar2 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffe8 >> 0x20);
  local_res18[0] = 0;
  cVar1 = CacheDB__MakeGuildUniform(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xd84,
                     L"[%s], %s; failed to make guild uniform, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, craftDuration:%d"
                     ,L"job context",L"MakeGuildUniformJob::handleJob",
                     CONCAT44(uVar2,local_res18[0]),*(undefined8 *)(param_1 + 8),
                     *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                     CONCAT44(uVar4,*(undefined4 *)(param_1 + 0x20)));
    *param_2 = 3;
    return 0;
  }
  FUN_7ff674131d20(1,L"JobContext.cpp",0xd89,
                   L"[%s], %s; succeeded to make guild uniform, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, craftDuration:%d, craftStartTime:%I64d, craftEndTime:%I64d"
                   ,L"job context",L"MakeGuildUniformJob::handleJob",*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                   CONCAT44(uVar3,*(undefined4 *)(param_1 + 0x20)),*(undefined8 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x30));
  return 1;
}



// ===== sub_7C110  FinishGuildUniformJob__Initialize  size=343 =====

bool FinishGuildUniformJob__Initialize(longlong param_1,longlong *param_2)

{
  short sVar1;
  undefined2 local_res10 [4];
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xd9d,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"FinishGuildUniformJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0xd9d,L"== CRASH == [%s], %s; invalid parameter, packet:0x%p"
                     ,L"job context",L"FinishGuildUniformJob::Initialize",*param_2);
    return false;
  }
  local_res10[0] = 0;
  sVar1 = FUN_7ff674132ab0(*param_2,&DAT_7ff674179784,local_res10,(undefined8 *)(param_1 + 8),
                           (undefined8 *)(param_1 + 0x10),(undefined8 *)(param_1 + 0x18));
  if (sVar1 != 0) {
    FUN_7ff674131d20(1,L"JobContext.cpp",0xda9,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X"
                     ,L"job context",L"FinishGuildUniformJob::Initialize",
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18));
  }
  else {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xda6,L"[%s], %s; failed to decompose packet",
                     L"job context",L"FinishGuildUniformJob::Initialize");
  }
  return sVar1 != 0;
}



// ===== sub_7C270  FinishGuildUniformJob__ReplySuccess  size=276 =====

void FinishGuildUniformJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xdb1,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"FinishGuildUniformJob::ReplySuccess",0);
    FUN_7ff674131110(L"JobContext.cpp",0xdb1,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"FinishGuildUniformJob::ReplySuccess",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,&DAT_7ff674179784,0xba,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18));
  FUN_7ff674131d20(3,L"JobContext.cpp",0xdb6,
                   L"[%s], %s; sent finish guild uniform success ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X"
                   ,L"job context",L"FinishGuildUniformJob::ReplySuccess",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18));
  return;
}



// ===== sub_7C390  FinishGuildUniformJob__ReplyFailure  size=296 =====

void FinishGuildUniformJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xdbc,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"FinishGuildUniformJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0xdbc,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"FinishGuildUniformJob::ReplyFailure",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hqqqE",0xbb,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),(int)*param_3);
  FUN_7ff674131d20(3,L"JobContext.cpp",0xdc1,
                   L"[%s], %s; sent finish guild uniform failure ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, failReason:%d"
                   ,L"job context",L"FinishGuildUniformJob::ReplyFailure",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),(int)*param_3);
  return;
}



// ===== sub_7C4C0  FinishGuildUniformJob__verifyParameter  size=125 =====

undefined8 FinishGuildUniformJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if ((*(longlong *)(param_1 + 0x10) < 1) || (*(longlong *)(param_1 + 0x18) < 1)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xdc8,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X"
                     ,L"job context",L"FinishGuildUniformJob::verifyParameter",
                     *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18));
    *param_2 = 0x8a;
    return 0;
  }
  return 1;
}



// ===== sub_7C540  FinishGuildUniformJob__handleJob  size=233 =====

undefined8 FinishGuildUniformJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar2;
  
  uVar2 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  local_res18[0] = 0;
  cVar1 = CacheDB__FinishGuildUniform(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xdd4,
                     L"[%s], %s; failed to finish guild uniform, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X"
                     ,L"job context",L"FinishGuildUniformJob::handleJob",
                     CONCAT44(uVar2,local_res18[0]),*(undefined8 *)(param_1 + 8),
                     *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18));
    *param_2 = 3;
    return 0;
  }
  FUN_7ff674131d20(1,L"JobContext.cpp",0xdd9,
                   L"[%s], %s; succeeded to finish guild uniform, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X"
                   ,L"job context",L"FinishGuildUniformJob::handleJob",*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18));
  return 1;
}



// ===== sub_7C630  RegisterGuildUniformJob__Initialize  size=355 =====

bool RegisterGuildUniformJob__Initialize(longlong param_1,longlong *param_2)

{
  short sVar1;
  undefined2 local_res10 [4];
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xdee,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"RegisterGuildUniformJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0xdee,L"== CRASH == [%s], %s; invalid parameter, packet:0x%p"
                     ,L"job context",L"RegisterGuildUniformJob::Initialize",*param_2);
    return false;
  }
  local_res10[0] = 0;
  sVar1 = FUN_7ff674132ab0(*param_2,"hqqqh",local_res10,(undefined8 *)(param_1 + 8),
                           (undefined8 *)(param_1 + 0x10),(undefined8 *)(param_1 + 0x18),
                           (short *)(param_1 + 0x20));
  if (sVar1 != 0) {
    FUN_7ff674131d20(1,L"JobContext.cpp",0xdfb,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, defaultRegistrationQuota:%d"
                     ,L"job context",L"RegisterGuildUniformJob::Initialize",
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),(int)*(short *)(param_1 + 0x20));
  }
  else {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xdf8,L"[%s], %s; failed to decompose packet",
                     L"job context",L"RegisterGuildUniformJob::Initialize");
  }
  return sVar1 != 0;
}



// ===== sub_7C7A0  RegisterGuildUniformJob__ReplySuccess  size=286 =====

void RegisterGuildUniformJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xe03,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"RegisterGuildUniformJob::ReplySuccess",0);
    FUN_7ff674131110(L"JobContext.cpp",0xe03,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"RegisterGuildUniformJob::ReplySuccess",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,&DAT_7ff674179784,0xbd,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18));
  FUN_7ff674131d20(3,L"JobContext.cpp",0xe08,
                   L"[%s], %s; sent register guild uniform success ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, defaultRegistrationQuota:%d"
                   ,L"job context",L"RegisterGuildUniformJob::ReplySuccess",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),(int)*(short *)(param_1 + 0x20));
  return;
}



// ===== sub_7C8C0  RegisterGuildUniformJob__ReplyFailure  size=304 =====

void RegisterGuildUniformJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xe0e,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"RegisterGuildUniformJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0xe0e,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"RegisterGuildUniformJob::ReplyFailure",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hqqqE",0xbe,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),(int)*param_3);
  FUN_7ff674131d20(3,L"JobContext.cpp",0xe13,
                   L"[%s], %s; sent register guild uniform failure ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, defaultRegistrationQuota:%d, failReason:%d"
                   ,L"job context",L"RegisterGuildUniformJob::ReplyFailure",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),(int)*(short *)(param_1 + 0x20),(int)*param_3);
  return;
}



// ===== sub_7C9F0  RegisterGuildUniformJob__verifyParameter  size=140 =====

undefined8 RegisterGuildUniformJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (((*(longlong *)(param_1 + 0x10) < 1) || (*(longlong *)(param_1 + 0x18) < 1)) ||
     (*(short *)(param_1 + 0x20) < 1)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xe1b,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, defaultRegistrationQuota:%d"
                     ,L"job context",L"RegisterGuildUniformJob::verifyParameter",
                     *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),(int)*(short *)(param_1 + 0x20));
    *param_2 = 0x8b;
    return 0;
  }
  return 1;
}



// ===== sub_7CA80  RegisterGuildUniformJob__handleJob  size=265 =====

undefined8 RegisterGuildUniformJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined2 uVar2;
  int local_res18 [4];
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar3;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar4;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  local_res18[0] = 0;
  cVar1 = CacheDB__RegisterGuildUniform(local_res18,param_1);
  if (cVar1 != '\0') {
    FUN_7ff674131d20(1,L"JobContext.cpp",0xe33,
                     L"[%s], %s; succeeded to register guild uniform, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, defaultRegistrationQuota:%d"
                     ,L"job context",L"RegisterGuildUniformJob::handleJob",
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),CONCAT44(uVar4,(int)*(short *)(param_1 + 0x20))
                    );
    return 1;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",0xe27,
                   L"[%s], %s; failed to register guild uniform, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, defaultRegistrationQuota:%d"
                   ,L"job context",L"RegisterGuildUniformJob::handleJob",
                   CONCAT44(uVar3,local_res18[0]),*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                   (int)*(short *)(param_1 + 0x20));
  uVar2 = 3;
  if (local_res18[0] == 2) {
    uVar2 = 0x8c;
  }
  *param_2 = uVar2;
  return 0;
}



// ===== sub_7CB90  PutOnGuildUniformJob__Initialize  size=354 =====

bool PutOnGuildUniformJob__Initialize(longlong param_1,longlong *param_2)

{
  short sVar1;
  undefined2 local_res10 [4];
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xe49,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"PutOnGuildUniformJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0xe49,L"== CRASH == [%s], %s; invalid parameter, packet:0x%p"
                     ,L"job context",L"PutOnGuildUniformJob::Initialize",*param_2);
    return false;
  }
  local_res10[0] = 0;
  sVar1 = FUN_7ff674132ab0(*param_2,"hqqqi",local_res10,(undefined8 *)(param_1 + 8),
                           (undefined8 *)(param_1 + 0x10),(undefined8 *)(param_1 + 0x18),
                           (undefined4 *)(param_1 + 0x20));
  if (sVar1 != 0) {
    FUN_7ff674131d20(1,L"JobContext.cpp",0xe56,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, uniformUpdateLimitDuration:%d"
                     ,L"job context",L"PutOnGuildUniformJob::Initialize",
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x20));
  }
  else {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xe53,L"[%s], %s; failed to decompose packet",
                     L"job context",L"PutOnGuildUniformJob::Initialize");
  }
  return sVar1 != 0;
}



// ===== sub_7CD00  PutOnGuildUniformJob__ReplySuccess  size=301 =====

void PutOnGuildUniformJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xe5e,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"PutOnGuildUniformJob::ReplySuccess",0);
    FUN_7ff674131110(L"JobContext.cpp",0xe5e,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"PutOnGuildUniformJob::ReplySuccess",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hqqqq",0xc0,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                   *(undefined8 *)(param_1 + 0x28));
  FUN_7ff674131d20(3,L"JobContext.cpp",0xe63,
                   L"[%s], %s; sent put on guild uniform success ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, uniformUpdateLimitDuration:%d, newUniformUpdateLimitTime:%I64d"
                   ,L"job context",L"PutOnGuildUniformJob::ReplySuccess",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x20),
                   *(undefined8 *)(param_1 + 0x28));
  return;
}



// ===== sub_7CE30  PutOnGuildUniformJob__ReplyFailure  size=303 =====

void PutOnGuildUniformJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xe69,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"PutOnGuildUniformJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0xe69,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"PutOnGuildUniformJob::ReplyFailure",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hqqqE",0xc1,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),(int)*param_3);
  FUN_7ff674131d20(3,L"JobContext.cpp",0xe6e,
                   L"[%s], %s; sent put on guild uniform failure ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, uniformUpdateLimitDuration:%d, failReason:%d"
                   ,L"job context",L"PutOnGuildUniformJob::ReplyFailure",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x20),(int)*param_3);
  return;
}



// ===== sub_7CF60  PutOnGuildUniformJob__verifyParameter  size=138 =====

undefined8 PutOnGuildUniformJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (((*(longlong *)(param_1 + 0x10) < 1) || (*(longlong *)(param_1 + 0x18) < 1)) ||
     (*(int *)(param_1 + 0x20) < 1)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xe76,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, uniformUpdateLimitDuration:%d"
                     ,L"job context",L"PutOnGuildUniformJob::verifyParameter",
                     *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x20));
    *param_2 = 0x8d;
    return 0;
  }
  return 1;
}



// ===== sub_7CFF0  PutOnGuildUniformJob__handleJob  size=276 =====

undefined8 PutOnGuildUniformJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined2 uVar2;
  int local_res18 [4];
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar3;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar4;
  undefined8 in_stack_ffffffffffffffe8;
  undefined4 uVar5;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffe8 >> 0x20);
  local_res18[0] = 0;
  cVar1 = CacheDB__PutOnGuildUniform(local_res18,param_1);
  if (cVar1 != '\0') {
    FUN_7ff674131d20(1,L"JobContext.cpp",0xe8e,
                     L"[%s], %s; succeeded to put on guild uniform, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, uniformUpdateLimitDuration:%d, newUniformUpdateLimitTime:%I64d"
                     ,L"job context",L"PutOnGuildUniformJob::handleJob",*(undefined8 *)(param_1 + 8)
                     ,*(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                     CONCAT44(uVar4,*(undefined4 *)(param_1 + 0x20)),*(undefined8 *)(param_1 + 0x28)
                    );
    return 1;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",0xe82,
                   L"[%s], %s; failed to put on guild uniform, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, uniformUpdateLimitDuration:%d"
                   ,L"job context",L"PutOnGuildUniformJob::handleJob",CONCAT44(uVar3,local_res18[0])
                   ,*(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),CONCAT44(uVar5,*(undefined4 *)(param_1 + 0x20)));
  uVar2 = 3;
  if (local_res18[0] == 2) {
    uVar2 = 0x8e;
  }
  *param_2 = uVar2;
  return 0;
}



// ===== sub_7D110  RegisterGuildUniformWithDeletionJob__Initialize  size=400 =====

bool RegisterGuildUniformWithDeletionJob__Initialize(longlong param_1,longlong *param_2)

{
  short sVar1;
  undefined2 local_res10 [4];
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xea5,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"RegisterGuildUniformWithDeletionJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0xea5,L"== CRASH == [%s], %s; invalid parameter, packet:0x%p"
                     ,L"job context",L"RegisterGuildUniformWithDeletionJob::Initialize",*param_2);
    return false;
  }
  local_res10[0] = 0;
  sVar1 = FUN_7ff674132ab0(*param_2,"hqqqqi",local_res10,(undefined8 *)(param_1 + 8),
                           (undefined8 *)(param_1 + 0x10),(undefined8 *)(param_1 + 0x18),
                           (undefined8 *)(param_1 + 0x20),(undefined4 *)(param_1 + 0x28));
  if (sVar1 != 0) {
    FUN_7ff674131d20(1,L"JobContext.cpp",0xeb3,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, deletionUniformId:0x%I64X, registrationUniformId:0x%I64X, uniformUpdateLimitDuration:%d"
                     ,L"job context",L"RegisterGuildUniformWithDeletionJob::Initialize",
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                     *(undefined4 *)(param_1 + 0x28));
  }
  else {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xeb0,L"[%s], %s; failed to decompose packet",
                     L"job context",L"RegisterGuildUniformWithDeletionJob::Initialize");
  }
  return sVar1 != 0;
}



// ===== sub_7D2A0  RegisterGuildUniformWithDeletionJob__ReplySuccess  size=319 =====

void RegisterGuildUniformWithDeletionJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xebb,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"RegisterGuildUniformWithDeletionJob::ReplySuccess",0);
    FUN_7ff674131110(L"JobContext.cpp",0xebb,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"RegisterGuildUniformWithDeletionJob::ReplySuccess",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hqqqqq",0xc3,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                   *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x30));
  FUN_7ff674131d20(3,L"JobContext.cpp",0xec0,
                   L"[%s], %s; sent register guild uniform with deletion success ack, gameTid:0x%I64X, guildId:0x%I64X, deletionUniformId:0x%I64X, registrationUniformId:0x%I64X, uniformUpdateLimitDuration:%d, newUniformUpdateLimitTime:%I64d"
                   ,L"job context",L"RegisterGuildUniformWithDeletionJob::ReplySuccess",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                   *(undefined4 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x30));
  return;
}



// ===== sub_7D3E0  RegisterGuildUniformWithDeletionJob__ReplyFailure  size=321 =====

void RegisterGuildUniformWithDeletionJob__ReplyFailure
               (longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xec6,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"RegisterGuildUniformWithDeletionJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0xec6,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"RegisterGuildUniformWithDeletionJob::ReplyFailure",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hqqqqE",0xc4,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                   *(undefined8 *)(param_1 + 0x20),(int)*param_3);
  FUN_7ff674131d20(3,L"JobContext.cpp",0xecb,
                   L"[%s], %s; sent register guild uniform with deletion failure ack, gameTid:0x%I64X, guildId:0x%I64X, deletionUniformId:0x%I64X, registrationUniformId:0x%I64X, uniformUpdateLimitDuration:%d, failReason:%d"
                   ,L"job context",L"RegisterGuildUniformWithDeletionJob::ReplyFailure",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                   *(undefined4 *)(param_1 + 0x28),(int)*param_3);
  return;
}



// ===== sub_7D530  RegisterGuildUniformWithDeletionJob__verifyParameter  size=154 =====

undefined8
RegisterGuildUniformWithDeletionJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if ((((*(longlong *)(param_1 + 0x10) < 1) || (*(longlong *)(param_1 + 0x18) < 1)) ||
      (*(longlong *)(param_1 + 0x20) < 1)) || (*(int *)(param_1 + 0x28) < 1)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xed4,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, deletionUniformId:0x%I64X, registrationUniformId:0x%I64X, uniformUpdateLimitDuration:%d"
                     ,L"job context",L"RegisterGuildUniformWithDeletionJob::verifyParameter",
                     *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                     *(undefined4 *)(param_1 + 0x28));
    *param_2 = 0x8f;
    return 0;
  }
  return 1;
}



// ===== sub_7D5D0  RegisterGuildUniformWithDeletionJob__handleJob  size=298 =====

undefined8 RegisterGuildUniformWithDeletionJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined2 uVar2;
  int local_res18 [4];
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar3;
  undefined8 in_stack_ffffffffffffffe8;
  undefined4 uVar4;
  undefined8 in_stack_fffffffffffffff0;
  undefined4 uVar5;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffe8 >> 0x20);
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_fffffffffffffff0 >> 0x20);
  local_res18[0] = 0;
  cVar1 = CacheDB__RegisterGuildUniformWithDeletion(local_res18,param_1);
  if (cVar1 != '\0') {
    FUN_7ff674131d20(1,L"JobContext.cpp",0xeec,
                     L"[%s], %s; succeeded to register guild uniform with deletion, gameTid:0x%I64X, guildId:0x%I64X, deletionUniformId:0x%I64X, registrationUniformId:0x%I64X, uniformUpdateLimitDuration:%d, newUniformUpdateLimitTime:%I64d"
                     ,L"job context",L"RegisterGuildUniformWithDeletionJob::handleJob",
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar4,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30)
                    );
    return 1;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",0xee0,
                   L"[%s], %s; failed to register guild uniform with deletion, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, deletionUniformId:0x%I64X, registrationUniformId:0x%I64X, uniformUpdateLimitDuration:%d"
                   ,L"job context",L"RegisterGuildUniformWithDeletionJob::handleJob",
                   CONCAT44(uVar3,local_res18[0]),*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                   *(undefined8 *)(param_1 + 0x20),CONCAT44(uVar5,*(undefined4 *)(param_1 + 0x28)));
  uVar2 = 3;
  if (local_res18[0] == 2) {
    uVar2 = 0x90;
  }
  *param_2 = uVar2;
  return 0;
}



// ===== sub_7D700  RetrieveClosetItemInfoForTakingJob__verifyParameter  size=135 =====

undefined8 RetrieveClosetItemInfoForTakingJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if ((*(longlong *)(param_1 + 0x10) < 1) || (*(short *)(param_1 + 0x18) < 1)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xf08,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, closetGroupId:%d, targetBagPos:%d"
                     ,L"job context",L"RetrieveClosetItemInfoForTakingJob::verifyParameter",
                     *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                     (int)*(short *)(param_1 + 0x18),(int)*(short *)(param_1 + 0x1a));
    *param_2 = 0x9b;
    return 0;
  }
  return 1;
}



// ===== sub_7D790  RetrieveClosetItemInfoForTakingJob__handleJob  size=306 =====

undefined8 RetrieveClosetItemInfoForTakingJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar2;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar3;
  undefined8 in_stack_ffffffffffffffe8;
  undefined4 uVar4;
  
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  uVar2 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffe8 >> 0x20);
  local_res18[0] = 0;
  cVar1 = CacheDB__RetrieveClosetItemInfoForTaking(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xf14,
                     L"[%s], %s; failed to retrieve closet item info for taking, dbRetValue:%d, gameTid:0x%I64X, pcId:0x%I64X, closetGroupId:%d, targetBagPos:%d"
                     ,L"job context",L"RetrieveClosetItemInfoForTakingJob::handleJob",
                     CONCAT44(uVar2,local_res18[0]),*(undefined8 *)(param_1 + 8),
                     *(undefined8 *)(param_1 + 0x10),(int)*(short *)(param_1 + 0x18),
                     CONCAT44(uVar4,(int)*(short *)(param_1 + 0x1a)));
    *param_2 = 3;
    return 0;
  }
  if (*(char *)(param_1 + 0x48) == '\0') {
    *param_2 = 0x9c;
    return 0;
  }
  FUN_7ff674131d20(1,L"JobContext.cpp",0xf1e,
                   L"[%s], %s; succeeded to retrieve closet item info for taking, gameTid:0x%I64X, pcId:0x%I64X, closetGroupId:%d, targetBagPos:%d, itemInstanceId:0x%I64X, itemDataId:%d"
                   ,L"job context",L"RetrieveClosetItemInfoForTakingJob::handleJob",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   CONCAT44(uVar3,(int)*(short *)(param_1 + 0x18)),(int)*(short *)(param_1 + 0x1a),
                   *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28));
  return 1;
}



// ===== sub_7D8D0  UpdateMileageDepositStateToTheDepositSuccessJob__Initialize  size=329 =====

undefined8
UpdateMileageDepositStateToTheDepositSuccessJob__Initialize(longlong param_1,longlong *param_2)

{
  short sVar1;
  undefined2 local_res10 [4];
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xf32,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"UpdateMileageDepositStateToTheDepositSuccessJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0xf32,L"== CRASH == [%s], %s; invalid parameter, packet:0x%p"
                     ,L"job context",L"UpdateMileageDepositStateToTheDepositSuccessJob::Initialize",
                     *param_2);
    return 0;
  }
  local_res10[0] = 0;
  sVar1 = FUN_7ff674132ab0(*param_2,&DAT_7ff674179fdc,local_res10,(undefined8 *)(param_1 + 8),
                           (undefined8 *)(param_1 + 0x10));
  if (sVar1 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xf39,L"[%s], %s; failed to decompose packet",
                     L"job context",L"UpdateMileageDepositStateToTheDepositSuccessJob::Initialize");
    return 0;
  }
  FUN_7ff674131d20(1,L"JobContext.cpp",0xf3e,
                   L"[%s], %s; decomposed packet, mileageDepositId:%I64u, depositSuccessNo:%I64u",
                   L"job context",L"UpdateMileageDepositStateToTheDepositSuccessJob::Initialize",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10));
  return 1;
}



// ===== sub_7DA20  UpdateMileageDepositStateToTheDepositSuccessJob__verifyParameter  size=99 =====

undefined8 UpdateMileageDepositStateToTheDepositSuccessJob__verifyParameter(longlong param_1)

{
  if ((*(longlong *)(param_1 + 8) == 0) || (*(longlong *)(param_1 + 0x10) == 0)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xf48,
                     L"[%s], %s; invalid parameter, mileageDepositId:%I64u, depositSuccessNo:%I64u",
                     L"job context",
                     L"UpdateMileageDepositStateToTheDepositSuccessJob::verifyParameter",
                     *(longlong *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10));
    return 0;
  }
  return 1;
}



// ===== sub_7DA90  UpdateMileageDepositStateToTheDepositSuccessJob__handleJob  size=215 =====

undefined8
UpdateMileageDepositStateToTheDepositSuccessJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar2;
  
  uVar2 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  local_res18[0] = 0;
  cVar1 = CacheDB__UpdateMileageDepositStateToTheDepositSuccess(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xf54,
                     L"[%s], %s; failed to update mileage deposit state to the deposit success, dbRetValue:%d, mileageDepositId:%I64u, depositSuccessNo:%I64u"
                     ,L"job context",L"UpdateMileageDepositStateToTheDepositSuccessJob::handleJob",
                     CONCAT44(uVar2,local_res18[0]),*(undefined8 *)(param_1 + 8),
                     *(undefined8 *)(param_1 + 0x10));
    *param_2 = 3;
    return 0;
  }
  FUN_7ff674131d20(1,L"JobContext.cpp",0xf5b,
                   L"[%s], %s; succeeded to update mileage deposit state to the deposit success, mileageDepositId:%I64u, depositSuccessNo:%I64u"
                   ,L"job context",L"UpdateMileageDepositStateToTheDepositSuccessJob::handleJob",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10));
  return 1;
}



// ===== sub_7DB70  UpdateMileageDepositStateToTheDepositFailJob__Initialize  size=327 =====

undefined8
UpdateMileageDepositStateToTheDepositFailJob__Initialize(longlong param_1,longlong *param_2)

{
  short sVar1;
  undefined2 local_res10 [4];
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xf6f,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"UpdateMileageDepositStateToTheDepositFailJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0xf6f,L"== CRASH == [%s], %s; invalid parameter, packet:0x%p"
                     ,L"job context",L"UpdateMileageDepositStateToTheDepositFailJob::Initialize",
                     *param_2);
    return 0;
  }
  local_res10[0] = 0;
  sVar1 = FUN_7ff674132ab0(*param_2,&DAT_7ff6741b2cf4,local_res10,(undefined8 *)(param_1 + 8),
                           (undefined4 *)(param_1 + 0x10));
  if (sVar1 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xf76,L"[%s], %s; failed to decompose packet",
                     L"job context",L"UpdateMileageDepositStateToTheDepositFailJob::Initialize");
    return 0;
  }
  FUN_7ff674131d20(1,L"JobContext.cpp",0xf7b,
                   L"[%s], %s; decomposed packet, mileageDepositId:%I64u, depositErrorNo:%d",
                   L"job context",L"UpdateMileageDepositStateToTheDepositFailJob::Initialize",
                   *(undefined8 *)(param_1 + 8),*(undefined4 *)(param_1 + 0x10));
  return 1;
}



// ===== sub_7DCC0  UpdateMileageDepositStateToTheDepositFailJob__verifyParameter  size=92 =====

undefined8 UpdateMileageDepositStateToTheDepositFailJob__verifyParameter(longlong param_1)

{
  if (*(longlong *)(param_1 + 8) == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xf85,
                     L"[%s], %s; invalid parameter, mileageDepositId:%I64u, depositErrorNo:%d",
                     L"job context",L"UpdateMileageDepositStateToTheDepositFailJob::verifyParameter"
                     ,0,*(undefined4 *)(param_1 + 0x10));
    return 0;
  }
  return 1;
}



// ===== sub_7DD20  UpdateMileageDepositStateToTheDepositFailJob__handleJob  size=212 =====

undefined8
UpdateMileageDepositStateToTheDepositFailJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar2;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar3;
  
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  uVar2 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  local_res18[0] = 0;
  cVar1 = CacheDB__UpdateMileageDepositStateToTheDepositFail(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xf91,
                     L"[%s], %s; failed to update mileage deposit state to the deposit fail, dbRetValue:%d, mileageDepositId:%I64u, depositErrorNo:%d"
                     ,L"job context",L"UpdateMileageDepositStateToTheDepositFailJob::handleJob",
                     CONCAT44(uVar2,local_res18[0]),*(undefined8 *)(param_1 + 8),
                     *(undefined4 *)(param_1 + 0x10));
    *param_2 = 3;
    return 0;
  }
  FUN_7ff674131d20(1,L"JobContext.cpp",0xf98,
                   L"[%s], %s; succeeded to update mileage deposit state to the deposit fail, mileageDepositId:%I64u, depositErrorNo:%d"
                   ,L"job context",L"UpdateMileageDepositStateToTheDepositFailJob::handleJob",
                   *(undefined8 *)(param_1 + 8),CONCAT44(uVar3,*(undefined4 *)(param_1 + 0x10)));
  return 1;
}



// ===== sub_7DED0  LoadCharacterMileageDepositRetryListJob__verifyParameter  size=102 =====

undefined8
LoadCharacterMileageDepositRetryListJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (*(longlong *)(param_1 + 8) == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xfc7,L"[%s], %s; invalid parameter, pcId:0x%I64X",
                     L"job context",L"LoadCharacterMileageDepositRetryListJob::verifyParameter",0);
    *param_2 = 0xb3;
    return 0;
  }
  return 1;
}



// ===== sub_7DF40  LoadCharacterMileageDepositRetryListJob__handleJob  size=145 =====

undefined8 LoadCharacterMileageDepositRetryListJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__LoadCharacterMileageDepositRetryList(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0xfd3,
                     L"[%s], %s; failed to load character mileage deposit retry list, dbRetValue:%d, pcId:%I64X"
                     ,L"job context",L"LoadCharacterMileageDepositRetryListJob::handleJob",
                     local_res18[0],*(undefined8 *)(param_1 + 8));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_7E2C0  LoadMileageDepositRetryListJob__handleJob  size=119 =====

undefined8 LoadMileageDepositRetryListJob__handleJob(undefined8 param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = FUN_7ff6740b8a90(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1024,
                     L"[%s], %s; failed to load mileage deposit retry list, dbRetValue:%d",
                     L"job context",L"LoadMileageDepositRetryListJob::handleJob",local_res18[0]);
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_7E410  LoadRaidDungeonListJob__handleJob  size=119 =====

undefined8 LoadRaidDungeonListJob__handleJob(undefined8 param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = FUN_7ff6740b96b0(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x106d,
                     L"[%s], %s; failed to load raid dungeon list, dbRetValue:%d",L"job context",
                     L"LoadRaidDungeonListJob::handleJob",local_res18[0]);
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_7E520  BindRaidDungeonJob__handleJob  size=119 =====

undefined8 BindRaidDungeonJob__handleJob(undefined8 param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__BindRaidDungeon(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x10a2,
                     L"[%s], %s; failed to load raid dungeon list, dbRetValue:%d",L"job context",
                     L"BindRaidDungeonJob::handleJob",local_res18[0]);
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_7E5A0  UpdateRaidDungeonJob__handleJob  size=119 =====

undefined8 UpdateRaidDungeonJob__handleJob(undefined8 param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__UpdateRaidDungeon(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x10c3,
                     L"[%s], %s; failed to load raid dungeon list, dbRetValue:%d",L"job context",
                     L"UpdateRaidDungeonJob::handleJob",local_res18[0]);
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_7E6F0  LoadSeasonContentsGuildRankingRewardListJob__Initialize  size=330 =====

undefined8
LoadSeasonContentsGuildRankingRewardListJob__Initialize(longlong param_1,longlong *param_2)

{
  short sVar1;
  undefined *local_28;
  char *local_20;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x10e6,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"LoadSeasonContentsGuildRankingRewardListJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0x10e6,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"LoadSeasonContentsGuildRankingRewardListJob::Initialize",*param_2);
    return 0;
  }
  local_20 = "hchhq";
  local_28 = &DAT_7ff67419e9f0;
  local_18 = 5;
  local_14 = 1;
  local_10 = 2;
  sVar1 = FUN_7ff674132b50(*param_2,&local_28,4,param_1 + 8,param_1 + 10,param_1 + 0xc,
                           param_1 + 0x18);
  if (sVar1 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x10f2,
                     L"[%s], %s; failed to decompose load season contents guild ranking reward list packet"
                     ,L"job context",L"LoadSeasonContentsGuildRankingRewardListJob::Initialize");
    return 0;
  }
  return 1;
}



// ===== sub_7E840  LoadSeasonContentsGuildRankingRewardListJob__ReplySuccess  size=1100 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void LoadSeasonContentsGuildRankingRewardListJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  undefined8 *puVar1;
  longlong lVar2;
  short sVar3;
  longlong *plVar4;
  undefined1 auStack_198 [32];
  wchar_t *local_178;
  wchar_t *local_170;
  wchar_t *local_168;
  int local_160;
  int local_158;
  int local_150;
  undefined8 local_148;
  undefined8 local_140;
  undefined8 local_138;
  undefined8 local_130;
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
  
  local_130 = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_198;
  if (*param_2 == 0) {
    local_168 = (wchar_t *)0x0;
    local_170 = L"LoadSeasonContentsGuildRankingRewardListJob::ReplySuccess";
    local_178 = L"job context";
    FUN_7ff674131d20(0,L"JobContext.cpp",0x10fc,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p");
    local_170 = (wchar_t *)*param_2;
    local_178 = L"LoadSeasonContentsGuildRankingRewardListJob::ReplySuccess";
    FUN_7ff674131110(L"JobContext.cpp",0x10fc,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context");
  }
  else {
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
    local_f8 = 99;
    FUN_7ff674096fd0(&local_e0,"hichhqCqi;",2);
    local_120 = &local_100;
    FUN_7ff674132240(&local_120,&local_e0);
    local_170 = *(wchar_t **)(param_1 + 0x40);
    local_178 = (wchar_t *)CONCAT44(local_178._4_4_,(int)*(short *)(param_1 + 0xc));
    sVar3 = FUN_7ff674097190(local_128,4,(int)*(char *)(param_1 + 8),(int)*(short *)(param_1 + 10));
    if (sVar3 == 0) {
      local_150 = (int)*(short *)(param_1 + 0xc);
      local_158 = (int)*(short *)(param_1 + 10);
      local_160 = (int)*(char *)(param_1 + 8);
      local_140 = *(undefined8 *)(param_1 + 0x18);
      local_148 = CONCAT44(local_148._4_4_,*(undefined4 *)(param_1 + 0x10));
      local_168 = 
      L"seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, searchCount:%d, startGuildId:0x%I64x"
      ;
      local_170 = L"LoadSeasonContentsGuildRankingRewardListJob::ReplySuccess";
      local_178 = L"job context";
      FUN_7ff674131d20(0,L"JobContext.cpp",0x1109,
                       L"== CRASH == [%s], %s; failed to compose load season contents guild ranking reward list ok packet(Step1), "
                      );
      local_158 = (int)*(short *)(param_1 + 0xc);
      local_160 = (int)*(short *)(param_1 + 10);
      local_148 = *(undefined8 *)(param_1 + 0x18);
      local_150 = *(undefined4 *)(param_1 + 0x10);
      local_168 = (wchar_t *)CONCAT44(local_168._4_4_,(int)*(char *)(param_1 + 8));
      local_170 = 
      L"seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, searchCount:%d, startGuildId:0x%I64x"
      ;
      local_178 = L"LoadSeasonContentsGuildRankingRewardListJob::ReplySuccess";
      FUN_7ff674131110(L"JobContext.cpp",0x1109,
                       L"== CRASH == [%s], %s; failed to compose load season contents guild ranking reward list ok packet(Step1), "
                       ,L"job context");
    }
    else {
      if ((local_118 == (short *)0x0) || ((ushort)(4000U - *local_118) < 2)) {
        FUN_7ff674132240(&local_120,&local_e0);
      }
      FUN_7ff67413a200(&local_e0,&local_120);
      for (plVar4 = *(longlong **)(param_1 + 0x20); plVar4 != *(longlong **)(param_1 + 0x28);
          plVar4 = plVar4 + 1) {
        puVar1 = (undefined8 *)*plVar4;
        if (puVar1 != (undefined8 *)0x0) {
          if ((local_118 == (short *)0x0) || ((ushort)(4000U - *local_118) < 0xc)) {
            FUN_7ff674132240(&local_120,&local_e0);
          }
          sVar3 = FUN_7ff674097190(local_128,2,*puVar1,*(undefined4 *)(puVar1 + 1));
          if (sVar3 == 0) {
            local_160 = *(int *)(puVar1 + 1);
            local_168 = (wchar_t *)*puVar1;
            local_170 = L"LoadSeasonContentsGuildRankingRewardListJob::ReplySuccess";
            local_178 = L"job context";
            FUN_7ff674131d20(0,L"JobContext.cpp",0x1115,
                             L"[%s], %s; failed to compose load season contents guild ranking reward list ok packet(Step2), guildId:0x%I64X, rewardDataId:0x%I64x"
                            );
            goto LAB_7ff6740fec5f;
          }
          if (local_40 < 0) {
            local_d0 = CONCAT44(aiStack_b0[aiStack_b0[3]] + 1,(undefined4)local_d0);
          }
          else {
            aiStack_88[(longlong)local_40 * 8] = aiStack_b0[aiStack_b0[3]] + 1;
          }
          *(short *)auStack_c8[aiStack_b0[3]] = *(short *)auStack_c8[aiStack_b0[3]] + 1;
        }
      }
      FUN_7ff67413a4d0(&local_e0);
      if (local_120 != (undefined **)0x0) {
        (**(code **)(*local_120 + 8))(local_120,local_118);
      }
      lVar2 = *param_2;
      FUN_7ff674143c80(local_110,*(undefined8 *)(lVar2 + 0x108),*(undefined8 *)(lVar2 + 0x120));
      local_138 = local_110;
      (*(code *)0x7ffddd12d780)(lVar2 + 0x18);
      FUN_7ff6741349a0(lVar2,&local_138);
      (*(code *)0x7ffddd12d880)(lVar2 + 0x18);
      local_158 = (int)*(short *)(param_1 + 0xc);
      local_160 = (int)*(short *)(param_1 + 10);
      local_140 = *(undefined8 *)(param_1 + 0x40);
      local_148 = *(undefined8 *)(param_1 + 0x18);
      local_150 = *(undefined4 *)(param_1 + 0x10);
      local_168 = (wchar_t *)CONCAT44(local_168._4_4_,(int)*(char *)(param_1 + 8));
      local_170 = L"LoadSeasonContentsGuildRankingRewardListJob::ReplySuccess";
      local_178 = L"job context";
      FUN_7ff674131d20(3,L"JobContext.cpp",0x111f,
                       L"[%s], %s; sent load season contents guild ranking reward list success ack, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, searchCount:%d, startGuildId:0x%I64x, nextStartGuildId:0x%I64x"
                      );
    }
LAB_7ff6740fec5f:
    FUN_7ff674132010(&local_120);
  }
  return;
}



// ===== sub_7EC90  LoadSeasonContentsGuildRankingRewardListJob__ReplyFailure  size=312 =====

void LoadSeasonContentsGuildRankingRewardListJob__ReplyFailure
               (longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1128,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"LoadSeasonContentsGuildRankingRewardListJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1128,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"LoadSeasonContentsGuildRankingRewardListJob::ReplyFailure",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hchhE",100,(int)*(char *)(param_1 + 8),(int)*(short *)(param_1 + 10),
                   (int)*(short *)(param_1 + 0xc),(int)*param_3);
  FUN_7ff674131d20(3,L"JobContext.cpp",0x112d,
                   L"[%s], %s; sent load season contents guild ranking reward list failure ack, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, searchCount:%d, startGuildId:0x%I64x, failReason:%d"
                   ,L"job context",L"LoadSeasonContentsGuildRankingRewardListJob::ReplyFailure",
                   (int)*(char *)(param_1 + 8),(int)*(short *)(param_1 + 10),
                   (int)*(short *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18),(int)*param_3);
  return;
}



// ===== sub_7EDD0  LoadSeasonContentsGuildRankingRewardListJob__verifyParameter  size=160 =====

ulonglong LoadSeasonContentsGuildRankingRewardListJob__verifyParameter
                    (longlong param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  
  if ((((*(char *)(param_1 + 8) < '\x01') || (*(short *)(param_1 + 10) < 1)) ||
      (*(short *)(param_1 + 0xc) < 1)) || (*(int *)(param_1 + 0x10) < 1)) {
    uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x1139,
                             L"[%s], %s; invalid parameter, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, searchCount:%d, startGuildId:0x%I64x"
                             ,L"job context",
                             L"LoadSeasonContentsGuildRankingRewardListJob::verifyParameter",
                             (int)*(char *)(param_1 + 8),(int)*(short *)(param_1 + 10),
                             (int)*(short *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10),
                             *(undefined8 *)(param_1 + 0x18));
    *param_2 = 4;
    return uVar1 & 0xffffffffffffff00;
  }
  return 1;
}



// ===== sub_7EE70  LoadSeasonContentsGuildRankingRewardListJob__handleJob  size=247 =====

undefined8
LoadSeasonContentsGuildRankingRewardListJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__LoadSeasonContentsGuildRankingRewardList(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1147,
                     L"[%s], %s; failed to load season contents guild ranking reward list, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, searchCount:%d, startGuildId:0x%I64x"
                     ,L"job context",L"LoadSeasonContentsGuildRankingRewardListJob::handleJob",
                     (int)*(char *)(param_1 + 8),(int)*(short *)(param_1 + 10),
                     (int)*(short *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18));
    *param_2 = 3;
    return 0;
  }
  FUN_7ff674131d20(1,L"JobContext.cpp",0x114c,
                   L"[%s], %s; succeeded to load season contents guild ranking reward list, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, searchCount:%d, startGuildId:0x%I64x"
                   ,L"job context",L"LoadSeasonContentsGuildRankingRewardListJob::handleJob",
                   (int)*(char *)(param_1 + 8),(int)*(short *)(param_1 + 10),
                   (int)*(short *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10),
                   *(undefined8 *)(param_1 + 0x18));
  return 1;
}



// ===== sub_7F190  LoadSeasonContentsGuildRankingLogListJob__Initialize  size=270 =====

undefined8 LoadSeasonContentsGuildRankingLogListJob__Initialize(longlong param_1,longlong *param_2)

{
  short sVar1;
  undefined2 local_res10 [4];
  
  local_res10[0] = 0;
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1180,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"LoadSeasonContentsGuildRankingLogListJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1180,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"LoadSeasonContentsGuildRankingLogListJob::Initialize",*param_2);
    return 0;
  }
  sVar1 = FUN_7ff674132ab0(*param_2,&DAT_7ff6741b435c,local_res10,param_1 + 8,param_1 + 0x10);
  if (sVar1 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1186,
                     L"[%s], %s; failed to decompose load season contents guild ranking log list packet"
                     ,L"job context",L"LoadSeasonContentsGuildRankingLogListJob::Initialize");
    return 0;
  }
  return 1;
}



// ===== sub_7F2A0  LoadSeasonContentsGuildRankingLogListJob__ReplySuccess  size=527 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void LoadSeasonContentsGuildRankingLogListJob__ReplySuccess(undefined8 param_1,longlong *param_2)

{
  char cVar1;
  undefined1 auStack_168 [32];
  wchar_t *local_148;
  wchar_t *local_140;
  undefined8 local_138;
  undefined2 local_128 [4];
  undefined8 local_120;
  undefined4 local_118 [2];
  undefined **local_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined *local_f0;
  undefined2 local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined *local_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined4 local_94;
  undefined4 local_30;
  ulonglong local_28;
  
  local_120 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_168;
  if (*param_2 == 0) {
    local_138 = 0;
    local_140 = L"LoadSeasonContentsGuildRankingLogListJob::ReplySuccess";
    local_148 = L"job context";
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1190,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p");
    local_140 = (wchar_t *)*param_2;
    local_148 = L"LoadSeasonContentsGuildRankingLogListJob::ReplySuccess";
    FUN_7ff674131110(L"JobContext.cpp",0x1190,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context");
  }
  else {
    local_108 = 0;
    local_110 = (undefined **)0x0;
    local_100 = 0;
    local_f8 = 0;
    local_f0 = &DAT_7ff6741df6a8;
    local_e0 = 0;
    local_d8 = 0;
    local_c8 = 0;
    local_c0 = 0;
    local_d0 = &DAT_7ff67419e9b0;
    local_94 = 0xffffffff;
    local_30 = 0xffffffff;
    local_118[0] = 0;
    local_e8 = 0x66;
    FUN_7ff674096fd0(&local_d0,"hiCqqchqsqqqhcqss;",2);
    local_110 = &local_f0;
    FUN_7ff674132240(&local_110,&local_d0);
    cVar1 = FUN_7ff6740ff040(param_1,local_118);
    if (cVar1 == '\0') {
      local_140 = L"LoadSeasonContentsGuildRankingLogListJob::ReplySuccess";
      local_148 = L"job context";
      FUN_7ff674131d20(0,L"JobContext.cpp",0x1199,
                       L"[%s], %s; failed to compose load season contents guild ranking log list");
      local_128[0] = 2;
      LoadSeasonContentsGuildRankingLogListJob__ReplyFailure(param_2,local_128);
    }
    else {
      if (local_110 != (undefined **)0x0) {
        (**(code **)(*local_110 + 8))(local_110,local_108);
      }
      FUN_7ff674134550(*param_2,&local_110);
      local_140 = L"LoadSeasonContentsGuildRankingLogListJob::ReplySuccess";
      local_148 = L"job context";
      FUN_7ff674131d20(3,L"JobContext.cpp",0x11a1,
                       L"[%s], %s; sent load season contents guild ranking log list success ack");
    }
    FUN_7ff674132010(&local_110);
  }
  return;
}



// ===== sub_7F4B0  LoadSeasonContentsGuildRankingLogListJob__ReplyFailure  size=240 =====

void LoadSeasonContentsGuildRankingLogListJob__ReplyFailure(longlong *param_1,short *param_2)

{
  undefined8 in_stack_ffffffffffffffe8;
  undefined4 uVar1;
  
  uVar1 = (undefined4)((ulonglong)in_stack_ffffffffffffffe8 >> 0x20);
  if (*param_1 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x11a9,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"LoadSeasonContentsGuildRankingLogListJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0x11a9,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"LoadSeasonContentsGuildRankingLogListJob::ReplyFailure",*param_1);
    return;
  }
  FUN_7ff674134520(*param_1,&DAT_7ff674192ed8,0x67,(int)*param_2);
  FUN_7ff674131d20(3,L"JobContext.cpp",0x11ae,
                   L"[%s], %s; sent load season contents guild ranking log list failure ack, failReason:%d"
                   ,L"job context",L"LoadSeasonContentsGuildRankingLogListJob::ReplyFailure",
                   CONCAT44(uVar1,(int)*param_2));
  return;
}



// ===== sub_7F5A0  LoadSeasonContentsGuildRankingLogListJob__verifyParameter  size=113 =====

ulonglong LoadSeasonContentsGuildRankingLogListJob__verifyParameter
                    (longlong param_1,undefined2 *param_2)

{
  short sVar1;
  ulonglong uVar2;
  
  sVar1 = *(short *)(param_1 + 8);
  if (sVar1 < 1) {
    uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0x11b7,
                             L"[%s], %s; invalid parameter, searchCount:%d, searchKey:0x%I64x",
                             L"job context",
                             L"LoadSeasonContentsGuildRankingLogListJob::verifyParameter",(int)sVar1
                             ,*(undefined8 *)(param_1 + 0x10));
    *param_2 = 4;
    return uVar2 & 0xffffffffffffff00;
  }
  return CONCAT71((uint7)(byte)((ushort)sVar1 >> 8),1);
}



// ===== sub_7F620  LoadSeasonContentsGuildRankingLogListJob__handleJob  size=119 =====

undefined8
LoadSeasonContentsGuildRankingLogListJob__handleJob(undefined8 param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__LoadSeasonContentsGuildRankingLogList(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x11c5,
                     L"[%s], %s; failed to load season contents guild ranking log list, dbRetValue:%d"
                     ,L"job context",L"LoadSeasonContentsGuildRankingLogListJob::handleJob",
                     local_res18[0]);
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_7F750  LoadUncompletedPropertyTransactionNotDoneCountListJob__verifyParameter  size=99 =====

ulonglong LoadUncompletedPropertyTransactionNotDoneCountListJob__verifyParameter(longlong param_1)

{
  ulonglong uVar1;
  
  if (*(longlong *)(param_1 + 0x20) == 0) {
    return 1;
  }
  uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x11e9,
                           L"[%s], %s; already loaded, pcId:0x%I64X, transactionType:%d, resultSetSize:%d"
                           ,L"job context",
                           L"LoadUncompletedPropertyTransactionNotDoneCountListJob::verifyParameter"
                           ,*(undefined8 *)(param_1 + 8),*(undefined4 *)(param_1 + 0x10),
                           *(longlong *)(param_1 + 0x20));
  return uVar1 & 0xffffffffffffff00;
}



// ===== sub_7F7C0  LoadUncompletedPropertyTransactionNotDoneCountListJob__handleJob  size=152 =====

undefined8
LoadUncompletedPropertyTransactionNotDoneCountListJob__handleJob
          (longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__LoadUncompletedPropertyTransactionNotDoneCountList(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x11f4,
                     L"[%s], %s; failed to load uncompleted property transaction not done count list, dbRetValue:%d, pcId:0x%I64X, transactionType:%d"
                     ,L"job context",
                     L"LoadUncompletedPropertyTransactionNotDoneCountListJob::handleJob",
                     local_res18[0],*(undefined8 *)(param_1 + 8),*(undefined4 *)(param_1 + 0x10));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_7F860  RepairUncompletedWeaponAppearanceChangeJob__verifyParameter  size=102 =====

undefined8
RepairUncompletedWeaponAppearanceChangeJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (*(longlong *)(param_1 + 8) == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x120e,L"[%s], %s; invalid parameter, pcId:0x%I64X",
                     L"job context",L"RepairUncompletedWeaponAppearanceChangeJob::verifyParameter",0
                    );
    *param_2 = 0xb9;
    return 0;
  }
  return 1;
}



// ===== sub_7F8D0  RepairUncompletedWeaponAppearanceChangeJob__handleJob  size=1414 =====

undefined8
RepairUncompletedWeaponAppearanceChangeJob__handleJob(longlong param_1,undefined2 *param_2)

{
  undefined8 *puVar1;
  int iVar2;
  ulonglong uVar3;
  char cVar4;
  longlong *plVar5;
  longlong *plVar6;
  undefined8 uVar7;
  int iVar8;
  int iVar9;
  undefined4 local_res8 [2];
  undefined2 *local_res10;
  wchar_t *in_stack_ffffffffffffff48;
  undefined8 in_stack_ffffffffffffff58;
  undefined4 uVar11;
  undefined8 uVar10;
  ulonglong in_stack_ffffffffffffff60;
  undefined4 uVar13;
  undefined8 uVar12;
  undefined8 in_stack_ffffffffffffff68;
  undefined4 uVar14;
  undefined8 in_stack_ffffffffffffff70;
  undefined4 uVar15;
  undefined8 in_stack_ffffffffffffff78;
  undefined4 uVar16;
  undefined *local_70;
  undefined8 local_68;
  undefined4 local_60;
  longlong *local_58;
  ulonglong local_50;
  
  iVar9 = 0;
  local_68 = *(undefined8 *)(param_1 + 8);
  local_70 = &DAT_7ff6741c3be8;
  local_60 = 0xf;
  local_50 = 0;
  local_res10 = param_2;
  local_58 = (longlong *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x18,
                        L"E:\\DailyBuild01\\CacheDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                        ,0x3c);
  *local_58 = (longlong)local_58;
  local_58[1] = (longlong)local_58;
  cVar4 = (**(code **)(local_70 + 8))(&local_70,param_2);
  if (cVar4 != '\0') {
    cVar4 = (**(code **)(local_70 + 0x10))(&local_70,param_2);
    uVar3 = local_50;
    uVar14 = (undefined4)((ulonglong)in_stack_ffffffffffffff68 >> 0x20);
    uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffff58 >> 0x20);
    uVar13 = (undefined4)(in_stack_ffffffffffffff60 >> 0x20);
    if (cVar4 != '\0') {
      iVar2 = (int)local_50;
      if ((int)local_50 == 0) {
        FUN_7ff674131d20(1,L"JobContext.cpp",0x1227,
                         L"[%s], %s; no uncompleted weapon appearance change to be repaired, pcId:0x%I64X, loadedCount:%d"
                         ,L"job context",L"RepairUncompletedWeaponAppearanceChangeJob::handleJob",
                         *(undefined8 *)(param_1 + 8),in_stack_ffffffffffffff60 & 0xffffffff00000000
                        );
        local_70 = &DAT_7ff6741c3be8;
        plVar6 = (longlong *)*local_58;
        plVar5 = local_58;
        if (plVar6 != local_58) {
          do {
            if (plVar6[2] != 0) {
              (**(code **)(*DAT_7ff67421fd50 + 0x38))
                        (DAT_7ff67421fd50,plVar6[2],L"JobContext.cpp",0x11e1);
              plVar5 = local_58;
            }
            plVar6 = (longlong *)*plVar6;
          } while (plVar6 != plVar5);
        }
        FUN_7ff67410a8c0(&local_58);
        return 1;
      }
      plVar6 = (longlong *)*local_58;
      iVar8 = iVar9;
      if (plVar6 != local_58) {
        do {
          uVar15 = (undefined4)((ulonglong)in_stack_ffffffffffffff70 >> 0x20);
          uVar16 = (undefined4)((ulonglong)in_stack_ffffffffffffff78 >> 0x20);
          uVar13 = (undefined4)(in_stack_ffffffffffffff60 >> 0x20);
          uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffff58 >> 0x20);
          uVar14 = (undefined4)((ulonglong)in_stack_ffffffffffffff68 >> 0x20);
          puVar1 = (undefined8 *)plVar6[2];
          iVar9 = iVar8;
          if (puVar1 != (undefined8 *)0x0) {
            local_res8[0] = 0;
            if (*(int *)(puVar1 + 1) < 1) {
              iVar9 = iVar8 + 1;
              cVar4 = CacheDB__EndPropertyTransaction
                                (local_res8,*(undefined8 *)(param_1 + 8),0xf,*puVar1,
                                 (ulonglong)in_stack_ffffffffffffff48 & 0xffffffffffffff00);
              if (cVar4 == '\0') {
                in_stack_ffffffffffffff78 = 0;
                in_stack_ffffffffffffff70 = *puVar1;
                in_stack_ffffffffffffff68 = CONCAT44(uVar14,0xf);
                in_stack_ffffffffffffff60 = *(ulonglong *)(param_1 + 8);
                in_stack_ffffffffffffff58 = CONCAT44(uVar11,local_res8[0]);
                in_stack_ffffffffffffff48 = L"job context";
                FUN_7ff674131d20(0,L"JobContext.cpp",0x124c,
                                 L"[%s], %s; failed to end property transaction, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, rollback:%d, notDoneCount:%d"
                                 ,L"job context",
                                 L"RepairUncompletedWeaponAppearanceChangeJob::handleJob",
                                 in_stack_ffffffffffffff58,in_stack_ffffffffffffff60,
                                 in_stack_ffffffffffffff68,in_stack_ffffffffffffff70,0,
                                 *(undefined4 *)(puVar1 + 1));
              }
              else {
                in_stack_ffffffffffffff78 = CONCAT44(uVar16,*(undefined4 *)(puVar1 + 1));
                in_stack_ffffffffffffff70 = 0;
                uVar7 = 0x1251;
LAB_7ff6740ffc0b:
                iVar9 = iVar8 + 1;
                in_stack_ffffffffffffff68 = *puVar1;
                in_stack_ffffffffffffff60 = CONCAT44(uVar13,0xf);
                in_stack_ffffffffffffff58 = *(undefined8 *)(param_1 + 8);
                in_stack_ffffffffffffff48 = L"job context";
                FUN_7ff674131d20(1,L"JobContext.cpp",uVar7,
                                 L"[%s], %s; succeeded to end property transaction, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, rollback:%d, notDoneCount:%d"
                                 ,L"job context",
                                 L"RepairUncompletedWeaponAppearanceChangeJob::handleJob",
                                 in_stack_ffffffffffffff58,in_stack_ffffffffffffff60,
                                 in_stack_ffffffffffffff68,in_stack_ffffffffffffff70,
                                 in_stack_ffffffffffffff78);
              }
            }
            else {
              cVar4 = CacheDB__UndoPropertyTransaction
                                (local_res8,*(undefined8 *)(param_1 + 8),*puVar1);
              if (cVar4 == '\0') {
                in_stack_ffffffffffffff78 = CONCAT44(uVar16,*(undefined4 *)(puVar1 + 1));
                in_stack_ffffffffffffff70 = *puVar1;
                in_stack_ffffffffffffff68 = CONCAT44(uVar14,0xf);
                in_stack_ffffffffffffff60 = *(ulonglong *)(param_1 + 8);
                in_stack_ffffffffffffff58 = CONCAT44(uVar11,local_res8[0]);
                in_stack_ffffffffffffff48 = L"job context";
                FUN_7ff674131d20(0,L"JobContext.cpp",0x1234,
                                 L"[%s], %s; failed to undo property transaction, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, notDoneCount:%d"
                                 ,L"job context",
                                 L"RepairUncompletedWeaponAppearanceChangeJob::handleJob",
                                 in_stack_ffffffffffffff58,in_stack_ffffffffffffff60,
                                 in_stack_ffffffffffffff68,in_stack_ffffffffffffff70,
                                 in_stack_ffffffffffffff78);
              }
              else {
                uVar7 = *puVar1;
                uVar12 = CONCAT44(uVar13,0xf);
                uVar10 = *(undefined8 *)(param_1 + 8);
                FUN_7ff674131d20(1,L"JobContext.cpp",0x1238,
                                 L"[%s], %s; succeeded to undo property transaction, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X"
                                 ,L"job context",
                                 L"RepairUncompletedWeaponAppearanceChangeJob::handleJob",uVar10,
                                 uVar12,uVar7);
                uVar13 = (undefined4)((ulonglong)uVar12 >> 0x20);
                uVar11 = (undefined4)((ulonglong)uVar10 >> 0x20);
                uVar14 = (undefined4)((ulonglong)uVar7 >> 0x20);
                iVar9 = iVar8 + 1;
                local_res8[0] = 0;
                cVar4 = CacheDB__EndPropertyTransaction
                                  (local_res8,*(undefined8 *)(param_1 + 8),0xf,*puVar1,1);
                if (cVar4 != '\0') {
                  in_stack_ffffffffffffff78 = CONCAT44(uVar16,*(undefined4 *)(puVar1 + 1));
                  in_stack_ffffffffffffff70 = CONCAT44(uVar15,1);
                  uVar7 = 0x1244;
                  goto LAB_7ff6740ffc0b;
                }
                in_stack_ffffffffffffff78 = CONCAT44(uVar16,1);
                in_stack_ffffffffffffff70 = *puVar1;
                in_stack_ffffffffffffff68 = CONCAT44(uVar14,0xf);
                in_stack_ffffffffffffff60 = *(ulonglong *)(param_1 + 8);
                in_stack_ffffffffffffff58 = CONCAT44(uVar11,local_res8[0]);
                in_stack_ffffffffffffff48 = L"job context";
                FUN_7ff674131d20(0,L"JobContext.cpp",0x123f,
                                 L"[%s], %s; failed to end property transaction, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, rollback:%d, notDoneCount:%d"
                                 ,L"job context",
                                 L"RepairUncompletedWeaponAppearanceChangeJob::handleJob",
                                 in_stack_ffffffffffffff58,in_stack_ffffffffffffff60,
                                 in_stack_ffffffffffffff68,in_stack_ffffffffffffff70,
                                 in_stack_ffffffffffffff78,*(undefined4 *)(puVar1 + 1));
              }
            }
          }
          uVar14 = (undefined4)((ulonglong)in_stack_ffffffffffffff68 >> 0x20);
          uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffff58 >> 0x20);
          uVar13 = (undefined4)(in_stack_ffffffffffffff60 >> 0x20);
          plVar6 = (longlong *)*plVar6;
          iVar8 = iVar9;
        } while (plVar6 != local_58);
        param_2 = local_res10;
      }
      if (iVar2 == iVar9) {
        FUN_7ff674131d20(3,L"JobContext.cpp",0x125b,
                         L"[%s], %s; all uncompleted weapon appearance change property transactions were repaired, pcId:0x%I64X, loadedCount:%d, repairedCount:%d"
                         ,L"job context",L"RepairUncompletedWeaponAppearanceChangeJob::handleJob",
                         *(undefined8 *)(param_1 + 8),CONCAT44(uVar13,iVar2),CONCAT44(uVar14,iVar9))
        ;
        local_70 = &DAT_7ff6741c3be8;
        plVar6 = (longlong *)*local_58;
        plVar5 = local_58;
        if (plVar6 != local_58) {
          do {
            if (plVar6[2] != 0) {
              (**(code **)(*DAT_7ff67421fd50 + 0x38))
                        (DAT_7ff67421fd50,plVar6[2],L"JobContext.cpp",0x11e1);
              plVar5 = local_58;
            }
            plVar6 = (longlong *)*plVar6;
          } while (plVar6 != plVar5);
        }
        FUN_7ff67410a8c0(&local_58);
        return 1;
      }
      FUN_7ff674131110(L"JobContext.cpp",0x1256,
                       L"[%s], %s; some uncompleted weapon appearance change property transactions were not repaired, pcId:0x%I64X, loadedCount:%d, repairedCount:%d"
                       ,L"job context",L"RepairUncompletedWeaponAppearanceChangeJob::handleJob",
                       *(undefined8 *)(param_1 + 8),CONCAT44(uVar11,iVar2),CONCAT44(uVar13,iVar9));
      FUN_7ff674131d20(0,L"JobContext.cpp",0x1256,
                       L"[%s], %s; some uncompleted weapon appearance change property transactions were not repaired, pcId:0x%I64X, loadedCount:%d, repairedCount:%d"
                       ,L"job context",L"RepairUncompletedWeaponAppearanceChangeJob::handleJob",
                       *(undefined8 *)(param_1 + 8),uVar3 & 0xffffffff,CONCAT44(uVar14,iVar9));
      *param_2 = 3;
      local_70 = &DAT_7ff6741c3be8;
      plVar6 = (longlong *)*local_58;
      plVar5 = local_58;
      if (plVar6 != local_58) {
        do {
          if (plVar6[2] != 0) {
            (**(code **)(*DAT_7ff67421fd50 + 0x38))
                      (DAT_7ff67421fd50,plVar6[2],L"JobContext.cpp",0x11e1);
            plVar5 = local_58;
          }
          plVar6 = (longlong *)*plVar6;
        } while (plVar6 != plVar5);
      }
      FUN_7ff67410a8c0(&local_58);
      return 0;
    }
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",0x121f,
                   L"[%s], %s; failed to load uncompleted weapon appearance change property transaction not done count list, pcId:0x%I64X"
                   ,L"job context",L"RepairUncompletedWeaponAppearanceChangeJob::handleJob",
                   *(undefined8 *)(param_1 + 8));
  local_70 = &DAT_7ff6741c3be8;
  plVar6 = (longlong *)*local_58;
  plVar5 = local_58;
  if (plVar6 != local_58) {
    do {
      if (plVar6[2] != 0) {
        (**(code **)(*DAT_7ff67421fd50 + 0x38))(DAT_7ff67421fd50,plVar6[2],L"JobContext.cpp",0x11e1)
        ;
        plVar5 = local_58;
      }
      plVar6 = (longlong *)*plVar6;
    } while (plVar6 != plVar5);
  }
  FUN_7ff67410a8c0(&local_58);
  return 0;
}



// ===== sub_7FF20  RetrieveSeasonContentsRankingRewardJob__Initialize  size=1071 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 RetrieveSeasonContentsRankingRewardJob__Initialize(longlong param_1,longlong *param_2)

{
  short *psVar1;
  short sVar2;
  ushort uVar3;
  longlong lVar4;
  int iVar5;
  undefined1 auStack_a8 [32];
  wchar_t *local_88;
  wchar_t *local_80;
  undefined8 local_78;
  int local_70;
  undefined4 local_68;
  undefined *local_58;
  char *local_50;
  undefined4 local_48;
  int local_44;
  uint local_40;
  short asStack_38 [4];
  int aiStack_30 [4];
  ulonglong local_20;
  
  local_20 = DAT_7ff674217020 ^ (ulonglong)auStack_a8;
  if (*param_2 == 0) {
    local_78 = 0;
    local_80 = L"RetrieveSeasonContentsRankingRewardJob::Initialize";
    local_88 = L"job context";
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1277,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p");
    local_80 = (wchar_t *)*param_2;
    local_88 = L"RetrieveSeasonContentsRankingRewardJob::Initialize";
    FUN_7ff674131110(L"JobContext.cpp",0x1277,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context");
  }
  else {
    local_50 = "hqCchh;";
    local_48 = 7;
    local_44 = 1;
    local_40 = 2;
    local_58 = &DAT_7ff67419ea30;
    aiStack_30[3] = -1;
    sVar2 = FUN_7ff674132b50(*param_2,&local_58,1,param_1 + 8);
    if (sVar2 == 0) {
      local_80 = L"RetrieveSeasonContentsRankingRewardJob::Initialize";
      local_88 = L"job context";
      FUN_7ff674131d20(0,L"JobContext.cpp",0x127d,L"[%s], %s; failed to decompose packet");
    }
    else {
      lVar4 = *param_2;
      if (lVar4 == 0) {
        FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
        FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
        FUN_7ff67413c000("source\\PacketUtil.cpp",0xf1,&DAT_7ff674178378);
      }
      psVar1 = *(short **)(lVar4 + 8);
      uVar3 = FUN_7ff67413a9a0(&local_58,(longlong)psVar1 + (ulonglong)local_40 + 2,
                               (ushort)(*psVar1 - 2) - local_40);
      *(ushort *)(param_1 + 0x10) = uVar3;
      if ((uVar3 < 0x8000) && ((short)uVar3 < 0x1f)) {
        lVar4 = (**(code **)(*DAT_7ff67421fd50 + 0x20))
                          (DAT_7ff67421fd50,(longlong)(short)uVar3 * 6,L"JobContext.cpp",0x1288);
        *(longlong *)(param_1 + 0x18) = lVar4;
        if (lVar4 != 0) {
          iVar5 = 0;
          if (0 < *(short *)(param_1 + 0x10)) {
            do {
              lVar4 = *(longlong *)(param_1 + 0x18) + (longlong)iVar5 * 6;
              local_88 = (wchar_t *)(lVar4 + 2);
              local_80 = (wchar_t *)(lVar4 + 4);
              sVar2 = FUN_7ff674132b50(*param_2,&local_58,3);
              if (sVar2 == 0) {
                local_78 = *(undefined8 *)(param_1 + 8);
                local_80 = L"RetrieveSeasonContentsRankingRewardJob::Initialize";
                local_88 = L"job context";
                FUN_7ff674131d20(0,L"JobContext.cpp",0x1291,
                                 L"[%s], %s; failed to decompose, pcId:0x%I64X");
                (**(code **)(*DAT_7ff67421fd50 + 0x38))
                          (DAT_7ff67421fd50,*(undefined8 *)(param_1 + 0x18),L"JobContext.cpp",0x1292
                          );
                *(undefined8 *)(param_1 + 0x18) = 0;
                return 0;
              }
              iVar5 = iVar5 + 1;
              local_44 = aiStack_30[aiStack_30[3]] + 1;
              sVar2 = *(short *)(param_1 + 0x10);
              asStack_38[aiStack_30[3]] = asStack_38[aiStack_30[3]] + -1;
            } while (iVar5 < sVar2);
          }
          if ((aiStack_30[3] < 0) || (local_50[aiStack_30[aiStack_30[3]]] != 'C')) {
            FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
            FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
            FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
          }
          (**(code **)(local_58 + 0x38))(&local_58);
          local_78 = *(undefined8 *)(param_1 + 8);
          aiStack_30[3] = aiStack_30[3] + -1;
          local_80 = L"RetrieveSeasonContentsRankingRewardJob::Initialize";
          local_88 = L"job context";
          FUN_7ff674131d20(1,L"JobContext.cpp",0x129b,L"[%s], %s; initialize ok, pcId:0x%I64X");
          return 1;
        }
        local_78 = *(undefined8 *)(param_1 + 8);
        local_80 = L"RetrieveSeasonContentsRankingRewardJob::Initialize";
        local_88 = L"job context";
        FUN_7ff674131d20(0,L"JobContext.cpp",0x128a,
                         L"[%s], %s; failed to alloc rewardkey, pcId:0x%I64X");
      }
      else {
        local_68 = 0x1e;
        local_70 = (int)(short)uVar3;
        local_78 = *(undefined8 *)(param_1 + 8);
        local_80 = L"RetrieveSeasonContentsRankingRewardJob::Initialize";
        local_88 = L"job context";
        FUN_7ff674131d20(0,L"JobContext.cpp",0x1284,
                         L"[%s], %s; invalid parameter, pcId:0x%I64X, baseParamCount:%d, maxParamCount:%d"
                        );
      }
    }
  }
  return 0;
}



// ===== sub_80350  RetrieveSeasonContentsRankingRewardJob__verifyParameter  size=134 =====

undefined8
RetrieveSeasonContentsRankingRewardJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (((*(longlong *)(param_1 + 8) == 0) || (*(short *)(param_1 + 0x10) == 0)) ||
     (*(longlong *)(param_1 + 0x18) == 0)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x12a5,
                     L"[%s], %s; invalid parameter, pcId:0x%I64X, rewardKeyCount:%d, rewardKey:%p",
                     L"job context",L"RetrieveSeasonContentsRankingRewardJob::verifyParameter",
                     *(longlong *)(param_1 + 8),(int)*(short *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18));
    *param_2 = 0xba;
    return 0;
  }
  return 1;
}



// ===== sub_803E0  RetrieveSeasonContentsRankingRewardJob__handleJob  size=145 =====

undefined8 RetrieveSeasonContentsRankingRewardJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__RetrieveSeasonContentsRankingReward(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x12b2,
                     L"[%s], %s; failed to retrieve season contents ranking reward job, dbRetValue:%d, pcId:0x%I64X"
                     ,L"job context",L"RetrieveSeasonContentsRankingRewardJob::handleJob",
                     local_res18[0],*(undefined8 *)(param_1 + 8));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_80480  RetrieveSeasonContentsRankingRewardJob__ReplySuccess  size=848 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void RetrieveSeasonContentsRankingRewardJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  short sVar2;
  longlong lVar3;
  short *psVar4;
  int iVar5;
  undefined1 auStack_158 [32];
  wchar_t *local_138;
  wchar_t *local_130;
  undefined8 local_128;
  undefined8 local_118;
  undefined2 *local_110;
  longlong local_108;
  longlong local_100;
  longlong local_f8 [2];
  undefined *local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined8 auStack_d0 [3];
  int aiStack_b8 [10];
  int aiStack_90 [18];
  int local_48;
  ulonglong local_38;
  
  local_f8[1] = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_158;
  if (*param_2 == 0) {
    local_128 = *(undefined8 *)(param_1 + 8);
    local_130 = L"RetrieveSeasonContentsRankingRewardJob::ReplySuccess";
    local_138 = L"job context";
    FUN_7ff674131d20(0,L"JobContext.cpp",0x12be,
                     L"== CRASH == [%s], %s; invalid session, pcId:0x%I64X");
    local_130 = *(wchar_t **)(param_1 + 8);
    local_138 = L"RetrieveSeasonContentsRankingRewardJob::ReplySuccess";
    FUN_7ff674131110(L"JobContext.cpp",0x12be,L"== CRASH == [%s], %s; invalid session, pcId:0x%I64X"
                     ,L"job context");
  }
  else {
    local_e8 = &DAT_7ff67417a430;
    local_e0 = 0;
    local_d8 = 0;
    FUN_7ff674096fd0(local_f8 + 2,"hqCchhq;",0);
    local_e8 = &DAT_7ff67419e9b0;
    aiStack_b8[3] = -1;
    local_48 = -1;
    local_110 = (undefined2 *)0x0;
    local_118 = 0;
    local_108 = 0;
    local_100 = 0;
    lVar3 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
    local_110 = (undefined2 *)(lVar3 + 0x20);
    *local_110 = 2;
    local_138 = *(wchar_t **)(param_1 + 8);
    local_108 = lVar3;
    local_100 = lVar3;
    sVar2 = FUN_7ff6741323c0(&local_118,local_f8 + 2,2,0x10b);
    if (sVar2 == 0) {
      local_128 = *(undefined8 *)(param_1 + 8);
      local_130 = L"RetrieveSeasonContentsRankingRewardJob::ReplySuccess";
      local_138 = L"job context";
      FUN_7ff674131d20(0,L"JobContext.cpp",0x12c8,L"[%s], %s; failed to compose, pcId:0x%I64X");
    }
    else {
      FUN_7ff67413a200(local_f8 + 2,&local_118);
      iVar5 = 0;
      if (0 < *(short *)(param_1 + 0x20)) {
        psVar4 = (short *)(param_1 + 0x2c);
        do {
          local_128 = *(undefined8 *)(psVar4 + 2);
          local_130 = (wchar_t *)CONCAT44(local_130._4_4_,(int)*psVar4);
          local_138 = (wchar_t *)CONCAT44(local_138._4_4_,(int)psVar4[-1]);
          sVar2 = FUN_7ff6741323c0(&local_118,local_f8 + 2,4,(int)(char)psVar4[-2]);
          if (sVar2 == 0) {
            local_128 = *(undefined8 *)(param_1 + 8);
            local_130 = L"RetrieveSeasonContentsRankingRewardJob::ReplySuccess";
            local_138 = L"job context";
            FUN_7ff674131d20(0,L"JobContext.cpp",0x12d0,
                             L"[%s], %s; failed to compose reward info, pcId:0x%I64X");
            goto LAB_7ff67410079e;
          }
          if (local_48 < 0) {
            local_d8 = CONCAT44(aiStack_b8[aiStack_b8[3]] + 1,(undefined4)local_d8);
          }
          else {
            aiStack_90[(longlong)local_48 * 8] = aiStack_b8[aiStack_b8[3]] + 1;
          }
          *(short *)auStack_d0[aiStack_b8[3]] = *(short *)auStack_d0[aiStack_b8[3]] + 1;
          iVar5 = iVar5 + 1;
          psVar4 = psVar4 + 8;
        } while (iVar5 < *(short *)(param_1 + 0x20));
      }
      FUN_7ff67413a4d0(local_f8 + 2);
      lVar1 = *param_2;
      FUN_7ff674143c80(lVar3,*(undefined8 *)(lVar1 + 0x108),*(undefined8 *)(lVar1 + 0x120));
      local_f8[0] = lVar3;
      (*(code *)0x7ffddd12d780)(lVar1 + 0x18);
      FUN_7ff6741349a0(lVar1,local_f8);
      (*(code *)0x7ffddd12d880)(lVar1 + 0x18);
      local_128 = *(undefined8 *)(param_1 + 8);
      local_130 = L"RetrieveSeasonContentsRankingRewardJob::ReplySuccess";
      local_138 = L"job context";
      FUN_7ff674131d20(1,L"JobContext.cpp",0x12db,L"[%s], %s; reply success, pcId:0x%I64X");
    }
LAB_7ff67410079e:
    FUN_7ff674132010(&local_118);
  }
  return;
}



// ===== sub_808A0  LoadIncompletionSeasonContentsRankingRewardJob__retryResultSet  size=339 =====

undefined8 LoadIncompletionSeasonContentsRankingRewardJob__retryResultSet(longlong param_1)

{
  undefined8 *puVar1;
  char cVar2;
  longlong lVar3;
  longlong *plVar4;
  undefined4 local_res10 [2];
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffc0;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar8;
  undefined8 uVar7;
  
  lVar3 = FUN_7ff67410cd80(0xe);
  if (lVar3 == 0) {
    return 0;
  }
  plVar4 = *(longlong **)(param_1 + 0x18);
  if (plVar4 != *(longlong **)(param_1 + 0x20)) {
    do {
      uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffc0 >> 0x20);
      uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
      uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
      puVar1 = (undefined8 *)*plVar4;
      if (puVar1 != (undefined8 *)0x0) {
        local_res10[0] = 0;
        cVar2 = CacheDB__RepairPropertyTransaction
                          (local_res10,lVar3,*(undefined8 *)(param_1 + 0x10),0x10,*puVar1);
        in_stack_ffffffffffffffc8 = *puVar1;
        if (cVar2 == '\0') {
          in_stack_ffffffffffffffc0 = *(undefined8 *)(param_1 + 0x10);
          uVar7 = CONCAT44(uVar8,0x10);
          in_stack_ffffffffffffffb8 = CONCAT44(uVar5,local_res10[0]);
          FUN_7ff674131d20(0,L"JobContext.cpp",0x130f,
                           L"[%s], %s; failed to repair property transaction, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X"
                           ,L"job context",
                           L"LoadIncompletionSeasonContentsRankingRewardJob::retryResultSet",
                           in_stack_ffffffffffffffb8,in_stack_ffffffffffffffc0,uVar7,
                           in_stack_ffffffffffffffc8);
          in_stack_ffffffffffffffc8 = uVar7;
        }
        else {
          in_stack_ffffffffffffffb8 = *(undefined8 *)(param_1 + 0x10);
          in_stack_ffffffffffffffc0 = CONCAT44(uVar6,0x10);
          FUN_7ff674131d20(1,L"JobContext.cpp",0x1312,
                           L"[%s], %s; repaired, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X"
                           ,L"job context",
                           L"LoadIncompletionSeasonContentsRankingRewardJob::retryResultSet",
                           in_stack_ffffffffffffffb8,in_stack_ffffffffffffffc0,
                           in_stack_ffffffffffffffc8);
        }
      }
      plVar4 = plVar4 + 1;
    } while (plVar4 != *(longlong **)(param_1 + 0x20));
  }
  return 1;
}



// ===== sub_80A00  LoadIncompletionSeasonContentsRankingRewardJob__verifyParameter  size=116 =====

undefined8
LoadIncompletionSeasonContentsRankingRewardJob__verifyParameter
          (longlong param_1,undefined2 *param_2)

{
  if ((*(longlong *)(param_1 + 8) == 0) || (*(longlong *)(param_1 + 0x10) == 0)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x131c,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X",L"job context",
                     L"LoadIncompletionSeasonContentsRankingRewardJob::verifyParameter",
                     *(longlong *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10));
    *param_2 = 0xbe;
    return 0;
  }
  return 1;
}



// ===== sub_80A80  LoadIncompletionSeasonContentsRankingRewardJob__handleJob  size=181 =====

undefined8
LoadIncompletionSeasonContentsRankingRewardJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined8 uVar2;
  wchar_t *pwVar3;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__LoadIncompletionSeasonContentsRankingReward(local_res18,param_1);
  if (cVar1 == '\0') {
    pwVar3 = 
    L"[%s], %s; failed to load incompletion season contents ranking reward, dbRetValue:%d, gameTid:0x%I64X, pcId:%I64X"
    ;
    uVar2 = 0x1328;
  }
  else {
    cVar1 = LoadIncompletionSeasonContentsRankingRewardJob__retryResultSet(param_1);
    if (cVar1 != '\0') {
      return 1;
    }
    pwVar3 = L"[%s], %s; failed to retry, dbRetValue:%d, gameTid:0x%I64X, pcId:%I64X";
    uVar2 = 0x132e;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",uVar2,pwVar3,L"job context",
                   L"LoadIncompletionSeasonContentsRankingRewardJob::handleJob",local_res18[0],
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10));
  *param_2 = 3;
  return 0;
}



// ===== sub_80C10  LoadSeasonContentsRankingLogJob__verifyParameter  size=184 =====

ulonglong LoadSeasonContentsRankingLogJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  
  if (*(longlong *)(param_1 + 8) == 0) {
    uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x1364,L"[%s], %s; invalid parameter, pcId:0x%I64X"
                             ,L"job context",L"LoadSeasonContentsRankingLogJob::verifyParameter",0);
    *param_2 = 0xbf;
    return uVar1 & 0xffffffffffffff00;
  }
  if (*(longlong *)(param_1 + 0x10) == *(longlong *)(param_1 + 0x18)) {
    return CONCAT71((int7)((ulonglong)*(longlong *)(param_1 + 0x18) >> 8),1);
  }
  uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x136b,L"[%s], %s; already loaded, pcId:0x%I64X",
                           L"job context",L"LoadSeasonContentsRankingLogJob::verifyParameter",
                           *(longlong *)(param_1 + 8));
  *param_2 = 1;
  return uVar1 & 0xffffffffffffff00;
}



// ===== sub_80CD0  LoadSeasonContentsRankingLogJob__handleJob  size=145 =====

undefined8 LoadSeasonContentsRankingLogJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = FUN_7ff6740bc3d0(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1377,
                     L"[%s], %s; failed to load season contents ranking log, dbRetValue:%d, pcId:0x%I64X"
                     ,L"job context",L"LoadSeasonContentsRankingLogJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_810C0  LoadSeasonContentsCombatRecordJob__verifyParameter  size=184 =====

ulonglong LoadSeasonContentsCombatRecordJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  
  if (*(longlong *)(param_1 + 8) == 0) {
    uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x13df,L"[%s], %s; invalid parameter, pcId:0x%I64X"
                             ,L"job context",L"LoadSeasonContentsCombatRecordJob::verifyParameter",0
                            );
    *param_2 = 0x16;
    return uVar1 & 0xffffffffffffff00;
  }
  if (*(longlong *)(param_1 + 0x10) == *(longlong *)(param_1 + 0x18)) {
    return CONCAT71((int7)((ulonglong)*(longlong *)(param_1 + 0x18) >> 8),1);
  }
  uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x13e6,L"[%s], %s; already loaded, pcId:0x%I64X",
                           L"job context",L"LoadSeasonContentsCombatRecordJob::verifyParameter",
                           *(longlong *)(param_1 + 8));
  *param_2 = 1;
  return uVar1 & 0xffffffffffffff00;
}



// ===== sub_81180  LoadSeasonContentsCombatRecordJob__handleJob  size=145 =====

undefined8 LoadSeasonContentsCombatRecordJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = FUN_7ff6740bda20(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x13f2,
                     L"[%s], %s; failed to load season contents combat record, dbRetValue:%d, pcId:0x%I64X"
                     ,L"job context",L"LoadSeasonContentsCombatRecordJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_812E0  UpdateSeasonContentsCombatRecordJob__Initialize  size=1015 =====

undefined8 UpdateSeasonContentsCombatRecordJob__Initialize(longlong param_1,longlong *param_2)

{
  short sVar1;
  undefined8 uVar2;
  char local_res10 [8];
  char local_res18 [8];
  char local_res20 [8];
  char local_68 [8];
  undefined *local_60;
  char *local_58;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1432,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"UpdateSeasonContentsCombatRecordJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1432,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"UpdateSeasonContentsCombatRecordJob::Initialize",*param_2);
    return 0;
  }
  local_58 = "hiiqqQchiiiiiiiiQchqsqqqhcqss";
  local_60 = &DAT_7ff67419e9f0;
  local_50 = 0x1d;
  local_4c = 1;
  local_48 = 2;
  local_res20[0] = -1;
  sVar1 = FUN_7ff674132b50(*param_2,&local_60,5,param_1 + 8,(undefined4 *)(param_1 + 0xc),
                           (undefined8 *)(param_1 + 0x10),(undefined8 *)(param_1 + 0x18),local_res20
                          );
  if (sVar1 == 0) {
    uVar2 = 0x143c;
  }
  else {
    local_res10[0] = '\0';
    local_res18[0] = '\0';
    sVar1 = FUN_7ff674132b50(*param_2,&local_60,10,local_res10,param_1 + 0x26,param_1 + 0x28,
                             param_1 + 0x2c,param_1 + 0x30,param_1 + 0x34,param_1 + 0x38,
                             param_1 + 0x3c,param_1 + 0x40,param_1 + 0x44);
    if (sVar1 == 0) {
      uVar2 = 0x1448;
    }
    else {
      *(short *)(param_1 + 0x24) = (short)local_res10[0];
      local_68[0] = -1;
      sVar1 = FUN_7ff674132b50(*param_2,&local_60,0xd,local_68,param_1 + 0x58,param_1 + 0x5a,
                               param_1 + 0x60,param_1 + 0x68,0x21,param_1 + 0xb0,param_1 + 0xb8,
                               param_1 + 0xc0,param_1 + 200,local_res18,param_1 + 0xd0,
                               param_1 + 0xd8,0x21,param_1 + 0x11a,0x191);
      if (sVar1 != 0) {
        *(short *)(param_1 + 0xca) = (short)local_res18[0];
        *(bool *)(param_1 + 0x20) = local_res20[0] == '\x01';
        *(bool *)(param_1 + 0x48) = local_68[0] == '\x01';
        FUN_7ff674131d20(1,L"JobContext.cpp",0x145f,
                         L"[%s], %s; decomposed packet, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, defaultRatingScore:%d, ratingScore:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
                         ,L"job context",L"UpdateSeasonContentsCombatRecordJob::Initialize",
                         *(undefined4 *)(param_1 + 8),*(undefined4 *)(param_1 + 0xc),
                         *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                         local_res20[0] == '\x01',(int)*(short *)(param_1 + 0x24),
                         (int)*(short *)(param_1 + 0x26),*(undefined4 *)(param_1 + 0x40),
                         *(undefined4 *)(param_1 + 0x44),local_68[0] == '\x01',
                         *(undefined8 *)(param_1 + 0xb0),*(undefined8 *)(param_1 + 0xb8),
                         *(undefined8 *)(param_1 + 0xc0));
        return 1;
      }
      uVar2 = 0x1456;
    }
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",uVar2,
                   L"[%s], %s; failed to decompose update season contents combat record packet",
                   L"job context",L"UpdateSeasonContentsCombatRecordJob::Initialize");
  return 0;
}



// ===== sub_816E0  UpdateSeasonContentsCombatRecordJob__ReplySuccess  size=395 =====

void UpdateSeasonContentsCombatRecordJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1467,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateSeasonContentsCombatRecordJob::ReplySuccess",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1467,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateSeasonContentsCombatRecordJob::ReplySuccess",*param_2);
  }
  else {
    FUN_7ff674134520(*param_2,"hiiqqq",0x118,*(undefined4 *)(param_1 + 8),
                     *(undefined4 *)(param_1 + 0xc),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x448),*(undefined8 *)(param_1 + 0x450));
    FUN_7ff674131d20(3,L"JobContext.cpp",0x146c,
                     L"[%s], %s; sent update season contents combat record success ack, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, defaultRatingScore:%d, ratingScore:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
                     ,L"job context",L"UpdateSeasonContentsCombatRecordJob::ReplySuccess",
                     *(undefined4 *)(param_1 + 8),*(undefined4 *)(param_1 + 0xc),
                     *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                     *(undefined1 *)(param_1 + 0x20),(int)*(short *)(param_1 + 0x24),
                     (int)*(short *)(param_1 + 0x26),*(undefined4 *)(param_1 + 0x40),
                     *(undefined4 *)(param_1 + 0x44),*(undefined1 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0xb0),*(undefined8 *)(param_1 + 0xb8),
                     *(undefined8 *)(param_1 + 0xc0));
  }
  return;
}



// ===== sub_81870  UpdateSeasonContentsCombatRecordJob__ReplyFailure  size=394 =====

void UpdateSeasonContentsCombatRecordJob__ReplyFailure
               (longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1472,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateSeasonContentsCombatRecordJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1472,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateSeasonContentsCombatRecordJob::ReplyFailure",*param_2);
  }
  else {
    FUN_7ff674134520(*param_2,"hiiqE",0x119,*(undefined4 *)(param_1 + 8),
                     *(undefined4 *)(param_1 + 0xc),*(undefined8 *)(param_1 + 0x10),(int)*param_3);
    FUN_7ff674131d20(3,L"JobContext.cpp",0x1477,
                     L"[%s], %s; sent update season contents combat record failure ack, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, defaultRatingScore:%d, ratingScore:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d, failReason:%d"
                     ,L"job context",L"UpdateSeasonContentsCombatRecordJob::ReplyFailure",
                     *(undefined4 *)(param_1 + 8),*(undefined4 *)(param_1 + 0xc),
                     *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                     *(undefined1 *)(param_1 + 0x20),(int)*(short *)(param_1 + 0x24),
                     (int)*(short *)(param_1 + 0x26),*(undefined4 *)(param_1 + 0x40),
                     *(undefined4 *)(param_1 + 0x44),*(undefined1 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0xb0),*(undefined8 *)(param_1 + 0xb8),
                     *(undefined8 *)(param_1 + 0xc0),(int)*param_3);
  }
  return;
}



// ===== sub_81A00  UpdateSeasonContentsCombatRecordJob__verifyParameter  size=518 =====

undefined8
UpdateSeasonContentsCombatRecordJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  short sVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  short sVar4;
  short sVar5;
  longlong lVar6;
  short *psVar7;
  undefined8 uVar8;
  int iVar9;
  longlong lVar10;
  longlong lVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  
  if (((((*(int *)(param_1 + 8) < 1) || (iVar9 = *(int *)(param_1 + 0xc), iVar9 < 0)) ||
       (lVar10 = *(longlong *)(param_1 + 0x10), lVar10 == 0)) ||
      ((lVar11 = *(longlong *)(param_1 + 0x18), lVar11 == 0 ||
       (sVar4 = *(short *)(param_1 + 0x24), sVar4 < 1)))) ||
     (sVar5 = *(short *)(param_1 + 0x26), sVar5 < 1)) {
    uVar16 = *(undefined8 *)(param_1 + 0xc0);
    uVar3 = *(undefined1 *)(param_1 + 0x20);
    uVar2 = *(undefined1 *)(param_1 + 0x48);
    sVar5 = *(short *)(param_1 + 0x26);
    sVar4 = *(short *)(param_1 + 0x24);
    uVar15 = *(undefined8 *)(param_1 + 0xb8);
    uVar14 = *(undefined8 *)(param_1 + 0xb0);
    uVar13 = *(undefined4 *)(param_1 + 0x44);
    uVar12 = *(undefined4 *)(param_1 + 0x40);
    lVar11 = *(longlong *)(param_1 + 0x18);
    lVar10 = *(longlong *)(param_1 + 0x10);
    uVar8 = 0x1483;
    iVar9 = *(int *)(param_1 + 0xc);
  }
  else {
    if (*(char *)(param_1 + 0x48) == '\0') {
      return 1;
    }
    if (((0 < *(short *)(param_1 + 0x58)) && (*(short *)(param_1 + 0x58) == sVar4)) &&
       ((0 < *(short *)(param_1 + 0x5a) &&
        ((*(short *)(param_1 + 0x5a) == sVar5 && (*(longlong *)(param_1 + 0x60) == lVar11)))))) {
      lVar6 = -1;
      psVar7 = (short *)(param_1 + 0x68);
      do {
        if (lVar6 == 0) break;
        lVar6 = lVar6 + -1;
        sVar1 = *psVar7;
        psVar7 = psVar7 + 1;
      } while (sVar1 != 0);
      if (lVar6 != -2) {
        return 1;
      }
    }
    uVar16 = *(undefined8 *)(param_1 + 0xc0);
    uVar2 = *(undefined1 *)(param_1 + 0x48);
    uVar3 = *(undefined1 *)(param_1 + 0x20);
    uVar15 = *(undefined8 *)(param_1 + 0xb8);
    uVar14 = *(undefined8 *)(param_1 + 0xb0);
    uVar13 = *(undefined4 *)(param_1 + 0x44);
    uVar12 = *(undefined4 *)(param_1 + 0x40);
    uVar8 = 0x1491;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",uVar8,
                   L"[%s], %s; invalid parameter, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, defaultRatingScore:%d, ratingScore:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
                   ,L"job context",L"UpdateSeasonContentsCombatRecordJob::verifyParameter",
                   *(int *)(param_1 + 8),iVar9,lVar10,lVar11,uVar3,(int)sVar4,(int)sVar5,uVar12,
                   uVar13,uVar2,uVar14,uVar15,uVar16);
  *param_2 = 0xc0;
  return 0;
}



// ===== sub_81C10  UpdateSeasonContentsCombatRecordJob__handleJob  size=890 =====

undefined8 UpdateSeasonContentsCombatRecordJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  wchar_t *pwVar5;
  undefined4 local_res8 [2];
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffa8;
  undefined1 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined8 in_stack_ffffffffffffffd8;
  undefined8 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  local_res8[0] = 0;
  if (*(char *)(param_1 + 0x20) == '\0') {
    if (*(char *)(param_1 + 0x48) == '\0') {
      cVar1 = CacheDB__UpdateSeasonContentsCombatRecord(local_res8,param_1);
      if (cVar1 != '\0') goto LAB_7ff674101ec2;
      uVar13 = *(undefined8 *)(param_1 + 0xc0);
      iVar3 = (int)*(short *)(param_1 + 0x24);
      uVar7 = *(undefined1 *)(param_1 + 0x20);
      iVar2 = (int)*(short *)(param_1 + 0x26);
      uVar12 = *(undefined8 *)(param_1 + 0xb8);
      uVar11 = *(undefined8 *)(param_1 + 0xb0);
      uVar9 = *(undefined4 *)(param_1 + 0x44);
      uVar10 = CONCAT44(uVar8,(uint)*(byte *)(param_1 + 0x48));
      uVar8 = *(undefined4 *)(param_1 + 0x40);
      uVar4 = 0x14c2;
      pwVar5 = 
      L"[%s], %s; failed to update season contents combat record, dbRetValue:%d, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, defaultRatingScore:%d, ratingScore:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
      ;
    }
    else {
      cVar1 = CacheDB__UpdateSeasonContentsCombatRecordWithRanking();
      if (cVar1 != '\0') goto LAB_7ff674101ec2;
      uVar13 = *(undefined8 *)(param_1 + 0xc0);
      iVar3 = (int)*(short *)(param_1 + 0x24);
      uVar7 = *(undefined1 *)(param_1 + 0x20);
      iVar2 = (int)*(short *)(param_1 + 0x26);
      uVar12 = *(undefined8 *)(param_1 + 0xb8);
      uVar11 = *(undefined8 *)(param_1 + 0xb0);
      uVar9 = *(undefined4 *)(param_1 + 0x44);
      uVar10 = CONCAT44(uVar8,(uint)*(byte *)(param_1 + 0x48));
      uVar8 = *(undefined4 *)(param_1 + 0x40);
      uVar4 = 0x14b9;
      pwVar5 = 
      L"[%s], %s; failed to update season contents combat record with ranking, dbRetValue:%d, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, defaultRatingScore:%d, ratingScore:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
      ;
    }
  }
  else if (*(char *)(param_1 + 0x48) == '\0') {
    cVar1 = CacheDB__InsertSeasonContentsCombatRecord(local_res8);
    if (cVar1 != '\0') goto LAB_7ff674101ec2;
    uVar13 = *(undefined8 *)(param_1 + 0xc0);
    iVar3 = (int)*(short *)(param_1 + 0x24);
    uVar7 = *(undefined1 *)(param_1 + 0x20);
    iVar2 = (int)*(short *)(param_1 + 0x26);
    uVar12 = *(undefined8 *)(param_1 + 0xb8);
    uVar11 = *(undefined8 *)(param_1 + 0xb0);
    uVar9 = *(undefined4 *)(param_1 + 0x44);
    uVar10 = CONCAT44(uVar8,(uint)*(byte *)(param_1 + 0x48));
    uVar8 = *(undefined4 *)(param_1 + 0x40);
    uVar4 = 0x14ad;
    pwVar5 = 
    L"[%s], %s; failed to insert season contents combat record, dbRetValue:%d, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, defaultRatingScore:%d, ratingScore:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
    ;
  }
  else {
    cVar1 = CacheDB__InsertSeasonContentsCombatRecordWithRanking();
    if (cVar1 != '\0') {
LAB_7ff674101ec2:
      FUN_7ff674131d20(1,L"JobContext.cpp",0x14c9,
                       L"[%s], %s; succeeded to update season contents combat record, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, defaultRatingScore:%d, ratingScore:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
                       ,L"job context",L"UpdateSeasonContentsCombatRecordJob::handleJob",
                       *(undefined4 *)(param_1 + 8),*(undefined4 *)(param_1 + 0xc),
                       *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                       CONCAT44(uVar9,(uint)*(byte *)(param_1 + 0x20)),
                       (int)*(short *)(param_1 + 0x24),(int)*(short *)(param_1 + 0x26),
                       *(undefined4 *)(param_1 + 0x40),*(undefined4 *)(param_1 + 0x44),
                       *(undefined1 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0xb0),
                       *(undefined8 *)(param_1 + 0xb8),*(undefined8 *)(param_1 + 0xc0));
      return 1;
    }
    uVar13 = *(undefined8 *)(param_1 + 0xc0);
    iVar3 = (int)*(short *)(param_1 + 0x24);
    uVar7 = *(undefined1 *)(param_1 + 0x20);
    iVar2 = (int)*(short *)(param_1 + 0x26);
    uVar12 = *(undefined8 *)(param_1 + 0xb8);
    uVar11 = *(undefined8 *)(param_1 + 0xb0);
    uVar9 = *(undefined4 *)(param_1 + 0x44);
    uVar10 = CONCAT44(uVar8,(uint)*(byte *)(param_1 + 0x48));
    uVar8 = *(undefined4 *)(param_1 + 0x40);
    uVar4 = 0x14a4;
    pwVar5 = 
    L"[%s], %s; failed to insert season contents combat record with ranking, dbRetValue:%d, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, defaultRatingScore:%d, ratingScore:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
    ;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",uVar4,pwVar5,L"job context",
                   L"UpdateSeasonContentsCombatRecordJob::handleJob",local_res8[0],
                   *(undefined4 *)(param_1 + 8),CONCAT44(uVar6,*(undefined4 *)(param_1 + 0xc)),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),uVar7,iVar3,iVar2
                   ,uVar8,uVar9,uVar10,uVar11,uVar12,uVar13);
  *param_2 = 3;
  return 0;
}



// ===== sub_82140  LoadSeasonContentsTimeAttackRecordJob__verifyParameter  size=184 =====

ulonglong LoadSeasonContentsTimeAttackRecordJob__verifyParameter
                    (longlong param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  
  if (*(longlong *)(param_1 + 8) == 0) {
    uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x14fb,L"[%s], %s; invalid parameter, pcId:0x%I64X"
                             ,L"job context",
                             L"LoadSeasonContentsTimeAttackRecordJob::verifyParameter",0);
    *param_2 = 0x16;
    return uVar1 & 0xffffffffffffff00;
  }
  if (*(longlong *)(param_1 + 0x10) == *(longlong *)(param_1 + 0x18)) {
    return CONCAT71((int7)((ulonglong)*(longlong *)(param_1 + 0x18) >> 8),1);
  }
  uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x1502,L"[%s], %s; already loaded, pcId:0x%I64X",
                           L"job context",L"LoadSeasonContentsTimeAttackRecordJob::verifyParameter",
                           *(longlong *)(param_1 + 8));
  *param_2 = 1;
  return uVar1 & 0xffffffffffffff00;
}



// ===== sub_82200  LoadSeasonContentsTimeAttackRecordJob__handleJob  size=145 =====

undefined8 LoadSeasonContentsTimeAttackRecordJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__LoadSeasonContentsTimeAttackRecord(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x150e,
                     L"[%s], %s; failed to load season contents best record, dbRetValue:%d, pcId:0x%I64X"
                     ,L"job context",L"LoadSeasonContentsTimeAttackRecordJob::handleJob",
                     local_res18[0],*(undefined8 *)(param_1 + 8));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_82380  UpdateSeasonContentsTimeAttackRecordJob__Initialize  size=992 =====

undefined8 UpdateSeasonContentsTimeAttackRecordJob__Initialize(longlong param_1,longlong *param_2)

{
  short sVar1;
  undefined8 uVar2;
  char local_res10 [8];
  char local_res18 [8];
  char local_res20 [8];
  char local_68 [8];
  undefined *local_60;
  char *local_58;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1553,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"UpdateSeasonContentsTimeAttackRecordJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1553,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"UpdateSeasonContentsTimeAttackRecordJob::Initialize",*param_2);
    return 0;
  }
  local_58 = "hiiqqQchhihisQchqsqqqhcqss";
  local_60 = &DAT_7ff67419e9f0;
  local_50 = 0x1a;
  local_4c = 1;
  local_48 = 2;
  local_res20[0] = -1;
  sVar1 = FUN_7ff674132b50(*param_2,&local_60,5,param_1 + 8,(undefined4 *)(param_1 + 0xc),
                           (undefined8 *)(param_1 + 0x10),(undefined8 *)(param_1 + 0x18),local_res20
                          );
  if (sVar1 == 0) {
    uVar2 = 0x155d;
  }
  else {
    local_res10[0] = '\0';
    local_res18[0] = '\0';
    sVar1 = FUN_7ff674132b50(*param_2,&local_60,7,local_res10,param_1 + 0x26,param_1 + 0x28,
                             param_1 + 0x2c,param_1 + 0x30,param_1 + 0x34,param_1 + 0x38,0x191);
    if (sVar1 == 0) {
      uVar2 = 0x1569;
    }
    else {
      *(short *)(param_1 + 0x24) = (short)local_res10[0];
      local_68[0] = -1;
      sVar1 = FUN_7ff674132b50(*param_2,&local_60,0xd,local_68,param_1 + 0x368,param_1 + 0x36a,
                               param_1 + 0x370,param_1 + 0x378,0x21,param_1 + 0x3c0,param_1 + 0x3c8,
                               param_1 + 0x3d0,param_1 + 0x3d8,local_res18,param_1 + 0x3e0,
                               param_1 + 1000,0x21,param_1 + 0x42a,0x191);
      if (sVar1 != 0) {
        *(short *)(param_1 + 0x3da) = (short)local_res18[0];
        *(bool *)(param_1 + 0x20) = local_res20[0] == '\x01';
        *(bool *)(param_1 + 0x35c) = local_68[0] == '\x01';
        FUN_7ff674131d20(1,L"JobContext.cpp",0x1580,
                         L"[%s], %s; decomposed packet, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
                         ,L"job context",L"UpdateSeasonContentsTimeAttackRecordJob::Initialize",
                         *(undefined4 *)(param_1 + 8),*(undefined4 *)(param_1 + 0xc),
                         *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                         local_res20[0] == '\x01',(int)*(short *)(param_1 + 0x24),
                         (int)*(short *)(param_1 + 0x26),local_68[0] == '\x01',
                         *(undefined8 *)(param_1 + 0x3c0),*(undefined8 *)(param_1 + 0x3c8),
                         *(undefined8 *)(param_1 + 0x3d0));
        return 1;
      }
      uVar2 = 0x1577;
    }
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",uVar2,
                   L"[%s], %s; failed to decompose update season contents TimeAttackRecord packet",
                   L"job context",L"UpdateSeasonContentsTimeAttackRecordJob::Initialize");
  return 0;
}



// ===== sub_82760  UpdateSeasonContentsTimeAttackRecordJob__ReplySuccess  size=378 =====

void UpdateSeasonContentsTimeAttackRecordJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1588,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateSeasonContentsTimeAttackRecordJob::ReplySuccess",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1588,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateSeasonContentsTimeAttackRecordJob::ReplySuccess",*param_2);
  }
  else {
    FUN_7ff674134520(*param_2,"hiiqqq",0x11b,*(undefined4 *)(param_1 + 8),
                     *(undefined4 *)(param_1 + 0xc),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x758),*(undefined8 *)(param_1 + 0x760));
    FUN_7ff674131d20(3,L"JobContext.cpp",0x158d,
                     L"[%s], %s; sent update season contents TimeAttackRecord success ack, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
                     ,L"job context",L"UpdateSeasonContentsTimeAttackRecordJob::ReplySuccess",
                     *(undefined4 *)(param_1 + 8),*(undefined4 *)(param_1 + 0xc),
                     *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                     *(undefined1 *)(param_1 + 0x20),(int)*(short *)(param_1 + 0x24),
                     (int)*(short *)(param_1 + 0x26),*(undefined1 *)(param_1 + 0x35c),
                     *(undefined8 *)(param_1 + 0x3c0),*(undefined8 *)(param_1 + 0x3c8),
                     *(undefined8 *)(param_1 + 0x3d0));
  }
  return;
}



// ===== sub_828E0  UpdateSeasonContentsTimeAttackRecordJob__ReplyFailure  size=377 =====

void UpdateSeasonContentsTimeAttackRecordJob__ReplyFailure
               (longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1593,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateSeasonContentsTimeAttackRecordJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1593,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateSeasonContentsTimeAttackRecordJob::ReplyFailure",*param_2);
  }
  else {
    FUN_7ff674134520(*param_2,"hiiqE",0x11c,*(undefined4 *)(param_1 + 8),
                     *(undefined4 *)(param_1 + 0xc),*(undefined8 *)(param_1 + 0x10),(int)*param_3);
    FUN_7ff674131d20(3,L"JobContext.cpp",0x1598,
                     L"[%s], %s; sent update season contents TimeAttackRecord failure ack, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d, failReason:%d"
                     ,L"job context",L"UpdateSeasonContentsTimeAttackRecordJob::ReplyFailure",
                     *(undefined4 *)(param_1 + 8),*(undefined4 *)(param_1 + 0xc),
                     *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                     *(undefined1 *)(param_1 + 0x20),(int)*(short *)(param_1 + 0x24),
                     (int)*(short *)(param_1 + 0x26),*(undefined1 *)(param_1 + 0x35c),
                     *(undefined8 *)(param_1 + 0x3c0),*(undefined8 *)(param_1 + 0x3c8),
                     *(undefined8 *)(param_1 + 0x3d0),(int)*param_3);
  }
  return;
}



// ===== sub_82A60  UpdateSeasonContentsTimeAttackRecordJob__verifyParameter  size=492 =====

undefined8
UpdateSeasonContentsTimeAttackRecordJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  short sVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  short sVar4;
  short sVar5;
  longlong lVar6;
  short *psVar7;
  undefined8 uVar8;
  int iVar9;
  longlong lVar10;
  longlong lVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  
  if (((((*(int *)(param_1 + 8) < 1) || (iVar9 = *(int *)(param_1 + 0xc), iVar9 < 0)) ||
       (lVar10 = *(longlong *)(param_1 + 0x10), lVar10 == 0)) ||
      ((lVar11 = *(longlong *)(param_1 + 0x18), lVar11 == 0 ||
       (sVar4 = *(short *)(param_1 + 0x24), sVar4 < 1)))) ||
     (sVar5 = *(short *)(param_1 + 0x26), sVar5 < 1)) {
    uVar14 = *(undefined8 *)(param_1 + 0x3d0);
    uVar3 = *(undefined1 *)(param_1 + 0x20);
    uVar2 = *(undefined1 *)(param_1 + 0x35c);
    sVar5 = *(short *)(param_1 + 0x26);
    sVar4 = *(short *)(param_1 + 0x24);
    uVar13 = *(undefined8 *)(param_1 + 0x3c8);
    uVar12 = *(undefined8 *)(param_1 + 0x3c0);
    lVar11 = *(longlong *)(param_1 + 0x18);
    lVar10 = *(longlong *)(param_1 + 0x10);
    uVar8 = 0x15a4;
    iVar9 = *(int *)(param_1 + 0xc);
  }
  else {
    if (*(char *)(param_1 + 0x35c) == '\0') {
      return 1;
    }
    if (((0 < *(short *)(param_1 + 0x368)) && (*(short *)(param_1 + 0x368) == sVar4)) &&
       ((0 < *(short *)(param_1 + 0x36a) &&
        ((*(short *)(param_1 + 0x36a) == sVar5 && (*(longlong *)(param_1 + 0x370) == lVar11)))))) {
      lVar6 = -1;
      psVar7 = (short *)(param_1 + 0x378);
      do {
        if (lVar6 == 0) break;
        lVar6 = lVar6 + -1;
        sVar1 = *psVar7;
        psVar7 = psVar7 + 1;
      } while (sVar1 != 0);
      if (lVar6 != -2) {
        return 1;
      }
    }
    uVar14 = *(undefined8 *)(param_1 + 0x3d0);
    uVar2 = *(undefined1 *)(param_1 + 0x35c);
    uVar3 = *(undefined1 *)(param_1 + 0x20);
    uVar13 = *(undefined8 *)(param_1 + 0x3c8);
    uVar12 = *(undefined8 *)(param_1 + 0x3c0);
    uVar8 = 0x15b2;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",uVar8,
                   L"[%s], %s; invalid parameter, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
                   ,L"job context",L"UpdateSeasonContentsTimeAttackRecordJob::verifyParameter",
                   *(int *)(param_1 + 8),iVar9,lVar10,lVar11,uVar3,(int)sVar4,(int)sVar5,uVar2,
                   uVar12,uVar13,uVar14);
  *param_2 = 0xc1;
  return 0;
}



// ===== sub_82C50  UpdateSeasonContentsTimeAttackRecordJob__handleJob  size=807 =====

undefined8 UpdateSeasonContentsTimeAttackRecordJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  wchar_t *pwVar5;
  undefined4 local_res8 [2];
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar7;
  undefined1 uVar8;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar10;
  undefined8 uVar9;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  local_res8[0] = 0;
  if (*(char *)(param_1 + 0x20) == '\0') {
    if (*(char *)(param_1 + 0x35c) == '\0') {
      cVar1 = CacheDB__UpdateSeasonContentsTimeAttackRecord(local_res8,param_1);
      if (cVar1 != '\0') goto LAB_7ff674102ec0;
      uVar13 = *(undefined8 *)(param_1 + 0x3d0);
      iVar3 = (int)*(short *)(param_1 + 0x24);
      uVar8 = *(undefined1 *)(param_1 + 0x20);
      iVar2 = (int)*(short *)(param_1 + 0x26);
      uVar12 = *(undefined8 *)(param_1 + 0x3c8);
      uVar11 = *(undefined8 *)(param_1 + 0x3c0);
      uVar9 = CONCAT44(uVar10,(uint)*(byte *)(param_1 + 0x35c));
      pwVar5 = 
      L"[%s], %s; failed to update season contents TimeAttackRecord, dbRetValue:%d, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
      ;
      uVar4 = 0x15e3;
    }
    else {
      cVar1 = CacheDB__UpdateSeasonContentsTimeAttackRecordWithRanking();
      if (cVar1 != '\0') goto LAB_7ff674102ec0;
      uVar13 = *(undefined8 *)(param_1 + 0x3d0);
      iVar3 = (int)*(short *)(param_1 + 0x24);
      uVar8 = *(undefined1 *)(param_1 + 0x20);
      iVar2 = (int)*(short *)(param_1 + 0x26);
      uVar12 = *(undefined8 *)(param_1 + 0x3c8);
      uVar11 = *(undefined8 *)(param_1 + 0x3c0);
      uVar9 = CONCAT44(uVar10,(uint)*(byte *)(param_1 + 0x35c));
      pwVar5 = 
      L"[%s], %s; failed to update season contents TimeAttackRecord with ranking, dbRetValue:%d, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
      ;
      uVar4 = 0x15da;
    }
  }
  else if (*(char *)(param_1 + 0x35c) == '\0') {
    cVar1 = CacheDB__InsertSeasonContentsTimeAttackRecord(local_res8);
    if (cVar1 != '\0') goto LAB_7ff674102ec0;
    uVar13 = *(undefined8 *)(param_1 + 0x3d0);
    iVar3 = (int)*(short *)(param_1 + 0x24);
    uVar8 = *(undefined1 *)(param_1 + 0x20);
    iVar2 = (int)*(short *)(param_1 + 0x26);
    uVar12 = *(undefined8 *)(param_1 + 0x3c8);
    uVar11 = *(undefined8 *)(param_1 + 0x3c0);
    uVar9 = CONCAT44(uVar10,(uint)*(byte *)(param_1 + 0x35c));
    pwVar5 = 
    L"[%s], %s; failed to insert season contents TimeAttackRecord, dbRetValue:%d, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
    ;
    uVar4 = 0x15ce;
  }
  else {
    cVar1 = CacheDB__InsertSeasonContentsTimeAttackRecordWithRanking();
    if (cVar1 != '\0') {
LAB_7ff674102ec0:
      FUN_7ff674131d20(1,L"JobContext.cpp",0x15ea,
                       L"[%s], %s; succeeded to update season contents TimeAttackRecord, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
                       ,L"job context",L"UpdateSeasonContentsTimeAttackRecordJob::handleJob",
                       *(undefined4 *)(param_1 + 8),*(undefined4 *)(param_1 + 0xc),
                       *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                       CONCAT44(uVar7,(uint)*(byte *)(param_1 + 0x20)),
                       (int)*(short *)(param_1 + 0x24),(int)*(short *)(param_1 + 0x26),
                       *(undefined1 *)(param_1 + 0x35c),*(undefined8 *)(param_1 + 0x3c0),
                       *(undefined8 *)(param_1 + 0x3c8),*(undefined8 *)(param_1 + 0x3d0));
      return 1;
    }
    uVar13 = *(undefined8 *)(param_1 + 0x3d0);
    iVar3 = (int)*(short *)(param_1 + 0x24);
    uVar8 = *(undefined1 *)(param_1 + 0x20);
    iVar2 = (int)*(short *)(param_1 + 0x26);
    uVar12 = *(undefined8 *)(param_1 + 0x3c8);
    uVar11 = *(undefined8 *)(param_1 + 0x3c0);
    uVar9 = CONCAT44(uVar10,(uint)*(byte *)(param_1 + 0x35c));
    pwVar5 = 
    L"[%s], %s; failed to insert season contents TimeAttackRecord with ranking, dbRetValue:%d, worldId:%d, arenaId:%d, gameTid:0x%I64X, pcId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
    ;
    uVar4 = 0x15c5;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",uVar4,pwVar5,L"job context",
                   L"UpdateSeasonContentsTimeAttackRecordJob::handleJob",local_res8[0],
                   *(undefined4 *)(param_1 + 8),CONCAT44(uVar6,*(undefined4 *)(param_1 + 0xc)),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),uVar8,iVar3,iVar2
                   ,uVar9,uVar11,uVar12,uVar13);
  *param_2 = 3;
  return 0;
}



// ===== sub_82F80  UpdateSeasonContentsGuildCombatRecordJob__Initialize  size=721 =====

undefined8 UpdateSeasonContentsGuildCombatRecordJob__Initialize(longlong param_1,longlong *param_2)

{
  char cVar1;
  short sVar2;
  undefined8 uVar3;
  wchar_t *pwVar4;
  char local_res10 [8];
  char local_res18 [8];
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  longlong lVar8;
  undefined4 uVar9;
  longlong lVar10;
  undefined4 uVar11;
  longlong lVar12;
  undefined4 uVar13;
  longlong lVar14;
  undefined4 uVar15;
  undefined *local_38;
  char *local_30;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1603,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"UpdateSeasonContentsGuildCombatRecordJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1603,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"UpdateSeasonContentsGuildCombatRecordJob::Initialize",*param_2);
    return 0;
  }
  local_30 = "hqQchiiiiiiQchqsqqqhcqss";
  local_38 = &DAT_7ff67419e9f0;
  local_28 = 0x18;
  local_24 = 1;
  local_20 = 2;
  local_res10[0] = -1;
  local_res18[0] = -1;
  sVar2 = FUN_7ff674132b50(*param_2,&local_38,2,param_1 + 8,local_res10);
  if (sVar2 == 0) {
    pwVar4 = 
    L"[%s], %s; failed to decompose update season contents guild combat record packet (step1)";
    uVar3 = 0x160f;
  }
  else {
    if (*param_2 != 0) {
      lVar10 = param_1 + 0x24;
      lVar14 = param_1 + 0x2c;
      lVar12 = param_1 + 0x28;
      lVar8 = param_1 + 0x20;
      lVar7 = param_1 + 0x1c;
      lVar6 = param_1 + 0x18;
      lVar5 = param_1 + 0x16;
      sVar2 = FUN_7ff674132b50(*param_2,&local_38,8,param_1 + 0x14,lVar5,lVar6,lVar7,lVar8,lVar10,
                               lVar12,lVar14);
      if (sVar2 != 0) {
        sVar2 = FUN_7ff674132b50(*param_2,&local_38,1,local_res18,lVar5,lVar6,lVar7,lVar8,lVar10,
                                 lVar12,lVar14);
        uVar9 = (undefined4)((ulonglong)lVar8 >> 0x20);
        uVar11 = (undefined4)((ulonglong)lVar10 >> 0x20);
        uVar13 = (undefined4)((ulonglong)lVar12 >> 0x20);
        uVar15 = (undefined4)((ulonglong)lVar14 >> 0x20);
        if (sVar2 == 0) {
          pwVar4 = 
          L"[%s], %s; failed to decompose update season contents guild combat record packet (step3)"
          ;
          uVar3 = 0x161c;
        }
        else {
          if ((*param_2 != 0) &&
             (cVar1 = FUN_7ff6740f1860(param_1 + 0x38,*param_2,&local_38), cVar1 != '\0')) {
            *(bool *)(param_1 + 0x10) = local_res10[0] == '\x01';
            *(bool *)(param_1 + 0x30) = local_res18[0] == '\x01';
            FUN_7ff674131d20(1,L"JobContext.cpp",0x1629,
                             L"[%s], %s; decomposed packet, guildId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
                             ,L"job context",L"UpdateSeasonContentsGuildCombatRecordJob::Initialize"
                             ,*(undefined8 *)(param_1 + 8),
                             CONCAT44(uVar9,(uint)(local_res10[0] == '\x01')),
                             CONCAT44(uVar11,(int)*(char *)(param_1 + 0x14)),
                             CONCAT44(uVar13,(int)*(short *)(param_1 + 0x16)),
                             CONCAT44(uVar15,(uint)(local_res18[0] == '\x01')),
                             *(undefined8 *)(param_1 + 0x90),*(undefined8 *)(param_1 + 0x98),
                             *(undefined8 *)(param_1 + 0xa0));
            return 1;
          }
          pwVar4 = 
          L"[%s], %s; failed to decompose update season contents guild combat record packet (step4)"
          ;
          uVar3 = 0x1622;
        }
        goto LAB_7ff67410320e;
      }
    }
    pwVar4 = 
    L"[%s], %s; failed to decompose update season contents guild combat record packet (step2)";
    uVar3 = 0x1615;
  }
LAB_7ff67410320e:
  FUN_7ff674131d20(0,L"JobContext.cpp",uVar3,pwVar4,L"job context",
                   L"UpdateSeasonContentsGuildCombatRecordJob::Initialize");
  return 0;
}



// ===== sub_83260  UpdateSeasonContentsGuildCombatRecordJob__ReplySuccess  size=334 =====

void UpdateSeasonContentsGuildCombatRecordJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1631,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateSeasonContentsGuildCombatRecordJob::ReplySuccess",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1631,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateSeasonContentsGuildCombatRecordJob::ReplySuccess",*param_2);
  }
  FUN_7ff674134520(*param_2,"hqcqq",0x69,*(undefined8 *)(param_1 + 8),(int)*(char *)(param_1 + 0x14)
                   ,*(undefined8 *)(param_1 + 0x420),*(undefined8 *)(param_1 + 0x428));
  FUN_7ff674131d20(3,L"JobContext.cpp",0x1635,
                   L"[%s], %s; sent update season contents guild combat record success ack, guildId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
                   ,L"job context",L"UpdateSeasonContentsGuildCombatRecordJob::ReplySuccess",
                   *(undefined8 *)(param_1 + 8),*(undefined1 *)(param_1 + 0x10),
                   (int)*(char *)(param_1 + 0x14),(int)*(short *)(param_1 + 0x16),
                   *(undefined1 *)(param_1 + 0x30),*(undefined8 *)(param_1 + 0x90),
                   *(undefined8 *)(param_1 + 0x98),*(undefined8 *)(param_1 + 0xa0));
  return;
}



// ===== sub_833B0  UpdateSeasonContentsGuildCombatRecordJob__ReplyFailure  size=342 =====

void UpdateSeasonContentsGuildCombatRecordJob__ReplyFailure
               (longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x163d,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateSeasonContentsGuildCombatRecordJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0x163d,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateSeasonContentsGuildCombatRecordJob::ReplyFailure",*param_2);
  }
  FUN_7ff674134520(*param_2,&DAT_7ff6741b9af0,0x6a,*(undefined8 *)(param_1 + 8),
                   (int)*(char *)(param_1 + 0x14),(int)*param_3);
  FUN_7ff674131d20(3,L"JobContext.cpp",0x1641,
                   L"[%s], %s; sent update season contents guild combat recoord failure ack, guildId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d, failReason:%d"
                   ,L"job context",L"UpdateSeasonContentsGuildCombatRecordJob::ReplyFailure",
                   *(undefined8 *)(param_1 + 8),*(undefined1 *)(param_1 + 0x10),
                   (int)*(char *)(param_1 + 0x14),(int)*(short *)(param_1 + 0x16),
                   *(undefined1 *)(param_1 + 0x30),*(undefined8 *)(param_1 + 0x90),
                   *(undefined8 *)(param_1 + 0x98),*(undefined8 *)(param_1 + 0xa0),(int)*param_3);
  return;
}



// ===== sub_83510  UpdateSeasonContentsGuildCombatRecordJob__verifyParameter  size=513 =====

undefined8
UpdateSeasonContentsGuildCombatRecordJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  short sVar1;
  char cVar2;
  short sVar3;
  longlong lVar4;
  longlong lVar5;
  short *psVar6;
  
  lVar4 = *(longlong *)(param_1 + 8);
  if ((((lVar4 == 0) || (cVar2 = *(char *)(param_1 + 0x14), cVar2 < '\x01')) ||
      (sVar3 = *(short *)(param_1 + 0x16), sVar3 < 1)) ||
     ((((*(int *)(param_1 + 0x18) < 0 || (*(int *)(param_1 + 0x1c) < 0)) ||
       ((*(int *)(param_1 + 0x20) < 0 ||
        ((*(int *)(param_1 + 0x24) < 0 || (*(int *)(param_1 + 0x28) < 0)))))) ||
      (*(int *)(param_1 + 0x2c) < 0)))) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1652,
                     L"[%s], %s; invalid parameter, guildId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
                     ,L"job context",L"UpdateSeasonContentsGuildCombatRecordJob::verifyParameter",
                     lVar4,*(undefined1 *)(param_1 + 0x10),(int)*(char *)(param_1 + 0x14),
                     (int)*(short *)(param_1 + 0x16),*(undefined1 *)(param_1 + 0x30),
                     *(undefined8 *)(param_1 + 0x90),*(undefined8 *)(param_1 + 0x98),
                     *(undefined8 *)(param_1 + 0xa0));
    *param_2 = 4;
    return 0;
  }
  if (*(char *)(param_1 + 0x30) == '\0') {
    return 1;
  }
  if (((*(char *)(param_1 + 0x38) == cVar2) && (*(short *)(param_1 + 0x3a) == sVar3)) &&
     (*(longlong *)(param_1 + 0x40) == lVar4)) {
    lVar5 = -1;
    psVar6 = (short *)(param_1 + 0x48);
    do {
      if (lVar5 == 0) break;
      lVar5 = lVar5 + -1;
      sVar1 = *psVar6;
      psVar6 = psVar6 + 1;
    } while (sVar1 != 0);
    if (lVar5 != -2) {
      lVar5 = -1;
      psVar6 = (short *)(param_1 + 0xfa);
      do {
        if (lVar5 == 0) break;
        lVar5 = lVar5 + -1;
        sVar1 = *psVar6;
        psVar6 = psVar6 + 1;
      } while (sVar1 != 0);
      if (lVar5 != -2) {
        return 1;
      }
    }
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",0x165f,
                   L"[%s], %s; invalid parameter, guildId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
                   ,L"job context",L"UpdateSeasonContentsGuildCombatRecordJob::verifyParameter",
                   lVar4,*(undefined1 *)(param_1 + 0x10),(int)cVar2,(int)sVar3,
                   *(char *)(param_1 + 0x30),*(undefined8 *)(param_1 + 0x90),
                   *(undefined8 *)(param_1 + 0x98),*(undefined8 *)(param_1 + 0xa0));
  *param_2 = 0xc0;
  return 0;
}



// ===== sub_83720  UpdateSeasonContentsGuildCombatRecordJob__handleJob  size=713 =====

undefined8 UpdateSeasonContentsGuildCombatRecordJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  wchar_t *pwVar5;
  undefined4 local_res8 [2];
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar7;
  undefined1 uVar8;
  undefined8 in_stack_ffffffffffffffd0;
  undefined4 uVar10;
  undefined8 uVar9;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffffd0 >> 0x20);
  local_res8[0] = 0;
  if (*(char *)(param_1 + 0x10) == '\0') {
    if (*(char *)(param_1 + 0x30) == '\0') {
      cVar1 = CacheDB__UpdateSeasonContentsGuildCombatRecord(local_res8,param_1);
      if (cVar1 != '\0') goto LAB_7ff67410394f;
      uVar13 = *(undefined8 *)(param_1 + 0xa0);
      iVar3 = (int)*(char *)(param_1 + 0x14);
      uVar8 = *(undefined1 *)(param_1 + 0x10);
      iVar2 = (int)*(short *)(param_1 + 0x16);
      uVar12 = *(undefined8 *)(param_1 + 0x98);
      uVar11 = *(undefined8 *)(param_1 + 0x90);
      uVar9 = CONCAT44(uVar10,(uint)*(byte *)(param_1 + 0x30));
      pwVar5 = 
      L"[%s], %s; failed to update season contents guild combat record, dbRetValue:%d, guildId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
      ;
      uVar4 = 0x1690;
    }
    else {
      cVar1 = CacheDB__UpdateSeasonContentsGuildCombatRecordWithRanking();
      if (cVar1 != '\0') goto LAB_7ff67410394f;
      uVar13 = *(undefined8 *)(param_1 + 0xa0);
      iVar3 = (int)*(char *)(param_1 + 0x14);
      uVar8 = *(undefined1 *)(param_1 + 0x10);
      iVar2 = (int)*(short *)(param_1 + 0x16);
      uVar12 = *(undefined8 *)(param_1 + 0x98);
      uVar11 = *(undefined8 *)(param_1 + 0x90);
      uVar9 = CONCAT44(uVar10,(uint)*(byte *)(param_1 + 0x30));
      pwVar5 = 
      L"[%s], %s; failed to update season contents guild combat record with ranking, dbRetValue:%d, guildId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
      ;
      uVar4 = 0x1687;
    }
  }
  else if (*(char *)(param_1 + 0x30) == '\0') {
    cVar1 = CacheDB__InsertSeasonContentsGuildCombatRecord(local_res8);
    if (cVar1 != '\0') goto LAB_7ff67410394f;
    uVar13 = *(undefined8 *)(param_1 + 0xa0);
    iVar3 = (int)*(char *)(param_1 + 0x14);
    uVar8 = *(undefined1 *)(param_1 + 0x10);
    iVar2 = (int)*(short *)(param_1 + 0x16);
    uVar12 = *(undefined8 *)(param_1 + 0x98);
    uVar11 = *(undefined8 *)(param_1 + 0x90);
    uVar9 = CONCAT44(uVar10,(uint)*(byte *)(param_1 + 0x30));
    pwVar5 = 
    L"[%s], %s; failed to insert season contents guild combat record, dbRetValue:%d, guildId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
    ;
    uVar4 = 0x167b;
  }
  else {
    cVar1 = CacheDB__InsertSeasonContentsGuildCombatRecordWithRanking();
    if (cVar1 != '\0') {
LAB_7ff67410394f:
      FUN_7ff674131d20(1,L"JobContext.cpp",0x1697,
                       L"[%s], %s; succeeded to update season contents guild combat record, guildId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
                       ,L"job context",L"UpdateSeasonContentsGuildCombatRecordJob::handleJob",
                       *(undefined8 *)(param_1 + 8),CONCAT44(uVar7,(uint)*(byte *)(param_1 + 0x10)),
                       (int)*(char *)(param_1 + 0x14),(int)*(short *)(param_1 + 0x16),
                       *(undefined1 *)(param_1 + 0x30),*(undefined8 *)(param_1 + 0x90),
                       *(undefined8 *)(param_1 + 0x98),*(undefined8 *)(param_1 + 0xa0));
      return 1;
    }
    uVar13 = *(undefined8 *)(param_1 + 0xa0);
    iVar3 = (int)*(char *)(param_1 + 0x14);
    uVar8 = *(undefined1 *)(param_1 + 0x10);
    iVar2 = (int)*(short *)(param_1 + 0x16);
    uVar12 = *(undefined8 *)(param_1 + 0x98);
    uVar11 = *(undefined8 *)(param_1 + 0x90);
    uVar9 = CONCAT44(uVar10,(uint)*(byte *)(param_1 + 0x30));
    pwVar5 = 
    L"[%s], %s; failed to insert season contents guild combat record with ranking, dbRetValue:%d, guildId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%I64d, primaryScore:%I64d, secondaryScore:%I64d"
    ;
    uVar4 = 0x1672;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",uVar4,pwVar5,L"job context",
                   L"UpdateSeasonContentsGuildCombatRecordJob::handleJob",
                   CONCAT44(uVar6,local_res8[0]),*(undefined8 *)(param_1 + 8),uVar8,iVar3,iVar2,
                   uVar9,uVar11,uVar12,uVar13);
  *param_2 = 3;
  return 0;
}



// ===== sub_839F0  TakeRankingRewardForGuildJob__Initialize  size=854 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 TakeRankingRewardForGuildJob__Initialize(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  short *psVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  undefined1 auStack_98 [32];
  wchar_t *local_78;
  wchar_t *local_70;
  longlong local_68;
  longlong local_60;
  undefined *local_58;
  char *local_50;
  undefined4 local_48;
  int local_44;
  uint local_40;
  short asStack_38 [4];
  int aiStack_30 [4];
  ulonglong local_20;
  
  local_20 = DAT_7ff674217020 ^ (ulonglong)auStack_98;
  if (*param_2 == 0) {
    local_68 = 0;
    local_70 = L"TakeRankingRewardForGuildJob::Initialize";
    local_78 = L"job context";
    FUN_7ff674131d20(0,L"JobContext.cpp",0x16b1,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p");
    local_70 = (wchar_t *)*param_2;
    local_78 = L"TakeRankingRewardForGuildJob::Initialize";
    FUN_7ff674131110(L"JobContext.cpp",0x16b1,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context");
  }
  else {
    local_70 = (wchar_t *)(param_1 + 0x12);
    local_68 = param_1 + 0x14;
    local_50 = "hqchhiCihiq;";
    local_78 = (wchar_t *)(param_1 + 0x10);
    local_58 = &DAT_7ff67419ea30;
    local_60 = param_1 + 0x18;
    local_48 = 0xc;
    local_44 = 1;
    local_40 = 2;
    aiStack_30[3] = -1;
    sVar3 = FUN_7ff674132b50(*param_2,&local_58,5,param_1 + 8);
    if (sVar3 == 0) {
      local_70 = L"TakeRankingRewardForGuildJob::Initialize";
      local_78 = L"job context";
      FUN_7ff674131d20(0,L"JobContext.cpp",0x16be,
                       L"[%s], %s; failed to decompose take ranking reward for guild packet");
    }
    else {
      lVar1 = *param_2;
      if (lVar1 == 0) {
        FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
        FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf1,L"== CRASH == ASSERT CRASH");
        FUN_7ff67413c000("source\\PacketUtil.cpp",0xf1,&DAT_7ff674178378);
      }
      psVar2 = *(short **)(lVar1 + 8);
      sVar3 = FUN_7ff67413a9a0(&local_58,(longlong)psVar2 + (ulonglong)local_40 + 2,
                               (ushort)(*psVar2 - 2) - local_40);
      iVar4 = (int)sVar3;
      *(int *)(param_1 + 0x1c) = iVar4;
      if ((-1 < iVar4) && (iVar4 < 7)) {
        iVar5 = 0;
        if (0 < iVar4) {
          do {
            lVar1 = param_1 + 0x20 + (longlong)iVar5 * 0x18;
            if (*param_2 == 0) {
LAB_7ff674103cac:
              local_68 = CONCAT44(local_68._4_4_,iVar5);
              local_70 = L"TakeRankingRewardForGuildJob::Initialize";
              local_78 = L"job context";
              FUN_7ff674131d20(0,L"JobContext.cpp",0x16ce,
                               L"[%s], %s; failed to decompose packet, index:%d");
              return 0;
            }
            local_70 = (wchar_t *)(lVar1 + 8);
            local_78 = (wchar_t *)(lVar1 + 4);
            local_68 = lVar1 + 0x10;
            sVar3 = FUN_7ff674132b50(*param_2,&local_58,4);
            if (sVar3 == 0) goto LAB_7ff674103cac;
            iVar5 = iVar5 + 1;
            local_44 = aiStack_30[aiStack_30[3]] + 1;
            asStack_38[aiStack_30[3]] = asStack_38[aiStack_30[3]] + -1;
          } while (iVar5 < *(int *)(param_1 + 0x1c));
        }
        if ((aiStack_30[3] < 0) || (local_50[aiStack_30[aiStack_30[3]]] != 'C')) {
          FUN_7ff674131d20(0,L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
          FUN_7ff674131110(L"source\\PacketUtil.cpp",0xf8,L"== CRASH == ASSERT CRASH");
          FUN_7ff67413c000("source\\PacketUtil.cpp",0xf8,&DAT_7ff674178378);
        }
        (**(code **)(local_58 + 0x38))(&local_58);
        return 1;
      }
      local_60 = CONCAT44(local_60._4_4_,6);
      local_68 = CONCAT44(local_68._4_4_,iVar4);
      local_70 = L"TakeRankingRewardForGuildJob::Initialize";
      local_78 = L"job context";
      FUN_7ff674131d20(0,L"JobContext.cpp",0x16c6,
                       L"[%s], %s; failed to decompose packet, guildBankItemListCount:%d, maxGuildBankItemListCount:%d"
                      );
    }
  }
  return 0;
}



// ===== sub_83D50  TakeRankingRewardForGuildJob__ReplySuccess  size=1338 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void TakeRankingRewardForGuildJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  short sVar2;
  longlong lVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined1 auStack_188 [32];
  wchar_t *local_168;
  wchar_t *local_160;
  undefined8 local_158;
  int local_150;
  int local_148;
  undefined8 local_140;
  undefined4 local_138;
  undefined8 local_130;
  undefined8 local_128;
  undefined8 local_118;
  undefined2 *local_110;
  longlong local_108;
  longlong local_100;
  longlong local_f8 [2];
  undefined *local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined8 auStack_d0 [3];
  int aiStack_b8 [10];
  int aiStack_90 [18];
  int local_48;
  ulonglong local_38;
  
  local_f8[1] = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_188;
  if (*param_2 == 0) {
    local_158 = 0;
    local_160 = L"TakeRankingRewardForGuildJob::ReplySuccess";
    local_168 = L"job context";
    FUN_7ff674131d20(0,L"JobContext.cpp",0x16db,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p");
    local_160 = (wchar_t *)*param_2;
    local_168 = L"TakeRankingRewardForGuildJob::ReplySuccess";
    FUN_7ff674131110(L"JobContext.cpp",0x16db,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context");
  }
  else {
    local_e8 = &DAT_7ff67417a430;
    local_e0 = 0;
    local_d8 = 0;
    FUN_7ff674096fd0(local_f8 + 2,"hqchhiCihiq;q",0);
    local_e8 = &DAT_7ff67419e9b0;
    aiStack_b8[3] = -1;
    local_48 = -1;
    local_110 = (undefined2 *)0x0;
    local_118 = 0;
    local_108 = 0;
    local_100 = 0;
    lVar3 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
    local_110 = (undefined2 *)(lVar3 + 0x20);
    *local_110 = 2;
    local_150 = (int)*(short *)(param_1 + 0x14);
    local_148 = *(undefined4 *)(param_1 + 0x18);
    local_158 = CONCAT44(local_158._4_4_,(int)*(short *)(param_1 + 0x12));
    local_160 = (wchar_t *)CONCAT44(local_160._4_4_,(int)*(char *)(param_1 + 0x10));
    local_168 = *(wchar_t **)(param_1 + 8);
    local_108 = lVar3;
    local_100 = lVar3;
    sVar2 = FUN_7ff6741323c0(&local_118,local_f8 + 2,6);
    if (sVar2 == 0) {
      local_148 = (int)*(short *)(param_1 + 0x12);
      local_150 = (int)*(char *)(param_1 + 0x10);
      local_128 = *(undefined8 *)(param_1 + 0xb0);
      local_130 = CONCAT44(local_130._4_4_,*(undefined4 *)(param_1 + 0x1c));
      local_138 = *(undefined4 *)(param_1 + 0x18);
      local_158 = *(undefined8 *)(param_1 + 8);
      local_160 = L"TakeRankingRewardForGuildJob::ReplySuccess";
      local_168 = L"job context";
      local_140._0_4_ = (int)*(short *)(param_1 + 0x14);
      FUN_7ff674131d20(0,L"JobContext.cpp",0x16ec,
                       L"== CRASH == [%s], %s; failed to compose take ranking reward for guild ok packet step1, guildId:0x%I64x, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardDataId:%d, guildBankItemListCount:%d, seasonContentsRankingRewardId:0x%I64x"
                      );
      local_148 = (int)*(short *)(param_1 + 0x14);
      local_150 = (int)*(short *)(param_1 + 0x12);
      local_130 = *(undefined8 *)(param_1 + 0xb0);
      local_138 = *(undefined4 *)(param_1 + 0x1c);
      local_140 = CONCAT44(local_140._4_4_,*(undefined4 *)(param_1 + 0x18));
      local_158 = CONCAT44(local_158._4_4_,(int)*(char *)(param_1 + 0x10));
      local_160 = *(wchar_t **)(param_1 + 8);
      local_168 = L"TakeRankingRewardForGuildJob::ReplySuccess";
      FUN_7ff674131110(L"JobContext.cpp",0x16ec,
                       L"== CRASH == [%s], %s; failed to compose take ranking reward for guild ok packet step1, guildId:0x%I64x, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardDataId:%d, guildBankItemListCount:%d, seasonContentsRankingRewardId:0x%I64x"
                       ,L"job context");
    }
    else {
      FUN_7ff67413a200(local_f8 + 2,&local_118);
      iVar5 = 0;
      if (0 < *(int *)(param_1 + 0x1c)) {
        puVar4 = (undefined4 *)(param_1 + 0x28);
        do {
          local_158 = *(undefined8 *)(puVar4 + 2);
          local_160 = (wchar_t *)CONCAT44(local_160._4_4_,*puVar4);
          local_168 = (wchar_t *)CONCAT44(local_168._4_4_,(int)*(short *)(puVar4 + -1));
          sVar2 = FUN_7ff6741323c0(&local_118,local_f8 + 2,4,puVar4[-2]);
          if (sVar2 == 0) {
            lVar3 = (longlong)iVar5;
            local_150 = (int)*(short *)(param_1 + 0x24 + lVar3 * 0x18);
            local_140 = *(undefined8 *)(param_1 + (lVar3 * 3 + 6) * 8);
            local_148 = *(int *)(param_1 + 0x28 + lVar3 * 0x18);
            local_158 = CONCAT44(local_158._4_4_,*(undefined4 *)(param_1 + 0x20 + lVar3 * 0x18));
            local_160 = L"TakeRankingRewardForGuildJob::ReplySuccess";
            local_168 = L"job context";
            FUN_7ff674131d20(0,L"JobContext.cpp",0x16f5,
                             L"[%s], %s; failed to compose take ranking reward for guild ok packet step2, index:%d, itemDataId:%d, itemLevel:%d, itemAmount:%d, quota:%I64d"
                            );
            goto LAB_7ff674104258;
          }
          if (local_48 < 0) {
            local_d8 = CONCAT44(aiStack_b8[aiStack_b8[3]] + 1,(undefined4)local_d8);
          }
          else {
            aiStack_90[(longlong)local_48 * 8] = aiStack_b8[aiStack_b8[3]] + 1;
          }
          *(short *)auStack_d0[aiStack_b8[3]] = *(short *)auStack_d0[aiStack_b8[3]] + 1;
          iVar5 = iVar5 + 1;
          puVar4 = puVar4 + 6;
        } while (iVar5 < *(int *)(param_1 + 0x1c));
      }
      FUN_7ff67413a4d0(local_f8 + 2);
      sVar2 = FUN_7ff6741323c0(&local_118,local_f8 + 2,1,*(undefined8 *)(param_1 + 0xb0));
      if (sVar2 == 0) {
        local_140._0_4_ = (int)*(short *)(param_1 + 0x14);
        local_148 = (int)*(short *)(param_1 + 0x12);
        local_150 = (int)*(char *)(param_1 + 0x10);
        local_128 = *(undefined8 *)(param_1 + 0xb0);
        local_130 = CONCAT44(local_130._4_4_,*(undefined4 *)(param_1 + 0x1c));
        local_138 = *(undefined4 *)(param_1 + 0x18);
        local_158 = *(undefined8 *)(param_1 + 8);
        local_160 = L"TakeRankingRewardForGuildJob::ReplySuccess";
        local_168 = L"job context";
        FUN_7ff674131d20(0,L"JobContext.cpp",0x16ff,
                         L"== CRASH == [%s], %s; failed to compose take ranking reward for guild ok packet step3, guildId:0x%I64x, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardDataId:%d, guildBankItemListCount:%d, seasonContentsRankingRewardId:0x%I64x"
                        );
        local_148 = (int)*(short *)(param_1 + 0x14);
        local_150 = (int)*(short *)(param_1 + 0x12);
        local_130 = *(undefined8 *)(param_1 + 0xb0);
        local_138 = *(undefined4 *)(param_1 + 0x1c);
        local_140 = CONCAT44(local_140._4_4_,*(undefined4 *)(param_1 + 0x18));
        local_158 = CONCAT44(local_158._4_4_,(int)*(char *)(param_1 + 0x10));
        local_160 = *(wchar_t **)(param_1 + 8);
        local_168 = L"TakeRankingRewardForGuildJob::ReplySuccess";
        FUN_7ff674131110(L"JobContext.cpp",0x16ff,
                         L"== CRASH == [%s], %s; failed to compose take ranking reward for guild ok packet step3, guildId:0x%I64x, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardDataId:%d, guildBankItemListCount:%d, seasonContentsRankingRewardId:0x%I64x"
                         ,L"job context");
      }
      else {
        lVar1 = *param_2;
        FUN_7ff674143c80(lVar3,*(undefined8 *)(lVar1 + 0x108),*(undefined8 *)(lVar1 + 0x120));
        local_f8[0] = lVar3;
        (*(code *)0x7ffddd12d780)(lVar1 + 0x18);
        FUN_7ff6741349a0(lVar1,local_f8);
        (*(code *)0x7ffddd12d880)(lVar1 + 0x18);
        local_148 = (int)*(short *)(param_1 + 0x12);
        local_150 = (int)*(char *)(param_1 + 0x10);
        local_128 = *(undefined8 *)(param_1 + 0xb0);
        local_130 = CONCAT44(local_130._4_4_,*(undefined4 *)(param_1 + 0x1c));
        local_138 = *(undefined4 *)(param_1 + 0x18);
        local_140 = CONCAT44(local_140._4_4_,(int)*(short *)(param_1 + 0x14));
        local_158 = *(undefined8 *)(param_1 + 8);
        local_160 = L"TakeRankingRewardForGuildJob::ReplySuccess";
        local_168 = L"job context";
        FUN_7ff674131d20(3,L"JobContext.cpp",0x1704,
                         L"[%s], %s; sent take ranking reward for guild success ack, guildId:0x%I64x, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardDataId:%d, guildBankItemListCount:%d, seasonContentsRankingRewardId:0x%I64x"
                        );
      }
    }
LAB_7ff674104258:
    FUN_7ff674132010(&local_118);
  }
  return;
}



// ===== sub_84290  TakeRankingRewardForGuildJob__ReplyFailure  size=848 =====

void TakeRankingRewardForGuildJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  longlong lVar1;
  short sVar2;
  longlong lVar3;
  longlong local_res10;
  undefined8 in_stack_ffffffffffffff60;
  undefined4 uVar4;
  undefined8 in_stack_ffffffffffffff68;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffff90;
  undefined4 uVar6;
  undefined8 uVar7;
  undefined *local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined2 *local_30;
  longlong local_28;
  longlong local_20;
  
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffff60 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffff68 >> 0x20);
  uVar7 = 0xfffffffffffffffe;
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x170c,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"TakeRankingRewardForGuildJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0x170c,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"TakeRankingRewardForGuildJob::ReplyFailure",*param_2);
  }
  else {
    local_50 = &DAT_7ff67417a430;
    local_48 = 0;
    local_40 = 0;
    FUN_7ff674096fd0(&local_50,"hqchhiE",0);
    local_50 = &DAT_7ff67417a430;
    local_30 = (undefined2 *)0x0;
    local_38 = 0;
    local_28 = 0;
    local_20 = 0;
    lVar3 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
    local_30 = (undefined2 *)(lVar3 + 0x20);
    *local_30 = 2;
    local_28 = lVar3;
    local_20 = lVar3;
    sVar2 = FUN_7ff6741323c0(&local_38,&local_50,6,0x6d,*(undefined8 *)(param_1 + 8),
                             CONCAT44(uVar4,(int)*(char *)(param_1 + 0x10)),
                             CONCAT44(uVar5,(int)*(short *)(param_1 + 0x12)),
                             (int)*(short *)(param_1 + 0x14),*(undefined4 *)(param_1 + 0x18));
    if (sVar2 == 0) {
      FUN_7ff674131d20(0,L"JobContext.cpp",0x171d,
                       L"== CRASH == [%s], %s; failed to compose take ranking reward for guild fail packet, guildId:0x%I64x, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardDataId:%d, guildBankItemListCount:%d, seasonContentsRankingRewardId:0x%I64x, failReason:%d"
                       ,L"job context",L"TakeRankingRewardForGuildJob::ReplyFailure",
                       *(undefined8 *)(param_1 + 8),(int)*(char *)(param_1 + 0x10),
                       (int)*(short *)(param_1 + 0x12),(int)*(short *)(param_1 + 0x14),
                       *(undefined4 *)(param_1 + 0x18),
                       CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x1c)),
                       *(undefined8 *)(param_1 + 0xb0),(int)*param_3,uVar7);
      FUN_7ff674131110(L"JobContext.cpp",0x171d,
                       L"== CRASH == [%s], %s; failed to compose take ranking reward for guild fail packet, guildId:0x%I64x, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardDataId:%d, guildBankItemListCount:%d, seasonContentsRankingRewardId:0x%I64x, failReason:%d"
                       ,L"job context",L"TakeRankingRewardForGuildJob::ReplyFailure",
                       *(undefined8 *)(param_1 + 8),(int)*(char *)(param_1 + 0x10),
                       (int)*(short *)(param_1 + 0x12),(int)*(short *)(param_1 + 0x14),
                       *(undefined4 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x1c),
                       *(undefined8 *)(param_1 + 0xb0),(int)*param_3);
    }
    else {
      lVar1 = *param_2;
      FUN_7ff674143c80(lVar3,*(undefined8 *)(lVar1 + 0x108),*(undefined8 *)(lVar1 + 0x120));
      local_res10 = lVar3;
      (*(code *)0x7ffddd12d780)(lVar1 + 0x18);
      FUN_7ff6741349a0(lVar1,&local_res10);
      (*(code *)0x7ffddd12d880)(lVar1 + 0x18);
      FUN_7ff674131d20(3,L"JobContext.cpp",0x1722,
                       L"[%s], %s; sent take ranking reward for guild failure ack, guildId:0x%I64x, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardDataId:%d, guildBankItemListCount:%d, seasonContentsRankingRewardId:0x%I64x, failReason:%d"
                       ,L"job context",L"TakeRankingRewardForGuildJob::ReplyFailure",
                       *(undefined8 *)(param_1 + 8),(int)*(char *)(param_1 + 0x10),
                       (int)*(short *)(param_1 + 0x12),(int)*(short *)(param_1 + 0x14),
                       *(undefined4 *)(param_1 + 0x18),
                       CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x1c)),
                       *(undefined8 *)(param_1 + 0xb0),(int)*param_3);
    }
    FUN_7ff674132010(&local_38);
  }
  return;
}



// ===== sub_845E0  TakeRankingRewardForGuildJob__verifyParameter  size=372 =====

undefined8 TakeRankingRewardForGuildJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  int iVar1;
  longlong *plVar2;
  longlong lVar3;
  int iVar4;
  
  if ((((*(longlong *)(param_1 + 8) == 0) || (*(char *)(param_1 + 0x10) < '\x01')) ||
      (*(short *)(param_1 + 0x12) < 1)) ||
     (((*(short *)(param_1 + 0x14) < 1 || (*(int *)(param_1 + 0x18) == 0)) ||
      ((iVar1 = *(int *)(param_1 + 0x1c), iVar1 < 0 || (6 < iVar1)))))) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1730,
                     L"[%s], %s; invalid parameter, guildId:0x%I64x, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardDataId:%d, guildBankItemListCount:%d, seasonContentsRankingRewardId:0x%I64x"
                     ,L"job context",L"TakeRankingRewardForGuildJob::verifyParameter",
                     *(longlong *)(param_1 + 8),(int)*(char *)(param_1 + 0x10),
                     (int)*(short *)(param_1 + 0x12),(int)*(short *)(param_1 + 0x14),
                     *(undefined4 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x1c),
                     *(undefined8 *)(param_1 + 0xb0));
    *param_2 = 4;
    return 0;
  }
  iVar4 = 0;
  if (0 < iVar1) {
    plVar2 = (longlong *)(param_1 + 0x30);
    do {
      if (*plVar2 == 0) {
        lVar3 = (longlong)iVar4;
        FUN_7ff674131d20(0,L"JobContext.cpp",0x173e,
                         L"[%s], %s; invalid parameter, index:%d, itemDataId:%d, itemLevel:%d, itemAmount:%d, quota:%I64d"
                         ,L"job context",L"TakeRankingRewardForGuildJob::verifyParameter",iVar4,
                         *(undefined4 *)(param_1 + 0x20 + lVar3 * 0x18),
                         (int)*(short *)(param_1 + 0x24 + lVar3 * 0x18),
                         *(undefined4 *)(param_1 + 0x28 + lVar3 * 0x18),0);
        *param_2 = 4;
        return 0;
      }
      iVar4 = iVar4 + 1;
      plVar2 = plVar2 + 3;
    } while (iVar4 < iVar1);
  }
  return 1;
}



// ===== sub_84760  TakeRankingRewardForGuildJob__handleJob  size=214 =====

undefined8 TakeRankingRewardForGuildJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__TakeRankingRewardForGuild(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x174d,
                     L"[%s], %s; failed to take ranking reward for guild, dbRetValue:%d, guildId:0x%I64x, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardDataId:%d, guildBankItemListCount:%d, seasonContentsRankingRewardId:0x%I64x"
                     ,L"job context",L"TakeRankingRewardForGuildJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),(int)*(char *)(param_1 + 0x10),
                     (int)*(short *)(param_1 + 0x12),(int)*(short *)(param_1 + 0x14),
                     *(undefined4 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x1c),
                     *(undefined8 *)(param_1 + 0xb0));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_84840  ChangeCharacterSexJob__verifyParameter  size=146 =====

undefined8 ChangeCharacterSexJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if ((((*(longlong *)(param_1 + 8) == 0) || (*(longlong *)(param_1 + 0x10) < 1)) ||
      (*(longlong *)(param_1 + 0x18) < 1)) || (*(char *)(param_1 + 0x20) < '\x01')) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x176d,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newSex:%d"
                     ,L"job context",L"ChangeCharacterSexJob::verifyParameter",
                     *(longlong *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),(int)*(char *)(param_1 + 0x20));
    *param_2 = 0xa6;
    return 0;
  }
  return 1;
}



// ===== sub_848E0  ChangeCharacterSexJob__handleJob  size=438 =====

undefined8 ChangeCharacterSexJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  longlong lVar2;
  undefined4 local_res8 [2];
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar3;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar4;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  lVar2 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),*(undefined8 *)(param_1 + 0x18)
                          );
  if (lVar2 != 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1779,
                     L"[%s], %s; character already loaded, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newSex:%d"
                     ,L"job context",L"ChangeCharacterSexJob::handleJob",
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),CONCAT44(uVar4,(int)*(char *)(param_1 + 0x20)))
    ;
    *param_2 = 0xa7;
    FUN_7ff674081210(lVar2,L"JobContext.cpp",0x178a);
    return 0;
  }
  local_res8[0] = 0;
  cVar1 = CacheDB__ChangeCharacterSex(local_res8,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1780,
                     L"[%s], %s; failed to change character sex, dbRetValue:%d, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newSex:%d"
                     ,L"job context",L"ChangeCharacterSexJob::handleJob",
                     CONCAT44(uVar3,local_res8[0]),*(undefined8 *)(param_1 + 8),
                     *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                     (int)*(char *)(param_1 + 0x20));
    *param_2 = 3;
    return 0;
  }
  FUN_7ff674131d20(1,L"JobContext.cpp",0x1785,
                   L"[%s], %s; succeeded to change character sex, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newSex:%d"
                   ,L"job context",L"ChangeCharacterSexJob::handleJob",*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                   CONCAT44(uVar4,(int)*(char *)(param_1 + 0x20)));
  return 1;
}



// ===== sub_84AA0  ChangeCharacterRaceJob__verifyParameter  size=163 =====

undefined8 ChangeCharacterRaceJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if ((((*(longlong *)(param_1 + 8) == 0) || (*(longlong *)(param_1 + 0x10) < 1)) ||
      (*(longlong *)(param_1 + 0x18) < 1)) ||
     ((*(char *)(param_1 + 0x20) < '\x01' || (*(char *)(param_1 + 0x21) < '\x01')))) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x17bd,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newRace:%d, newSex:%d"
                     ,L"job context",L"ChangeCharacterRaceJob::verifyParameter",
                     *(longlong *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),(int)*(char *)(param_1 + 0x20),
                     (int)*(char *)(param_1 + 0x21));
    *param_2 = 0xa9;
    return 0;
  }
  return 1;
}



// ===== sub_84B50  ChangeCharacterRaceJob__handleJob  size=465 =====

undefined8 ChangeCharacterRaceJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  longlong lVar2;
  undefined4 local_res8 [2];
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar3;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar4;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  lVar2 = FUN_7ff674123750(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),*(undefined8 *)(param_1 + 0x18)
                          );
  if (lVar2 != 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x17c9,
                     L"[%s], %s; character already loaded, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newRace:%d, newSex:%d"
                     ,L"job context",L"ChangeCharacterRaceJob::handleJob",
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),CONCAT44(uVar4,(int)*(char *)(param_1 + 0x20)),
                     (int)*(char *)(param_1 + 0x21));
    *param_2 = 0xaa;
    FUN_7ff674081210(lVar2,L"JobContext.cpp",0x17da);
    return 0;
  }
  local_res8[0] = 0;
  cVar1 = CacheDB__ChangeCharacterRace(local_res8,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x17d0,
                     L"[%s], %s; failed to change character race, dbRetValue:%d, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newRace:%d, newSex:%d"
                     ,L"job context",L"ChangeCharacterRaceJob::handleJob",
                     CONCAT44(uVar3,local_res8[0]),*(undefined8 *)(param_1 + 8),
                     *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                     (int)*(char *)(param_1 + 0x20),(int)*(char *)(param_1 + 0x21));
    *param_2 = 3;
    return 0;
  }
  FUN_7ff674131d20(1,L"JobContext.cpp",0x17d5,
                   L"[%s], %s; succeeded to change character race, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newRace:%d, newSex:%d"
                   ,L"job context",L"ChangeCharacterRaceJob::handleJob",*(undefined8 *)(param_1 + 8)
                   ,*(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                   CONCAT44(uVar4,(int)*(char *)(param_1 + 0x20)),(int)*(char *)(param_1 + 0x21));
  return 1;
}



// ===== sub_84EE0  LoadDuelBotTrainingRoomScoreJob__verifyParameter  size=184 =====

ulonglong LoadDuelBotTrainingRoomScoreJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  
  if (*(longlong *)(param_1 + 8) == 0) {
    uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x1823,L"[%s], %s; invalid parameter, pcId:0x%I64X"
                             ,L"job context",L"LoadDuelBotTrainingRoomScoreJob::verifyParameter",0);
    *param_2 = 0xc2;
    return uVar1 & 0xffffffffffffff00;
  }
  if (*(longlong *)(param_1 + 0x10) == *(longlong *)(param_1 + 0x18)) {
    return CONCAT71((int7)((ulonglong)*(longlong *)(param_1 + 0x18) >> 8),1);
  }
  uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x182a,L"[%s], %s; already loaded, pcId:0x%I64X",
                           L"job context",L"LoadDuelBotTrainingRoomScoreJob::verifyParameter",
                           *(longlong *)(param_1 + 8));
  *param_2 = 1;
  return uVar1 & 0xffffffffffffff00;
}



// ===== sub_84FA0  LoadDuelBotTrainingRoomScoreJob__handleJob  size=145 =====

undefined8 LoadDuelBotTrainingRoomScoreJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = FUN_7ff6740c3610(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1836,
                     L"[%s], %s; failed to load duel bot training room score, dbRetValue:%d, pcId:0x%I64X"
                     ,L"job context",L"LoadDuelBotTrainingRoomScoreJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_85220  UpdateDuelBotTrainingRoomScoreJob__Initialize  size=1324 =====

bool UpdateDuelBotTrainingRoomScoreJob__Initialize(longlong param_1,longlong *param_2)

{
  short sVar1;
  char local_res10 [8];
  int local_res18;
  undefined *local_60;
  char *local_58;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1887,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"UpdateDuelBotTrainingRoomScoreJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1887,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"UpdateDuelBotTrainingRoomScoreJob::Initialize",*param_2);
    return false;
  }
  local_58 = "hqqhhQhhcccccccccccccccccccc";
  local_60 = &DAT_7ff67419e9f0;
  local_50 = 0x1c;
  local_4c = 1;
  local_48 = 2;
  local_res10[0] = -1;
  sVar1 = FUN_7ff674132b50(*param_2,&local_60,5,param_1 + 8,(undefined8 *)(param_1 + 0x10),
                           (short *)(param_1 + 0x18),(short *)(param_1 + 0x1a),local_res10);
  if (sVar1 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1891,
                     L"[%s], %s; failed to decompose update duel bot training room score packet",
                     L"job context",L"UpdateDuelBotTrainingRoomScoreJob::Initialize");
    return false;
  }
  sVar1 = FUN_7ff674132b50(*param_2,&local_60,0x16,param_1 + 0x28,param_1 + 0x2a,param_1 + 0x2c,
                           param_1 + 0x2d,param_1 + 0x2e,param_1 + 0x2f,param_1 + 0x30,
                           param_1 + 0x31,param_1 + 0x32,param_1 + 0x33,param_1 + 0x34,
                           param_1 + 0x35,(char *)(param_1 + 0x36),(char *)(param_1 + 0x37),
                           param_1 + 0x38,param_1 + 0x39,param_1 + 0x3a,(char *)(param_1 + 0x3b),
                           (char *)(param_1 + 0x3c),(char *)(param_1 + 0x3d),
                           (char *)(param_1 + 0x3e),(char *)(param_1 + 0x3f));
  if (sVar1 != 0) {
    *(bool *)(param_1 + 0x1c) = local_res10[0] == '\x01';
    local_res18 = (int)*(char *)(param_1 + 0x3f);
    FUN_7ff674131d20(1,L"JobContext.cpp",0x18a8,
                     L"[%s], %s; decomposed packet, pcId:0x%I64X, duelBotTrainingRoomVersion: %d, DuelBotJob: %doppositionDuelBotGrade1_Achievement: %d, oppositionDuelBotGrade1_Reward: %d, oppositionDuelBotGrade2_Achievement: %d, oppositionDuelBotGrade2_Reward: %d, oppositionDuelBotGrade3_Achievement: %d, oppositionDuelBotGrade3_Reward: %d, oppositionDuelBotGrade4_Achievement: %d, oppositionDuelBotGrade4_Reward: %d, oppositionDuelBotGrade5_Achievement: %d, oppositionDuelBotGrade5_Reward: %d, oppositionDuelBotGrade6_Achievement: %d, oppositionDuelBotGrade6_Reward: %d, oppositionDuelBotGrade7_Achievement: %d, oppositionDuelBotGrade7_Reward: %d, oppositionDuelBotGrade8_Achievement: %d, oppositionDuelBotGrade8_Reward: %d, oppositionDuelBotGrade9_Achievement: %d, oppositionDuelBotGrade9_Reward: %d, oppositionDuelBotGrade10_Achievement: %d, oppositionDuelBotGrade10_Reward: %d"
                     ,L"job context",L"UpdateDuelBotTrainingRoomScoreJob::Initialize",
                     *(undefined8 *)(param_1 + 0x10),(int)*(short *)(param_1 + 0x18),
                     (int)*(short *)(param_1 + 0x1a),(int)*(char *)(param_1 + 0x2c),
                     (int)*(char *)(param_1 + 0x2d),(int)*(char *)(param_1 + 0x2e),
                     (int)*(char *)(param_1 + 0x2f),(int)*(char *)(param_1 + 0x30),
                     (int)*(char *)(param_1 + 0x31),(int)*(char *)(param_1 + 0x32),
                     (int)*(char *)(param_1 + 0x33),(int)*(char *)(param_1 + 0x34),
                     (int)*(char *)(param_1 + 0x35),(int)*(char *)(param_1 + 0x36),
                     (int)*(char *)(param_1 + 0x37),(int)*(char *)(param_1 + 0x38),
                     (int)*(char *)(param_1 + 0x39),(int)*(char *)(param_1 + 0x3a),
                     (int)*(char *)(param_1 + 0x3b),(int)*(char *)(param_1 + 0x3c),
                     (int)*(char *)(param_1 + 0x3d),(int)*(char *)(param_1 + 0x3e),local_res18);
  }
  else {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x18a2,
                     L"[%s], %s; failed to decompose update duel bot training room score packet",
                     L"job context",L"UpdateDuelBotTrainingRoomScoreJob::Initialize");
  }
  return sVar1 != 0;
}



// ===== sub_85750  UpdateDuelBotTrainingRoomScoreJob__ReplySuccess  size=546 =====

void UpdateDuelBotTrainingRoomScoreJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x18b0,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateDuelBotTrainingRoomScoreJob::ReplySuccess",0);
    FUN_7ff674131110(L"JobContext.cpp",0x18b0,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateDuelBotTrainingRoomScoreJob::ReplySuccess",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,&DAT_7ff67418cf68,0x11e,*(undefined8 *)(param_1 + 8));
  FUN_7ff674131d20(3,L"JobContext.cpp",0x18b5,
                   L"[%s], %s; sent update duel bot training room score success ack, pcId:0x%I64X, duelBotTrainingRoomVersion: %d, DuelBotJob: %doppositionDuelBotGrade1_Achievement: %d, oppositionDuelBotGrade1_Reward: %d, oppositionDuelBotGrade2_Achievement: %d, oppositionDuelBotGrade2_Reward: %d, oppositionDuelBotGrade3_Achievement: %d, oppositionDuelBotGrade3_Reward: %d, oppositionDuelBotGrade4_Achievement: %d, oppositionDuelBotGrade4_Reward: %d, oppositionDuelBotGrade5_Achievement: %d, oppositionDuelBotGrade5_Reward: %d, oppositionDuelBotGrade6_Achievement: %d, oppositionDuelBotGrade6_Reward: %d, oppositionDuelBotGrade7_Achievement: %d, oppositionDuelBotGrade7_Reward: %d, oppositionDuelBotGrade8_Achievement: %d, oppositionDuelBotGrade8_Reward: %d, oppositionDuelBotGrade9_Achievement: %d, oppositionDuelBotGrade9_Reward: %d, oppositionDuelBotGrade10_Achievement: %d, oppositionDuelBotGrade10_Reward: %d"
                   ,L"job context",L"UpdateDuelBotTrainingRoomScoreJob::ReplySuccess",
                   *(undefined8 *)(param_1 + 0x10),(int)*(short *)(param_1 + 0x18),
                   (int)*(short *)(param_1 + 0x1a),(int)*(char *)(param_1 + 0x2c),
                   (int)*(char *)(param_1 + 0x2d),(int)*(char *)(param_1 + 0x2e),
                   (int)*(char *)(param_1 + 0x2f),(int)*(char *)(param_1 + 0x30),
                   (int)*(char *)(param_1 + 0x31),(int)*(char *)(param_1 + 0x32),
                   (int)*(char *)(param_1 + 0x33),(int)*(char *)(param_1 + 0x34),
                   (int)*(char *)(param_1 + 0x35),(int)*(char *)(param_1 + 0x36),
                   (int)*(char *)(param_1 + 0x37),(int)*(char *)(param_1 + 0x38),
                   (int)*(char *)(param_1 + 0x39),(int)*(char *)(param_1 + 0x3a),
                   (int)*(char *)(param_1 + 0x3b),(int)*(char *)(param_1 + 0x3c),
                   (int)*(char *)(param_1 + 0x3d),(int)*(char *)(param_1 + 0x3e),
                   (int)*(char *)(param_1 + 0x3f));
  return;
}



// ===== sub_85980  UpdateDuelBotTrainingRoomScoreJob__ReplyFailure  size=567 =====

void UpdateDuelBotTrainingRoomScoreJob__ReplyFailure
               (longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x18bb,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateDuelBotTrainingRoomScoreJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0x18bb,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"UpdateDuelBotTrainingRoomScoreJob::ReplyFailure",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,&DAT_7ff67418d0c4,0x11f,*(undefined8 *)(param_1 + 8),(int)*param_3);
  FUN_7ff674131d20(3,L"JobContext.cpp",0x18c0,
                   L"[%s], %s; sent update duel bot training room score failure ack, pcId:0x%I64X, duelBotTrainingRoomVersion: %d, DuelBotJob: %doppositionDuelBotGrade1_Achievement: %d, oppositionDuelBotGrade1_Reward: %d, oppositionDuelBotGrade2_Achievement: %d, oppositionDuelBotGrade2_Reward: %d, oppositionDuelBotGrade3_Achievement: %d, oppositionDuelBotGrade3_Reward: %d, oppositionDuelBotGrade4_Achievement: %d, oppositionDuelBotGrade4_Reward: %d, oppositionDuelBotGrade5_Achievement: %d, oppositionDuelBotGrade5_Reward: %d, oppositionDuelBotGrade6_Achievement: %d, oppositionDuelBotGrade6_Reward: %d, oppositionDuelBotGrade7_Achievement: %d, oppositionDuelBotGrade7_Reward: %d, oppositionDuelBotGrade8_Achievement: %d, oppositionDuelBotGrade8_Reward: %d, oppositionDuelBotGrade9_Achievement: %d, oppositionDuelBotGrade9_Reward: %d, oppositionDuelBotGrade10_Achievement: %d, oppositionDuelBotGrade10_Reward: %d, failReason:%d"
                   ,L"job context",L"UpdateDuelBotTrainingRoomScoreJob::ReplyFailure",
                   *(undefined8 *)(param_1 + 0x10),(int)*(short *)(param_1 + 0x18),
                   (int)*(short *)(param_1 + 0x1a),(int)*(char *)(param_1 + 0x2c),
                   (int)*(char *)(param_1 + 0x2d),(int)*(char *)(param_1 + 0x2e),
                   (int)*(char *)(param_1 + 0x2f),(int)*(char *)(param_1 + 0x30),
                   (int)*(char *)(param_1 + 0x31),(int)*(char *)(param_1 + 0x32),
                   (int)*(char *)(param_1 + 0x33),(int)*(char *)(param_1 + 0x34),
                   (int)*(char *)(param_1 + 0x35),(int)*(char *)(param_1 + 0x36),
                   (int)*(char *)(param_1 + 0x37),(int)*(char *)(param_1 + 0x38),
                   (int)*(char *)(param_1 + 0x39),(int)*(char *)(param_1 + 0x3a),
                   (int)*(char *)(param_1 + 0x3b),(int)*(char *)(param_1 + 0x3c),
                   (int)*(char *)(param_1 + 0x3d),(int)*(char *)(param_1 + 0x3e),
                   (int)*(char *)(param_1 + 0x3f),(int)*param_3);
  return;
}



// ===== sub_85BC0  UpdateDuelBotTrainingRoomScoreJob__verifyParameter  size=503 =====

ulonglong UpdateDuelBotTrainingRoomScoreJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (((*(longlong *)(param_1 + 0x10) == 0) || (*(short *)(param_1 + 0x18) < 0)) ||
     (*(short *)(param_1 + 0x1a) < 0)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x18c9,
                     L"[%s], %s; invalid parameter, pcId:0x%I64X, duelBotTrainingRoomVersion: %d, DuelBotJob: %doppositionDuelBotGrade1_Achievement: %d, oppositionDuelBotGrade1_Reward: %d, oppositionDuelBotGrade2_Achievement: %d, oppositionDuelBotGrade2_Reward: %d, oppositionDuelBotGrade3_Achievement: %d, oppositionDuelBotGrade3_Reward: %d, oppositionDuelBotGrade4_Achievement: %d, oppositionDuelBotGrade4_Reward: %d, oppositionDuelBotGrade5_Achievement: %d, oppositionDuelBotGrade5_Reward: %d, oppositionDuelBotGrade6_Achievement: %d, oppositionDuelBotGrade6_Reward: %d, oppositionDuelBotGrade7_Achievement: %d, oppositionDuelBotGrade7_Reward: %d, oppositionDuelBotGrade8_Achievement: %d, oppositionDuelBotGrade8_Reward: %d, oppositionDuelBotGrade9_Achievement: %d, oppositionDuelBotGrade9_Reward: %d, oppositionDuelBotGrade10_Achievement: %d, oppositionDuelBotGrade10_Reward: %d"
                     ,L"job context",L"UpdateDuelBotTrainingRoomScoreJob::verifyParameter",
                     *(undefined8 *)(param_1 + 0x10),(int)*(short *)(param_1 + 0x18),
                     (int)*(short *)(param_1 + 0x1a),(int)*(char *)(param_1 + 0x2c),
                     (int)*(char *)(param_1 + 0x2d),(int)*(char *)(param_1 + 0x2e),
                     (int)*(char *)(param_1 + 0x2f),(int)*(char *)(param_1 + 0x30),
                     (int)*(char *)(param_1 + 0x31),(int)*(char *)(param_1 + 0x32),
                     (int)*(char *)(param_1 + 0x33),(int)*(char *)(param_1 + 0x34),
                     (int)*(char *)(param_1 + 0x35),(int)*(char *)(param_1 + 0x36),
                     (int)*(char *)(param_1 + 0x37),(int)*(char *)(param_1 + 0x38),
                     (int)*(char *)(param_1 + 0x39),(int)*(char *)(param_1 + 0x3a),
                     (int)*(char *)(param_1 + 0x3b),(int)*(char *)(param_1 + 0x3c),
                     (int)*(char *)(param_1 + 0x3d),(int)*(char *)(param_1 + 0x3e),
                     (int)*(char *)(param_1 + 0x3f));
    *param_2 = 0xc3;
    return (ulonglong)param_2 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)*(longlong *)(param_1 + 0x10) >> 8),1);
}



// ===== sub_85DC0  UpdateDuelBotTrainingRoomScoreJob__handleJob  size=835 =====

undefined8 UpdateDuelBotTrainingRoomScoreJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  undefined8 uVar6;
  wchar_t *pwVar7;
  undefined4 local_res18 [4];
  undefined8 in_stack_fffffffffffffee8;
  undefined4 uVar8;
  undefined8 in_stack_fffffffffffffef0;
  undefined4 uVar9;
  
  uVar9 = (undefined4)((ulonglong)in_stack_fffffffffffffef0 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_fffffffffffffee8 >> 0x20);
  local_res18[0] = 0;
  if (*(char *)(param_1 + 0x1c) == '\0') {
    cVar5 = CacheDB__UpdateDuelBotTrainingRoomScore(local_res18,param_1);
    if (cVar5 != '\0') goto LAB_7ff674105fb8;
    cVar5 = *(char *)(param_1 + 0x3c);
    cVar1 = *(char *)(param_1 + 0x3b);
    cVar2 = *(char *)(param_1 + 0x3f);
    cVar3 = *(char *)(param_1 + 0x3e);
    cVar4 = *(char *)(param_1 + 0x3d);
    uVar6 = 0x18e3;
    pwVar7 = 
    L"[%s], %s; failed to update duel bot training room score, dbRetValue:%d, pcId:0x%I64X, duelBotTrainingRoomVersion: %d, DuelBotJob: %doppositionDuelBotGrade1_Achievement: %d, oppositionDuelBotGrade1_Reward: %d, oppositionDuelBotGrade2_Achievement: %d, oppositionDuelBotGrade2_Reward: %d, oppositionDuelBotGrade3_Achievement: %d, oppositionDuelBotGrade3_Reward: %d, oppositionDuelBotGrade4_Achievement: %d, oppositionDuelBotGrade4_Reward: %d, oppositionDuelBotGrade5_Achievement: %d, oppositionDuelBotGrade5_Reward: %d, oppositionDuelBotGrade6_Achievement: %d, oppositionDuelBotGrade6_Reward: %d, oppositionDuelBotGrade7_Achievement: %d, oppositionDuelBotGrade7_Reward: %d, oppositionDuelBotGrade8_Achievement: %d, oppositionDuelBotGrade8_Reward: %d, oppositionDuelBotGrade9_Achievement: %d, oppositionDuelBotGrade9_Reward: %d, oppositionDuelBotGrade10_Achievement: %d, oppositionDuelBotGrade10_Reward: %d"
    ;
  }
  else {
    cVar5 = CacheDB__InsertDuelBotTrainingRoomScore();
    if (cVar5 != '\0') {
LAB_7ff674105fb8:
      FUN_7ff674131d20(1,L"JobContext.cpp",0x18e9,
                       L"[%s], %s; succeeded to update duel bot training room score, pcId:0x%I64X, duelBotTrainingRoomVersion: %d, DuelBotJob: %doppositionDuelBotGrade1_Achievement: %d, oppositionDuelBotGrade1_Reward: %d, oppositionDuelBotGrade2_Achievement: %d, oppositionDuelBotGrade2_Reward: %d, oppositionDuelBotGrade3_Achievement: %d, oppositionDuelBotGrade3_Reward: %d, oppositionDuelBotGrade4_Achievement: %d, oppositionDuelBotGrade4_Reward: %d, oppositionDuelBotGrade5_Achievement: %d, oppositionDuelBotGrade5_Reward: %d, oppositionDuelBotGrade6_Achievement: %d, oppositionDuelBotGrade6_Reward: %d, oppositionDuelBotGrade7_Achievement: %d, oppositionDuelBotGrade7_Reward: %d, oppositionDuelBotGrade8_Achievement: %d, oppositionDuelBotGrade8_Reward: %d, oppositionDuelBotGrade9_Achievement: %d, oppositionDuelBotGrade9_Reward: %d, oppositionDuelBotGrade10_Achievement: %d, oppositionDuelBotGrade10_Reward: %d"
                       ,L"job context",L"UpdateDuelBotTrainingRoomScoreJob::handleJob",
                       *(undefined8 *)(param_1 + 0x10),
                       CONCAT44(uVar9,(int)*(short *)(param_1 + 0x18)),
                       (int)*(short *)(param_1 + 0x1a),(int)*(char *)(param_1 + 0x2c),
                       (int)*(char *)(param_1 + 0x2d),(int)*(char *)(param_1 + 0x2e),
                       (int)*(char *)(param_1 + 0x2f),(int)*(char *)(param_1 + 0x30),
                       (int)*(char *)(param_1 + 0x31),(int)*(char *)(param_1 + 0x32),
                       (int)*(char *)(param_1 + 0x33),(int)*(char *)(param_1 + 0x34),
                       (int)*(char *)(param_1 + 0x35),(int)*(char *)(param_1 + 0x36),
                       (int)*(char *)(param_1 + 0x37),(int)*(char *)(param_1 + 0x38),
                       (int)*(char *)(param_1 + 0x39),(int)*(char *)(param_1 + 0x3a),
                       (int)*(char *)(param_1 + 0x3b),(int)*(char *)(param_1 + 0x3c),
                       (int)*(char *)(param_1 + 0x3d),(int)*(char *)(param_1 + 0x3e),
                       (int)*(char *)(param_1 + 0x3f));
      return 1;
    }
    cVar5 = *(char *)(param_1 + 0x3c);
    cVar1 = *(char *)(param_1 + 0x3b);
    cVar2 = *(char *)(param_1 + 0x3f);
    cVar3 = *(char *)(param_1 + 0x3e);
    cVar4 = *(char *)(param_1 + 0x3d);
    uVar6 = 0x18da;
    pwVar7 = 
    L"[%s], %s; failed to insert duel bot training room score, dbRetValue:%d, pcId:0x%I64X, duelBotTrainingRoomVersion: %d, DuelBotJob: %doppositionDuelBotGrade1_Achievement: %d, oppositionDuelBotGrade1_Reward: %d, oppositionDuelBotGrade2_Achievement: %d, oppositionDuelBotGrade2_Reward: %d, oppositionDuelBotGrade3_Achievement: %d, oppositionDuelBotGrade3_Reward: %d, oppositionDuelBotGrade4_Achievement: %d, oppositionDuelBotGrade4_Reward: %d, oppositionDuelBotGrade5_Achievement: %d, oppositionDuelBotGrade5_Reward: %d, oppositionDuelBotGrade6_Achievement: %d, oppositionDuelBotGrade6_Reward: %d, oppositionDuelBotGrade7_Achievement: %d, oppositionDuelBotGrade7_Reward: %d, oppositionDuelBotGrade8_Achievement: %d, oppositionDuelBotGrade8_Reward: %d, oppositionDuelBotGrade9_Achievement: %d, oppositionDuelBotGrade9_Reward: %d, oppositionDuelBotGrade10_Achievement: %d, oppositionDuelBotGrade10_Reward: %d"
    ;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",uVar6,pwVar7,L"job context",
                   L"UpdateDuelBotTrainingRoomScoreJob::handleJob",CONCAT44(uVar8,local_res18[0]),
                   *(undefined8 *)(param_1 + 0x10),(int)*(short *)(param_1 + 0x18),
                   (int)*(short *)(param_1 + 0x1a),(int)*(char *)(param_1 + 0x2c),
                   (int)*(char *)(param_1 + 0x2d),(int)*(char *)(param_1 + 0x2e),
                   (int)*(char *)(param_1 + 0x2f),(int)*(char *)(param_1 + 0x30),
                   (int)*(char *)(param_1 + 0x31),(int)*(char *)(param_1 + 0x32),
                   (int)*(char *)(param_1 + 0x33),(int)*(char *)(param_1 + 0x34),
                   (int)*(char *)(param_1 + 0x35),(int)*(char *)(param_1 + 0x36),
                   (int)*(char *)(param_1 + 0x37),(int)*(char *)(param_1 + 0x38),
                   (int)*(char *)(param_1 + 0x39),(int)*(char *)(param_1 + 0x3a),(int)cVar1,
                   (int)cVar5,(int)cVar4,(int)cVar3,(int)cVar2);
  *param_2 = 3;
  return 0;
}



// ===== sub_861E0  LoadIncompletionDuelBotTrainingRoomRewardJob__retryResultSet  size=301 =====

undefined8 LoadIncompletionDuelBotTrainingRoomRewardJob__retryResultSet(longlong param_1)

{
  char cVar1;
  longlong lVar2;
  longlong *plVar3;
  undefined4 local_res10 [2];
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar5;
  undefined8 uVar4;
  undefined8 in_stack_ffffffffffffffd0;
  undefined4 uVar6;
  
  lVar2 = FUN_7ff67410cd80(0xf);
  if (lVar2 == 0) {
    return 0;
  }
  plVar3 = *(longlong **)(param_1 + 0x18);
  if (plVar3 != *(longlong **)(param_1 + 0x20)) {
    do {
      uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffd0 >> 0x20);
      uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
      if (*plVar3 != 0) {
        local_res10[0] = 0;
        cVar1 = CacheDB__RepairPropertyTransaction
                          (local_res10,lVar2,*(undefined8 *)(param_1 + 0x10),0x11,
                           *(undefined8 *)(param_1 + 0x10));
        in_stack_ffffffffffffffc8 = *(undefined8 *)(param_1 + 0x10);
        if (cVar1 == '\0') {
          uVar4 = CONCAT44(uVar5,local_res10[0]);
          in_stack_ffffffffffffffd0 = in_stack_ffffffffffffffc8;
          FUN_7ff674131d20(0,L"JobContext.cpp",0x1912,
                           L"[%s], %s; failed to repair property transaction, dbRetValue:%d, pcId:0x%I64X, transactionType:%d"
                           ,L"job context",
                           L"LoadIncompletionDuelBotTrainingRoomRewardJob::retryResultSet",uVar4,
                           in_stack_ffffffffffffffc8,0x11);
          in_stack_ffffffffffffffc8 = uVar4;
        }
        else {
          in_stack_ffffffffffffffd0 = CONCAT44(uVar6,0x11);
          FUN_7ff674131d20(1,L"JobContext.cpp",0x1915,
                           L"[%s], %s; repaired, pcId:0x%I64X, transactionType:%d",L"job context",
                           L"LoadIncompletionDuelBotTrainingRoomRewardJob::retryResultSet",
                           in_stack_ffffffffffffffc8,in_stack_ffffffffffffffd0);
        }
      }
      plVar3 = plVar3 + 1;
    } while (plVar3 != *(longlong **)(param_1 + 0x20));
  }
  return 1;
}



// ===== sub_86310  LoadIncompletionDuelBotTrainingRoomRewardJob__verifyParameter  size=116 =====

undefined8
LoadIncompletionDuelBotTrainingRoomRewardJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if ((*(longlong *)(param_1 + 8) == 0) || (*(longlong *)(param_1 + 0x10) == 0)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x191f,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X",L"job context",
                     L"LoadIncompletionDuelBotTrainingRoomRewardJob::verifyParameter",
                     *(longlong *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10));
    *param_2 = 199;
    return 0;
  }
  return 1;
}



// ===== sub_86390  LoadIncompletionDuelBotTrainingRoomRewardJob__handleJob  size=181 =====

undefined8
LoadIncompletionDuelBotTrainingRoomRewardJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined8 uVar2;
  wchar_t *pwVar3;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__LoadIncompletionDuelBotTrainingRoomReward(local_res18,param_1);
  if (cVar1 == '\0') {
    pwVar3 = 
    L"[%s], %s; failed to load incompletion duelbot training room reward, dbRetValue:%d, gameTid:0x%I64X, pcId:%I64X"
    ;
    uVar2 = 0x192b;
  }
  else {
    cVar1 = LoadIncompletionDuelBotTrainingRoomRewardJob__retryResultSet(param_1);
    if (cVar1 != '\0') {
      return 1;
    }
    pwVar3 = L"[%s], %s; failed to retry, dbRetValue:%d, gameTid:0x%I64X, pcId:%I64X";
    uVar2 = 0x1931;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",uVar2,pwVar3,L"job context",
                   L"LoadIncompletionDuelBotTrainingRoomRewardJob::handleJob",local_res18[0],
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10));
  *param_2 = 3;
  return 0;
}



// ===== sub_86450  FinishTakeAchievementRewardJob__Initialize  size=354 =====

bool FinishTakeAchievementRewardJob__Initialize(longlong param_1,longlong *param_2)

{
  short sVar1;
  undefined2 local_res10 [4];
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x194b,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"FinishTakeAchievementRewardJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0x194b,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"FinishTakeAchievementRewardJob::Initialize",*param_2);
    return false;
  }
  local_res10[0] = 0;
  sVar1 = FUN_7ff674132ab0(*param_2,"hqqhh",local_res10,(undefined8 *)(param_1 + 0x10),
                           (undefined8 *)(param_1 + 0x18),(short *)(param_1 + 0x20),
                           (short *)(param_1 + 0x22));
  if (sVar1 != 0) {
    FUN_7ff674131d20(1,L"JobContext.cpp",0x1956,
                     L"[%s], %s; decomposed packet, pcDbId:0X%I64X, transactionId:0X%I64X, achievementId:%d, rewardStep:%d"
                     ,L"job context",L"FinishTakeAchievementRewardJob::Initialize",
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x10),
                     (int)*(short *)(param_1 + 0x20),(int)*(short *)(param_1 + 0x22));
  }
  else {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1952,
                     L"[%s], %s; failed to decompose finish take achievement reward packet",
                     L"job context",L"FinishTakeAchievementRewardJob::Initialize");
  }
  return sVar1 != 0;
}



// ===== sub_865C0  FinishTakeAchievementRewardJob__ReplySuccess  size=425 =====

void FinishTakeAchievementRewardJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  short sVar2;
  longlong lVar3;
  longlong local_res8;
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar4;
  undefined8 in_stack_ffffffffffffffa0;
  undefined4 uVar5;
  undefined8 uVar6;
  undefined8 local_30;
  undefined2 *local_28;
  longlong local_20;
  longlong local_18;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffa0 >> 0x20);
  uVar6 = 0xfffffffffffffffe;
  local_28 = (undefined2 *)0x0;
  local_30 = 0;
  local_20 = 0;
  local_18 = 0;
  lVar3 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
  local_28 = (undefined2 *)(lVar3 + 0x20);
  *local_28 = 2;
  local_20 = lVar3;
  local_18 = lVar3;
  sVar2 = FUN_7ff674132300(&local_30,&DAT_7ff6741bff48,0x154,*(undefined8 *)(param_1 + 0x18),
                           CONCAT44(uVar4,(int)*(short *)(param_1 + 0x20)),
                           CONCAT44(uVar5,(int)*(short *)(param_1 + 0x22)));
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1967,
                     L"== CRASH == [%s], %s; failed to compose finish take achievement reward ok packet, pcDbId:0X%I64X, transactionId:0X%I64X, achievementId:%d, rewardStep:%d"
                     ,L"job context",L"FinishTakeAchievementRewardJob::ReplySuccess",
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x10),
                     (int)*(short *)(param_1 + 0x20),(int)*(short *)(param_1 + 0x22),uVar6);
    FUN_7ff674131110(L"JobContext.cpp",0x1967,
                     L"== CRASH == [%s], %s; failed to compose finish take achievement reward ok packet, pcDbId:0X%I64X, transactionId:0X%I64X, achievementId:%d, rewardStep:%d"
                     ,L"job context",L"FinishTakeAchievementRewardJob::ReplySuccess",
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x10),
                     (int)*(short *)(param_1 + 0x20),(int)*(short *)(param_1 + 0x22));
  }
  else {
    lVar1 = *param_2;
    FUN_7ff674143c80(lVar3,*(undefined8 *)(lVar1 + 0x108),*(undefined8 *)(lVar1 + 0x120));
    local_res8 = lVar3;
    (*(code *)0x7ffddd12d780)(lVar1 + 0x18);
    FUN_7ff6741349a0(lVar1,&local_res8);
    (*(code *)0x7ffddd12d880)(lVar1 + 0x18);
  }
  FUN_7ff674132010(&local_30);
  return;
}



// ===== sub_86770  FinishTakeAchievementRewardJob__ReplyFailure  size=437 =====

void FinishTakeAchievementRewardJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  longlong lVar1;
  short sVar2;
  longlong lVar3;
  longlong local_res8;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar4;
  undefined8 in_stack_ffffffffffffff90;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar6;
  undefined8 uVar7;
  undefined8 local_40;
  undefined2 *local_38;
  longlong local_30;
  longlong local_28;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  uVar7 = 0xfffffffffffffffe;
  local_38 = (undefined2 *)0x0;
  local_40 = 0;
  local_30 = 0;
  local_28 = 0;
  lVar3 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
  local_38 = (undefined2 *)(lVar3 + 0x20);
  *local_38 = 2;
  local_30 = lVar3;
  local_28 = lVar3;
  sVar2 = FUN_7ff674132300(&local_40,"hqhhE",0x155,*(undefined8 *)(param_1 + 0x18),
                           CONCAT44(uVar4,(int)*(short *)(param_1 + 0x20)),
                           CONCAT44(uVar5,(int)*(short *)(param_1 + 0x22)),
                           CONCAT44(uVar6,(int)*param_3));
  if (sVar2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x197a,
                     L"== CRASH == [%s], %s; failed to compose finish take achievement reward fail packet, pcDbId:0X%I64X, transactionId:0X%I64X, achievementId:%d, rewardStep:%d"
                     ,L"job context",L"FinishTakeAchievementRewardJob::ReplyFailure",
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x10),
                     (int)*(short *)(param_1 + 0x20),(int)*(short *)(param_1 + 0x22),uVar7);
    FUN_7ff674131110(L"JobContext.cpp",0x197a,
                     L"== CRASH == [%s], %s; failed to compose finish take achievement reward fail packet, pcDbId:0X%I64X, transactionId:0X%I64X, achievementId:%d, rewardStep:%d"
                     ,L"job context",L"FinishTakeAchievementRewardJob::ReplyFailure",
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x10),
                     (int)*(short *)(param_1 + 0x20),(int)*(short *)(param_1 + 0x22));
  }
  else {
    lVar1 = *param_2;
    FUN_7ff674143c80(lVar3,*(undefined8 *)(lVar1 + 0x108),*(undefined8 *)(lVar1 + 0x120));
    local_res8 = lVar3;
    (*(code *)0x7ffddd12d780)(lVar1 + 0x18);
    FUN_7ff6741349a0(lVar1,&local_res8);
    (*(code *)0x7ffddd12d880)(lVar1 + 0x18);
  }
  FUN_7ff674132010(&local_40);
  return;
}



// ===== sub_86930  FinishTakeAchievementRewardJob__verifyParameter  size=139 =====

undefined8 FinishTakeAchievementRewardJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (((*(short *)(param_1 + 0x20) == 0) || (*(short *)(param_1 + 0x22) == 0)) ||
     (*(longlong *)(param_1 + 0x18) == 0)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1984,
                     L"[%s], %s; invalid parameter, achievementId:%d, rewardStep:%d, pcDbId:0x%I64X"
                     ,L"job context",L"FinishTakeAchievementRewardJob::verifyParameter",
                     (int)*(short *)(param_1 + 0x20),(int)*(short *)(param_1 + 0x22),
                     *(undefined8 *)(param_1 + 0x18));
    *param_2 = 0xd2;
    return 0;
  }
  return 1;
}



// ===== sub_869C0  FinishTakeAchievementRewardJob__handleJob  size=184 =====

undefined8 FinishTakeAchievementRewardJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res8 [2];
  
  local_res8[0] = 0;
  cVar1 = CacheDB__UpdateToTakeAchievementReward
                    (local_res8,*(undefined8 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 8),
                     *(undefined8 *)(param_1 + 0x10),1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1990,
                     L"[%s], %s; failed to finish take achievement reward job, dbRetValue:%d, pcDbId:0X%I64X, transactionId:0X%I64X, achievementId:%d, rewardStep:%d"
                     ,L"job context",L"FinishTakeAchievementRewardJob::handleJob",local_res8[0],
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x10),
                     (int)*(short *)(param_1 + 0x20),(int)*(short *)(param_1 + 0x22));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_86B50  LoadIncompletionAchievementRewardJob__retryResultSet  size=339 =====

undefined8 LoadIncompletionAchievementRewardJob__retryResultSet(longlong param_1)

{
  undefined8 *puVar1;
  char cVar2;
  longlong lVar3;
  longlong *plVar4;
  undefined4 local_res10 [2];
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffc0;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar8;
  undefined8 uVar7;
  
  lVar3 = FUN_7ff67410cd80(0x11);
  if (lVar3 == 0) {
    return 0;
  }
  plVar4 = *(longlong **)(param_1 + 0x18);
  if (plVar4 != *(longlong **)(param_1 + 0x20)) {
    do {
      uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffc0 >> 0x20);
      uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
      uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
      puVar1 = (undefined8 *)*plVar4;
      if (puVar1 != (undefined8 *)0x0) {
        local_res10[0] = 0;
        cVar2 = CacheDB__RepairPropertyTransaction
                          (local_res10,lVar3,*(undefined8 *)(param_1 + 0x10),0x13,*puVar1);
        in_stack_ffffffffffffffc8 = *puVar1;
        if (cVar2 == '\0') {
          in_stack_ffffffffffffffc0 = *(undefined8 *)(param_1 + 0x10);
          uVar7 = CONCAT44(uVar8,0x13);
          in_stack_ffffffffffffffb8 = CONCAT44(uVar5,local_res10[0]);
          FUN_7ff674131d20(0,L"JobContext.cpp",0x19bd,
                           L"[%s], %s; failed to repair property transaction, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X"
                           ,L"job context",L"LoadIncompletionAchievementRewardJob::retryResultSet",
                           in_stack_ffffffffffffffb8,in_stack_ffffffffffffffc0,uVar7,
                           in_stack_ffffffffffffffc8);
          in_stack_ffffffffffffffc8 = uVar7;
        }
        else {
          in_stack_ffffffffffffffb8 = *(undefined8 *)(param_1 + 0x10);
          in_stack_ffffffffffffffc0 = CONCAT44(uVar6,0x13);
          FUN_7ff674131d20(1,L"JobContext.cpp",0x19c0,
                           L"[%s], %s; repaired, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X"
                           ,L"job context",L"LoadIncompletionAchievementRewardJob::retryResultSet",
                           in_stack_ffffffffffffffb8,in_stack_ffffffffffffffc0,
                           in_stack_ffffffffffffffc8);
        }
      }
      plVar4 = plVar4 + 1;
    } while (plVar4 != *(longlong **)(param_1 + 0x20));
  }
  return 1;
}



// ===== sub_86CB0  LoadIncompletionAchievementRewardJob__verifyParameter  size=116 =====

undefined8
LoadIncompletionAchievementRewardJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if ((*(longlong *)(param_1 + 8) == 0) || (*(longlong *)(param_1 + 0x10) == 0)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x19ca,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X",L"job context",
                     L"LoadIncompletionAchievementRewardJob::verifyParameter",
                     *(longlong *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10));
    *param_2 = 0xd2;
    return 0;
  }
  return 1;
}



// ===== sub_86D30  LoadIncompletionAchievementRewardJob__handleJob  size=181 =====

undefined8 LoadIncompletionAchievementRewardJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined8 uVar2;
  wchar_t *pwVar3;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__LoadIncompletionAchievementReward(local_res18,param_1);
  if (cVar1 == '\0') {
    pwVar3 = 
    L"[%s], %s; failed to load incompletion achievement reward, dbRetValue:%d, gameTid:0x%I64X, pcId:%I64X"
    ;
    uVar2 = 0x19d6;
  }
  else {
    cVar1 = LoadIncompletionAchievementRewardJob__retryResultSet(param_1);
    if (cVar1 != '\0') {
      return 1;
    }
    pwVar3 = L"[%s], %s; failed to retry, dbRetValue:%d, gameTid:0x%I64X, pcId:%I64X";
    uVar2 = 0x19dc;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",uVar2,pwVar3,L"job context",
                   L"LoadIncompletionAchievementRewardJob::handleJob",local_res18[0],
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10));
  *param_2 = 3;
  return 0;
}



// ===== sub_86EC0  LoadCompletedAchievementRewardJob__verifyParameter  size=102 =====

undefined8 LoadCompletedAchievementRewardJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (*(longlong *)(param_1 + 8) == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x19fb,L"[%s], %s; invalid parameter, pcId:0x%I64X",
                     L"job context",L"LoadCompletedAchievementRewardJob::verifyParameter",0);
    *param_2 = 0xd2;
    return 0;
  }
  return 1;
}



// ===== sub_86F30  LoadCompletedAchievementRewardJob__handleJob  size=145 =====

undefined8 LoadCompletedAchievementRewardJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__LoadCompletedTakeAchievementReward(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1a07,
                     L"[%s], %s; failed to load completed achievement reward, dbRetValue:%d, pcId:%I64X"
                     ,L"job context",L"LoadCompletedAchievementRewardJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_87320  LoadCraftUnionJob__verifyParameter  size=184 =====

ulonglong LoadCraftUnionJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  
  if (*(longlong *)(param_1 + 8) == 0) {
    uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x1a68,L"[%s], %s; invalid parameter, pcId:0x%I64X"
                             ,L"job context",L"LoadCraftUnionJob::verifyParameter",0);
    *param_2 = 0x16;
    return uVar1 & 0xffffffffffffff00;
  }
  if (*(longlong *)(param_1 + 0x10) == *(longlong *)(param_1 + 0x18)) {
    return CONCAT71((int7)((ulonglong)*(longlong *)(param_1 + 0x18) >> 8),1);
  }
  uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x1a6e,L"[%s], %s; already loaded, pcId:0x%I64X",
                           L"job context",L"LoadCraftUnionJob::verifyParameter",
                           *(longlong *)(param_1 + 8));
  *param_2 = 1;
  return uVar1 & 0xffffffffffffff00;
}



// ===== sub_873E0  LoadCraftUnionJob__handleJob  size=145 =====

undefined8 LoadCraftUnionJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = FUN_7ff6740c7080(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1a7a,
                     L"[%s], %s; failed to load craft union, dbRetValue:%d, pcId:0x%I64X",
                     L"job context",L"LoadCraftUnionJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_87480  JoinCraftUnionJob__Initialize  size=393 =====

bool JoinCraftUnionJob__Initialize(longlong param_1,longlong *param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  undefined *local_28;
  char *local_20;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1aa7,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"JoinCraftUnionJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1aa7,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"JoinCraftUnionJob::Initialize",*param_2);
    return false;
  }
  local_20 = "hqqch";
  local_28 = &DAT_7ff67419e9f0;
  local_18 = 5;
  local_14 = 1;
  local_10 = 2;
  sVar3 = FUN_7ff674132b50(*param_2,&local_28,4,(undefined8 *)(param_1 + 8),
                           (undefined8 *)(param_1 + 0x10),(char *)(param_1 + 0x18),
                           (char *)(param_1 + 0x19));
  iVar4 = (int)*(char *)(param_1 + 0x19);
  iVar5 = (int)*(char *)(param_1 + 0x18);
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  uVar2 = *(undefined8 *)(param_1 + 8);
  if (sVar3 != 0) {
    FUN_7ff674131d20(1,L"JobContext.cpp",0x1ab6,
                     L"[%s], %s; initialize ok, tid:0x%I64X, pcId:0x%I64X, unionType:%d, quota:%d",
                     L"job context",L"JoinCraftUnionJob::Initialize",uVar2,uVar1,iVar5,iVar4);
  }
  else {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1ab2,
                     L"[%s], %s; fail to decompose, tid:0x%I64X, pcId:0x%I64X, unionType:%d, quota:%d"
                     ,L"job context",L"JoinCraftUnionJob::Initialize",uVar2,uVar1,iVar5,iVar4);
  }
  return sVar3 != 0;
}



// ===== sub_87610  JoinCraftUnionJob__ReplySuccess  size=284 =====

void JoinCraftUnionJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1abe,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"JoinCraftUnionJob::ReplySuccess",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1abe,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"JoinCraftUnionJob::ReplySuccess",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,&DAT_7ff6741c0b80,0x130,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),(int)*(char *)(param_1 + 0x18));
  FUN_7ff674131d20(1,L"JobContext.cpp",0x1ac4,
                   L"[%s], %s; sent join craft union ok ack, tid:0x%I64X, pcId:0x%I64X, unionType:%d, quota:%d"
                   ,L"job context",L"JoinCraftUnionJob::ReplySuccess",*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),(int)*(char *)(param_1 + 0x18),
                   (int)*(char *)(param_1 + 0x19));
  return;
}



// ===== sub_87730  JoinCraftUnionJob__ReplyFailure  size=302 =====

void JoinCraftUnionJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1acc,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"JoinCraftUnionJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1acc,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"JoinCraftUnionJob::ReplyFailure",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hqqcE",0x131,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),(int)*(char *)(param_1 + 0x18),(int)*param_3);
  FUN_7ff674131d20(1,L"JobContext.cpp",0x1ad2,
                   L"[%s], %s; sent join craft union failure ack, tid:0x%I64X, pcId:0x%I64X, unionType:%d, quota:%d, failReason:%d"
                   ,L"job context",L"JoinCraftUnionJob::ReplyFailure",*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),(int)*(char *)(param_1 + 0x18),
                   (int)*(char *)(param_1 + 0x19),(int)*param_3);
  return;
}



// ===== sub_87860  JoinCraftUnionJob__verifyParameter  size=146 =====

ulonglong JoinCraftUnionJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  
  if ((((*(longlong *)(param_1 + 0x10) == 0) || (*(char *)(param_1 + 0x18) < '\x01')) ||
      ('\t' < *(char *)(param_1 + 0x18))) || (*(char *)(param_1 + 0x19) < '\x01')) {
    uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x1adc,
                             L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X, unionType:%d, quota:%d"
                             ,L"job context",L"JoinCraftUnionJob::verifyParameter",
                             *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                             (int)*(char *)(param_1 + 0x18),(int)*(char *)(param_1 + 0x19));
    *param_2 = 0x16;
    return uVar1 & 0xffffffffffffff00;
  }
  return 1;
}



// ===== sub_87900  JoinCraftUnionJob__handleJob  size=175 =====

undefined8 JoinCraftUnionJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__JoinCraftUnion(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1ae8,
                     L"[%s], %s; failed to join craft union, dbRetValue:%d, tid:0x%I64X, pcId:0x%I64X, unionType:%d, quota:%d"
                     ,L"job context",L"JoinCraftUnionJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     (int)*(char *)(param_1 + 0x18),(int)*(char *)(param_1 + 0x19));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_879C0  LeaveCraftUnionJob__Initialize  size=374 =====

undefined8 LeaveCraftUnionJob__Initialize(longlong param_1,longlong *param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  short sVar3;
  int iVar4;
  undefined *local_28;
  undefined *local_20;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1b06,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"LeaveCraftUnionJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1b06,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"LeaveCraftUnionJob::Initialize",*param_2);
    return 0;
  }
  local_20 = &DAT_7ff6741c0b80;
  local_28 = &DAT_7ff67419e9f0;
  local_18 = 4;
  local_14 = 1;
  local_10 = 2;
  sVar3 = FUN_7ff674132b50(*param_2,&local_28,3,(undefined8 *)(param_1 + 8),
                           (undefined8 *)(param_1 + 0x10),(char *)(param_1 + 0x18));
  iVar4 = (int)*(char *)(param_1 + 0x18);
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  uVar2 = *(undefined8 *)(param_1 + 8);
  if (sVar3 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1b10,
                     L"[%s], %s; fail to decompose, tid:0x%I64X, pcId:0x%I64X, unionType:%d",
                     L"job context",L"LeaveCraftUnionJob::Initialize",uVar2,uVar1,iVar4);
    return 0;
  }
  FUN_7ff674131d20(1,L"JobContext.cpp",0x1b14,
                   L"[%s], %s; initialize ok, tid:0x%I64X, pcId:0x%I64X, unionType:%d",
                   L"job context",L"LeaveCraftUnionJob::Initialize",uVar2,uVar1,iVar4);
  return 1;
}



// ===== sub_87B40  LeaveCraftUnionJob__ReplySuccess  size=276 =====

void LeaveCraftUnionJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1b1c,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"LeaveCraftUnionJob::ReplySuccess",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1b1c,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"LeaveCraftUnionJob::ReplySuccess",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,&DAT_7ff6741c0b80,0x133,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),(int)*(char *)(param_1 + 0x18));
  FUN_7ff674131d20(1,L"JobContext.cpp",0x1b22,
                   L"[%s], %s; sent join craft union ok ack, tid:0x%I64X, pcId:0x%I64X, unionType:%d"
                   ,L"job context",L"LeaveCraftUnionJob::ReplySuccess",*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),(int)*(char *)(param_1 + 0x18));
  return;
}



// ===== sub_87C60  LeaveCraftUnionJob__ReplyFailure  size=294 =====

void LeaveCraftUnionJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1b2a,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"LeaveCraftUnionJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1b2a,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"LeaveCraftUnionJob::ReplyFailure",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hqqcE",0x134,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),(int)*(char *)(param_1 + 0x18),(int)*param_3);
  FUN_7ff674131d20(1,L"JobContext.cpp",0x1b30,
                   L"[%s], %s; sent join craft union failure ack, tid:0x%I64X, pcId:0x%I64X, unionType:%d, failReason:%d"
                   ,L"job context",L"LeaveCraftUnionJob::ReplyFailure",*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),(int)*(char *)(param_1 + 0x18),(int)*param_3);
  return;
}



// ===== sub_87D90  LeaveCraftUnionJob__verifyParameter  size=129 =====

ulonglong LeaveCraftUnionJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  
  if (((*(longlong *)(param_1 + 0x10) == 0) || (*(char *)(param_1 + 0x18) < '\x01')) ||
     ('\t' < *(char *)(param_1 + 0x18))) {
    uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x1b3a,
                             L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X, unionType:%d"
                             ,L"job context",L"LeaveCraftUnionJob::verifyParameter",
                             *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                             (int)*(char *)(param_1 + 0x18));
    *param_2 = 0x16;
    return uVar1 & 0xffffffffffffff00;
  }
  return 1;
}



// ===== sub_87E20  LeaveCraftUnionJob__handleJob  size=162 =====

undefined8 LeaveCraftUnionJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__LeaveCraftUnion(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1b46,
                     L"[%s], %s; failed to laeve craft union, dbRetValue:%d, tid:0x%I64X, pcId:0x%I64X, unionType:%d"
                     ,L"job context",L"LeaveCraftUnionJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     (int)*(char *)(param_1 + 0x18));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_88080  LoadCraftListJob__verifyParameter  size=184 =====

ulonglong LoadCraftListJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  
  if (*(longlong *)(param_1 + 8) == 0) {
    uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x1b7b,L"[%s], %s; invalid parameter, pcId:0x%I64X"
                             ,L"job context",L"LoadCraftListJob::verifyParameter",0);
    *param_2 = 0x16;
    return uVar1 & 0xffffffffffffff00;
  }
  if (*(longlong *)(param_1 + 0x10) == *(longlong *)(param_1 + 0x18)) {
    return CONCAT71((int7)((ulonglong)*(longlong *)(param_1 + 0x18) >> 8),1);
  }
  uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x1b81,L"[%s], %s; already loaded, pcId:0x%I64X",
                           L"job context",L"LoadCraftListJob::verifyParameter",
                           *(longlong *)(param_1 + 8));
  *param_2 = 1;
  return uVar1 & 0xffffffffffffff00;
}



// ===== sub_88140  LoadCraftListJob__handleJob  size=145 =====

undefined8 LoadCraftListJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = FUN_7ff6740c79d0(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1b8d,
                     L"[%s], %s; failed to load registerd craft list, dbRetValue:%d, pcId:0x%I64X",
                     L"job context",L"LoadCraftListJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_88360  AbortCraftJob__Initialize  size=375 =====

undefined8 AbortCraftJob__Initialize(longlong param_1,longlong *param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  short sVar4;
  undefined *local_28;
  undefined *local_20;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1bdf,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"AbortCraftJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1bdf,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"AbortCraftJob::Initialize",*param_2);
    return 0;
  }
  local_20 = &DAT_7ff674179784;
  local_28 = &DAT_7ff67419e9f0;
  local_18 = 4;
  local_14 = 1;
  local_10 = 2;
  sVar4 = FUN_7ff674132b50(*param_2,&local_28,3,(undefined8 *)(param_1 + 8),
                           (undefined8 *)(param_1 + 0x10),(undefined8 *)(param_1 + 0x18));
  uVar1 = *(undefined8 *)(param_1 + 0x18);
  uVar2 = *(undefined8 *)(param_1 + 0x10);
  uVar3 = *(undefined8 *)(param_1 + 8);
  if (sVar4 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1bea,
                     L"[%s], %s; fail to decompose, tid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X",
                     L"job context",L"AbortCraftJob::Initialize",uVar3,uVar2,uVar1);
    return 0;
  }
  FUN_7ff674131d20(1,L"JobContext.cpp",0x1bee,
                   L"[%s], %s; initialize ok, tid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X",
                   L"job context",L"AbortCraftJob::Initialize",uVar3,uVar2,uVar1);
  return 1;
}



// ===== sub_884E0  AbortCraftJob__ReplySuccess  size=276 =====

void AbortCraftJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1bf6,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"AbortCraftJob::ReplySuccess",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1bf6,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"AbortCraftJob::ReplySuccess",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,&DAT_7ff674179784,0x12d,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18));
  FUN_7ff674131d20(1,L"JobContext.cpp",0x1bfc,
                   L"[%s], %s; sent abort craft ok ack, tid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X",
                   L"job context",L"AbortCraftJob::ReplySuccess",*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18));
  return;
}



// ===== sub_88600  AbortCraftJob__ReplyFailure  size=296 =====

void AbortCraftJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1c04,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"AbortCraftJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1c04,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"AbortCraftJob::ReplyFailure",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,"hqqqE",0x12e,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),(int)*param_3);
  FUN_7ff674131d20(1,L"JobContext.cpp",0x1c0a,
                   L"[%s], %s; sent abort craft failure ack, tid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, failReason:%d"
                   ,L"job context",L"AbortCraftJob::ReplyFailure",*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),(int)*param_3);
  return;
}



// ===== sub_88730  AbortCraftJob__verifyParameter  size=125 =====

undefined8 AbortCraftJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if ((*(longlong *)(param_1 + 0x10) == 0) || (*(longlong *)(param_1 + 0x18) == 0)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1c12,
                     L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X",
                     L"job context",L"AbortCraftJob::verifyParameter",*(undefined8 *)(param_1 + 8),
                     *(longlong *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18));
    *param_2 = 4;
    return 0;
  }
  return 1;
}



// ===== sub_887B0  AbortCraftJob__handleJob  size=163 =====

undefined8 AbortCraftJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__AbortCraft(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1c1e,
                     L"[%s], %s; failed to abort craft, dbRetValue:%d, tid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X"
                     ,L"job context",L"AbortCraftJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_88860  RecoverUncompletedCraftJob__Initialize  size=374 =====

undefined8 RecoverUncompletedCraftJob__Initialize(longlong param_1,longlong *param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  short sVar3;
  int iVar4;
  undefined *local_28;
  undefined *local_20;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1c3c,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"RecoverUncompletedCraftJob::Initialize",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1c3c,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"RecoverUncompletedCraftJob::Initialize",*param_2);
    return 0;
  }
  local_20 = &DAT_7ff6741c1b30;
  local_28 = &DAT_7ff67419e9f0;
  local_18 = 4;
  local_14 = 1;
  local_10 = 2;
  sVar3 = FUN_7ff674132b50(*param_2,&local_28,3,(undefined8 *)(param_1 + 8),
                           (undefined8 *)(param_1 + 0x10),(short *)(param_1 + 0x18));
  iVar4 = (int)*(short *)(param_1 + 0x18);
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  uVar2 = *(undefined8 *)(param_1 + 8);
  if (sVar3 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1c47,
                     L"[%s], %s; fail to decompose, tid:0x%I64X, pcId:0x%I64X, maxRewardExp:%d",
                     L"job context",L"RecoverUncompletedCraftJob::Initialize",uVar2,uVar1,iVar4);
    return 0;
  }
  FUN_7ff674131d20(1,L"JobContext.cpp",0x1c4b,
                   L"[%s], %s; initialize ok, tid:0x%I64X, pcId:0x%I64X, maxRewardExp:%d",
                   L"job context",L"RecoverUncompletedCraftJob::Initialize",uVar2,uVar1,iVar4);
  return 1;
}



// ===== sub_889E0  RecoverUncompletedCraftJob__ReplySuccess  size=268 =====

void RecoverUncompletedCraftJob__ReplySuccess(longlong param_1,longlong *param_2)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1c53,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"RecoverUncompletedCraftJob::ReplySuccess",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1c53,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"RecoverUncompletedCraftJob::ReplySuccess",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,&DAT_7ff674179fdc,0x136,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10));
  FUN_7ff674131d20(1,L"JobContext.cpp",0x1c59,
                   L"[%s], %s; sent recover uncompleted craft ok ack, tid:0x%I64X, pcId:0x%I64X, maxRewardExp:%d"
                   ,L"job context",L"RecoverUncompletedCraftJob::ReplySuccess",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   (int)*(short *)(param_1 + 0x18));
  return;
}



// ===== sub_88AF0  RecoverUncompletedCraftJob__ReplyFailure  size=286 =====

void RecoverUncompletedCraftJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  if (*param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1c61,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"RecoverUncompletedCraftJob::ReplyFailure",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1c61,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"job context",
                     L"RecoverUncompletedCraftJob::ReplyFailure",*param_2);
    return;
  }
  FUN_7ff674134520(*param_2,&DAT_7ff674179cd8,0x137,*(undefined8 *)(param_1 + 8),
                   *(undefined8 *)(param_1 + 0x10),(int)*param_3);
  FUN_7ff674131d20(1,L"JobContext.cpp",0x1c67,
                   L"[%s], %s; sent recover uncompleted craft failure ack, tid:0x%I64X, pcId:0x%I64X, maxRewardExp:%d, failReason:%d"
                   ,L"job context",L"RecoverUncompletedCraftJob::ReplyFailure",
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   (int)*(short *)(param_1 + 0x18),(int)*param_3);
  return;
}



// ===== sub_88C10  RecoverUncompletedCraftJob__verifyParameter  size=117 =====

undefined8 RecoverUncompletedCraftJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  if (*(longlong *)(param_1 + 0x10) == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1c6f,
                     L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X, maxRewardExp:%d",
                     L"job context",L"RecoverUncompletedCraftJob::verifyParameter",
                     *(undefined8 *)(param_1 + 8),0,(int)*(short *)(param_1 + 0x18));
    *param_2 = 4;
    return 0;
  }
  return 1;
}



// ===== sub_88C90  RecoverUncompletedCraftJob__handleJob  size=204 =====

undefined8 RecoverUncompletedCraftJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined8 uVar2;
  wchar_t *pwVar3;
  undefined4 local_res8 [2];
  
  local_res8[0] = 0;
  cVar1 = CacheDB__RollbackRegisterCraft(local_res8,*(undefined8 *)(param_1 + 0x10));
  if (cVar1 == '\0') {
    pwVar3 = 
    L"[%s], %s; failed to rollback registration craft, dbRetValue:%d, tid:0x%I64X, pcId:0x%I64X, maxRewardExp:%d"
    ;
    uVar2 = 0x1c7b;
  }
  else {
    cVar1 = CacheDB__RollforwardTakeCraft
                      (local_res8,*(undefined8 *)(param_1 + 0x10),*(undefined2 *)(param_1 + 0x18));
    if (cVar1 != '\0') {
      return 1;
    }
    pwVar3 = 
    L"[%s], %s; failed to rollforward take craft, dbRetValue:%d, tid:0x%I64X, pcId:0x%I64X, maxRewardExp:%d"
    ;
    uVar2 = 0x1c81;
  }
  FUN_7ff674131d20(0,L"JobContext.cpp",uVar2,pwVar3,L"job context",
                   L"RecoverUncompletedCraftJob::handleJob",local_res8[0],
                   *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                   (int)*(short *)(param_1 + 0x18));
  *param_2 = 3;
  return 0;
}



// ===== sub_88F10  Tencent_LoadGuildMemberListJob__pushContext  size=516 =====

ulonglong Tencent_LoadGuildMemberListJob__pushContext(longlong param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  if (((lVar1 == 0) || (*(longlong *)(lVar1 + 0x68) == 0)) || (*(longlong *)(lVar1 + 0x70) == 0)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1cb8,
                     L"== CRASH == [%s], %s; invalid header node, header:0x%p, prev:0x%p, next:0x%p"
                     ,L"job context",L"Tencent_LoadGuildMemberListJob::pushContext",lVar1,
                     *(undefined8 *)(lVar1 + 0x68),*(undefined8 *)(lVar1 + 0x70));
    lVar1 = *(longlong *)(param_1 + 0x10);
    uVar4 = FUN_7ff674131110(L"JobContext.cpp",0x1cb8,
                             L"== CRASH == [%s], %s; invalid header node, header:0x%p, prev:0x%p, next:0x%p"
                             ,L"job context",L"Tencent_LoadGuildMemberListJob::pushContext",lVar1,
                             *(undefined8 *)(lVar1 + 0x68),*(undefined8 *)(lVar1 + 0x70));
    return uVar4 & 0xffffffffffffff00;
  }
  puVar3 = (undefined8 *)
           (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x78,L"JobContext.cpp",0x1cbc);
  if (puVar3 == (undefined8 *)0x0) {
    puVar3 = (undefined8 *)0x0;
  }
  else {
    *puVar3 = &DAT_7ff674187398;
    puVar3[1] = *(undefined8 *)(param_2 + 8);
    *(undefined1 *)(puVar3 + 2) = *(undefined1 *)(param_2 + 0x10);
    *(undefined2 *)((longlong)puVar3 + 0x12) = *(undefined2 *)(param_2 + 0x12);
    *(undefined2 *)((longlong)puVar3 + 0x14) = *(undefined2 *)(param_2 + 0x14);
    *(undefined2 *)((longlong)puVar3 + 0x16) = *(undefined2 *)(param_2 + 0x16);
    puVar3[3] = *(undefined8 *)(param_2 + 0x18);
    puVar3[4] = *(undefined8 *)(param_2 + 0x20);
    puVar3[5] = *(undefined8 *)(param_2 + 0x28);
    puVar3[6] = *(undefined8 *)(param_2 + 0x30);
    puVar3[7] = *(undefined8 *)(param_2 + 0x38);
    puVar3[8] = *(undefined8 *)(param_2 + 0x40);
    puVar3[9] = *(undefined8 *)(param_2 + 0x48);
    puVar3[10] = *(undefined8 *)(param_2 + 0x50);
    *(undefined2 *)(puVar3 + 0xb) = *(undefined2 *)(param_2 + 0x58);
    *(undefined2 *)((longlong)puVar3 + 0x5a) = *(undefined2 *)(param_2 + 0x5a);
    *(undefined1 *)((longlong)puVar3 + 0x5c) = *(undefined1 *)(param_2 + 0x5c);
    *(undefined2 *)((longlong)puVar3 + 0x5e) = *(undefined2 *)(param_2 + 0x5e);
    *puVar3 = &DAT_7ff674187398;
    uVar2 = *(undefined8 *)(param_2 + 0x60);
    puVar3[0xd] = 0;
    puVar3[0xc] = uVar2;
    puVar3[0xe] = 0;
  }
  lVar1 = *(longlong *)(param_1 + 0x10);
  if (*(longlong *)(lVar1 + 0x68) == lVar1) {
    *(undefined8 **)(lVar1 + 0x70) = puVar3;
    puVar3[0xd] = *(undefined8 *)(param_1 + 0x10);
  }
  else {
    *(undefined8 **)(*(longlong *)(lVar1 + 0x68) + 0x70) = puVar3;
    puVar3[0xd] = *(undefined8 *)(*(longlong *)(param_1 + 0x10) + 0x68);
  }
  puVar3[0xe] = *(undefined8 *)(param_1 + 0x10);
  lVar1 = *(longlong *)(param_1 + 0x10);
  *(undefined8 **)(lVar1 + 0x68) = puVar3;
  *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0x18) + 1;
  return CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
}



// ===== sub_89120  Tencent_LoadGuildMemberListJob__ComposeResponsePacket  size=718 =====

undefined8 Tencent_LoadGuildMemberListJob__ComposeResponsePacket(longlong param_1,longlong param_2)

{
  ushort uVar1;
  short sVar2;
  int iVar3;
  ulonglong uVar4;
  longlong lVar5;
  short *psVar6;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar9;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar10;
  
  if (param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1cd4,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"Tencent_LoadGuildMemberListJob::ComposeResponsePacket",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1cd4,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"Tencent_LoadGuildMemberListJob::ComposeResponsePacket",0);
    return 0;
  }
  lVar5 = *(longlong *)(param_1 + 0x10);
  if (((lVar5 == 0) || (*(longlong *)(lVar5 + 0x68) == 0)) || (*(longlong *)(lVar5 + 0x70) == 0)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1cd8,
                     L"== CRASH == [%s], %s; invalid header node, header:0x%p, prev:0x%p, next:0x%p"
                     ,L"job context",L"Tencent_LoadGuildMemberListJob::ComposeResponsePacket",lVar5,
                     *(undefined8 *)(lVar5 + 0x68),*(undefined8 *)(lVar5 + 0x70));
    lVar5 = *(longlong *)(param_1 + 0x10);
    FUN_7ff674131110(L"JobContext.cpp",0x1cd8,
                     L"== CRASH == [%s], %s; invalid header node, header:0x%p, prev:0x%p, next:0x%p"
                     ,L"job context",L"Tencent_LoadGuildMemberListJob::ComposeResponsePacket",lVar5,
                     *(undefined8 *)(lVar5 + 0x68),*(undefined8 *)(lVar5 + 0x70));
    return 0;
  }
  FUN_7ff6740cc460(param_2);
  lVar5 = *(longlong *)(*(longlong *)(param_1 + 0x10) + 0x70);
  if (lVar5 != *(longlong *)(param_1 + 0x10)) {
    do {
      uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
      uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
      uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
      uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
      uVar1 = FUN_7ff6740cc510();
      uVar4 = 0xffffffffffffffff;
      psVar6 = (short *)(lVar5 + 0x18);
      do {
        if (uVar4 == 0) break;
        uVar4 = uVar4 - 1;
        sVar2 = *psVar6;
        psVar6 = psVar6 + 1;
      } while (sVar2 != 0);
      if ((ulonglong)uVar1 <= ~uVar4 * 2 + 0x1c) {
        FUN_7ff674132240(param_2 + 8,param_2 + 0x48);
      }
      in_stack_ffffffffffffffc8 = CONCAT44(uVar10,(int)*(short *)(lVar5 + 0x5a));
      in_stack_ffffffffffffffb8 = CONCAT44(uVar9,(int)*(short *)(lVar5 + 0x16));
      in_stack_ffffffffffffffb0 = CONCAT44(uVar8,(int)*(short *)(lVar5 + 0x14));
      in_stack_ffffffffffffffa8 = CONCAT44(uVar7,(int)*(short *)(lVar5 + 0x12));
      sVar2 = FUN_7ff674097190(param_2,10,*(undefined8 *)(lVar5 + 8),(int)*(char *)(lVar5 + 0x10),
                               in_stack_ffffffffffffffa8,in_stack_ffffffffffffffb0,
                               in_stack_ffffffffffffffb8,(short *)(lVar5 + 0x18),
                               in_stack_ffffffffffffffc8,(int)*(char *)(lVar5 + 0x5c),
                               (int)*(short *)(lVar5 + 0x5e),*(undefined8 *)(lVar5 + 0x60));
      if (sVar2 == 0) {
        FUN_7ff674131d20(0,L"JobContext.cpp",0x1cf6,
                         L"[%s], %s; failed to compose guild member list packet, guildId:0x%I64X, pcId:0x%I64X"
                         ,L"job context",L"Tencent_LoadGuildMemberListJob::ComposeResponsePacket",
                         *(undefined8 *)(param_1 + 8),*(undefined8 *)(lVar5 + 8));
        return 0;
      }
      iVar3 = *(int *)(param_2 + 0x78 + (longlong)*(int *)(param_2 + 0x84) * 4) + 1;
      if (*(int *)(param_2 + 0xe8) < 0) {
        *(int *)(param_2 + 0x5c) = iVar3;
      }
      else {
        *(int *)((longlong)*(int *)(param_2 + 0xe8) * 0x20 + 0xa0 + param_2) = iVar3;
      }
      psVar6 = *(short **)(param_2 + 0x60 + (longlong)*(int *)(param_2 + 0x84) * 8);
      *psVar6 = *psVar6 + 1;
      lVar5 = *(longlong *)(lVar5 + 0x70);
    } while (lVar5 != *(longlong *)(param_1 + 0x10));
  }
  FUN_7ff67413a4d0(param_2 + 0x48);
  return 1;
}



// ===== sub_893F0  Tencent_LoadGuildMemberListJob__verifyParameter  size=295 =====

ulonglong Tencent_LoadGuildMemberListJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  undefined4 uVar2;
  
  if (*(int *)(DAT_7ff6742205a0 + 0x730) != 1) {
    uVar2 = 0x7ff6;
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1d05,
                     L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",L"job context",
                     L"Tencent_LoadGuildMemberListJob::verifyParameter",
                     *(int *)(DAT_7ff6742205a0 + 0x730));
    uVar1 = FUN_7ff674131110(L"JobContext.cpp",0x1d05,
                             L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",
                             L"job context",L"Tencent_LoadGuildMemberListJob::verifyParameter",
                             CONCAT44(uVar2,*(undefined4 *)(DAT_7ff6742205a0 + 0x730)));
    *param_2 = 2;
    return uVar1 & 0xffffffffffffff00;
  }
  if (*(longlong *)(param_1 + 8) < 1) {
    uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x1d0c,
                             L"[%s], %s; invalid parameter, guildId:0x%I64X, loadedGuildMemberCount:%d"
                             ,L"job context",L"Tencent_LoadGuildMemberListJob::verifyParameter",
                             *(longlong *)(param_1 + 8),*(undefined4 *)(param_1 + 0x18));
    *param_2 = 0xc9;
    return uVar1 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)DAT_7ff6742205a0 >> 8),1);
}



// ===== sub_89520  Tencent_LoadGuildMemberListJob__handleJob  size=152 =====

undefined8 Tencent_LoadGuildMemberListJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__Tencent_LoadGuildMemberList(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1d18,
                     L"[%s], %s; failed to load guild member list, dbRetValue:%d, guildId:0x%I64X, loadedGuildMemberCount:%d"
                     ,L"job context",L"Tencent_LoadGuildMemberListJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined4 *)(param_1 + 0x18));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_89690  Tencent_LoadQQGroupMemberListJob__pushContext  size=372 =====

ulonglong Tencent_LoadQQGroupMemberListJob__pushContext(longlong param_1,undefined8 *param_2)

{
  longlong lVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  if (((lVar1 == 0) || (*(longlong *)(lVar1 + 0x20) == 0)) || (*(longlong *)(lVar1 + 0x28) == 0)) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1d4e,
                     L"== CRASH == [%s], %s; invalid header node, header:0x%p, prev:0x%p, next:0x%p"
                     ,L"job context",L"Tencent_LoadQQGroupMemberListJob::pushContext",lVar1,
                     *(undefined8 *)(lVar1 + 0x20),*(undefined8 *)(lVar1 + 0x28));
    lVar1 = *(longlong *)(param_1 + 0x10);
    uVar4 = FUN_7ff674131110(L"JobContext.cpp",0x1d4e,
                             L"== CRASH == [%s], %s; invalid header node, header:0x%p, prev:0x%p, next:0x%p"
                             ,L"job context",L"Tencent_LoadQQGroupMemberListJob::pushContext",lVar1,
                             *(undefined8 *)(lVar1 + 0x20),*(undefined8 *)(lVar1 + 0x28));
    return uVar4 & 0xffffffffffffff00;
  }
  puVar3 = (undefined8 *)
           (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x30,L"JobContext.cpp",0x1d52);
  if (puVar3 == (undefined8 *)0x0) {
    puVar3 = (undefined8 *)0x0;
  }
  else {
    *puVar3 = *param_2;
    puVar3[1] = param_2[1];
    puVar3[2] = param_2[2];
    uVar2 = param_2[3];
    puVar3[4] = 0;
    puVar3[3] = uVar2;
    puVar3[5] = 0;
  }
  lVar1 = *(longlong *)(param_1 + 0x10);
  if (*(longlong *)(lVar1 + 0x20) == lVar1) {
    *(undefined8 **)(lVar1 + 0x28) = puVar3;
    puVar3[4] = *(undefined8 *)(param_1 + 0x10);
  }
  else {
    *(undefined8 **)(*(longlong *)(lVar1 + 0x20) + 0x28) = puVar3;
    puVar3[4] = *(undefined8 *)(*(longlong *)(param_1 + 0x10) + 0x20);
  }
  puVar3[5] = *(undefined8 *)(param_1 + 0x10);
  lVar1 = *(longlong *)(param_1 + 0x10);
  *(undefined8 **)(lVar1 + 0x20) = puVar3;
  *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0x18) + 1;
  return CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
}



// ===== sub_89810  Tencent_LoadQQGroupMemberListJob__ComposeResponsePacket  size=600 =====

undefined8
Tencent_LoadQQGroupMemberListJob__ComposeResponsePacket(longlong param_1,longlong param_2)

{
  longlong lVar1;
  short *psVar2;
  ushort uVar3;
  short sVar4;
  int iVar5;
  undefined8 *puVar6;
  undefined8 in_stack_ffffffffffffffd0;
  undefined4 uVar7;
  
  if (param_2 == 0) {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1d6b,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"Tencent_LoadQQGroupMemberListJob::ComposeResponsePacket",0);
    FUN_7ff674131110(L"JobContext.cpp",0x1d6b,
                     L"== CRASH == [%s], %s; invalid parameter, packet:0x%p",L"job context",
                     L"Tencent_LoadQQGroupMemberListJob::ComposeResponsePacket",0);
  }
  else {
    lVar1 = *(longlong *)(param_1 + 0x10);
    if (((lVar1 != 0) && (*(longlong *)(lVar1 + 0x20) != 0)) && (*(longlong *)(lVar1 + 0x28) != 0))
    {
      FUN_7ff6740cc460(param_2);
      puVar6 = (undefined8 *)(*(undefined8 **)(param_1 + 0x10))[5];
      if (puVar6 != *(undefined8 **)(param_1 + 0x10)) {
        do {
          uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffd0 >> 0x20);
          uVar3 = FUN_7ff6740cc510(param_2);
          if (uVar3 < 0x1a) {
            FUN_7ff674132240(param_2 + 8,param_2 + 0x48);
          }
          in_stack_ffffffffffffffd0 = CONCAT44(uVar7,(int)*(char *)(puVar6 + 3));
          sVar4 = FUN_7ff674097190(param_2,4,*puVar6,puVar6[1],puVar6[2],in_stack_ffffffffffffffd0);
          if (sVar4 == 0) {
            FUN_7ff674131d20(0,L"JobContext.cpp",0x1d81,
                             L"[%s], %s; failed to compose qq group member list packet, guildId:0x%I64X, qqGroupId:0x%I64X, pcId:0x%I64X, qqId:0x%I64X"
                             ,L"job context",
                             L"Tencent_LoadQQGroupMemberListJob::ComposeResponsePacket",
                             *(undefined8 *)(param_1 + 8),*puVar6,puVar6[1],puVar6[2]);
            return 0;
          }
          iVar5 = *(int *)(param_2 + 0x78 + (longlong)*(int *)(param_2 + 0x84) * 4) + 1;
          if (*(int *)(param_2 + 0xe8) < 0) {
            *(int *)(param_2 + 0x5c) = iVar5;
          }
          else {
            *(int *)((longlong)*(int *)(param_2 + 0xe8) * 0x20 + 0xa0 + param_2) = iVar5;
          }
          psVar2 = *(short **)(param_2 + 0x60 + (longlong)*(int *)(param_2 + 0x84) * 8);
          *psVar2 = *psVar2 + 1;
          puVar6 = (undefined8 *)puVar6[5];
        } while (puVar6 != *(undefined8 **)(param_1 + 0x10));
      }
      FUN_7ff67413a4d0(param_2 + 0x48);
      return 1;
    }
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1d6f,
                     L"== CRASH == [%s], %s; invalid header node, header:0x%p, prev:0x%p, next:0x%p"
                     ,L"job context",L"Tencent_LoadQQGroupMemberListJob::ComposeResponsePacket",
                     lVar1,*(undefined8 *)(lVar1 + 0x20),*(undefined8 *)(lVar1 + 0x28));
    lVar1 = *(longlong *)(param_1 + 0x10);
    FUN_7ff674131110(L"JobContext.cpp",0x1d6f,
                     L"== CRASH == [%s], %s; invalid header node, header:0x%p, prev:0x%p, next:0x%p"
                     ,L"job context",L"Tencent_LoadQQGroupMemberListJob::ComposeResponsePacket",
                     lVar1,*(undefined8 *)(lVar1 + 0x20),*(undefined8 *)(lVar1 + 0x28));
  }
  return 0;
}



// ===== sub_89A70  Tencent_LoadQQGroupMemberListJob__verifyParameter  size=295 =====

ulonglong Tencent_LoadQQGroupMemberListJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  undefined4 uVar2;
  
  if (*(int *)(DAT_7ff6742205a0 + 0x730) != 1) {
    uVar2 = 0x7ff6;
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1d90,
                     L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",L"job context",
                     L"Tencent_LoadQQGroupMemberListJob::verifyParameter",
                     *(int *)(DAT_7ff6742205a0 + 0x730));
    uVar1 = FUN_7ff674131110(L"JobContext.cpp",0x1d90,
                             L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",
                             L"job context",L"Tencent_LoadQQGroupMemberListJob::verifyParameter",
                             CONCAT44(uVar2,*(undefined4 *)(DAT_7ff6742205a0 + 0x730)));
    *param_2 = 2;
    return uVar1 & 0xffffffffffffff00;
  }
  if (*(longlong *)(param_1 + 8) < 1) {
    uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x1d97,
                             L"[%s], %s; invalid parameter, guildId:0x%I64X, loadedQQGroupMemberCount:%d"
                             ,L"job context",L"Tencent_LoadQQGroupMemberListJob::verifyParameter",
                             *(longlong *)(param_1 + 8),*(undefined4 *)(param_1 + 0x18));
    *param_2 = 0xca;
    return uVar1 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)DAT_7ff6742205a0 >> 8),1);
}



// ===== sub_89BA0  Tencent_LoadQQGroupMemberListJob__handleJob  size=152 =====

undefined8 Tencent_LoadQQGroupMemberListJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = FUN_7ff6740cafc0(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1da3,
                     L"[%s], %s; failed to load qq group member list, dbRetValue:%d, guildId:0x%I64X, loadedQQGroupMemberCount:%d"
                     ,L"job context",L"Tencent_LoadQQGroupMemberListJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined4 *)(param_1 + 0x18));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_89C40  Tencent_RetrieveCharacterInfoJob__verifyParameter  size=322 =====

ulonglong Tencent_RetrieveCharacterInfoJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  short sVar1;
  ulonglong uVar2;
  longlong lVar3;
  short *psVar4;
  undefined4 uVar5;
  
  if (*(int *)(DAT_7ff6742205a0 + 0x730) != 1) {
    uVar5 = 0x7ff6;
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1dc1,
                     L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",L"job context",
                     L"Tencent_RetrieveCharacterInfoJob::verifyParameter",
                     *(int *)(DAT_7ff6742205a0 + 0x730));
    uVar2 = FUN_7ff674131110(L"JobContext.cpp",0x1dc1,
                             L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",
                             L"job context",L"Tencent_RetrieveCharacterInfoJob::verifyParameter",
                             CONCAT44(uVar5,*(undefined4 *)(DAT_7ff6742205a0 + 0x730)));
    *param_2 = 2;
    return uVar2 & 0xffffffffffffff00;
  }
  lVar3 = -1;
  psVar4 = (short *)(param_1 + 0x10);
  do {
    if (lVar3 == 0) break;
    lVar3 = lVar3 + -1;
    sVar1 = *psVar4;
    psVar4 = psVar4 + 1;
  } while (sVar1 != 0);
  if (lVar3 == -2) {
    uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0x1dc8,
                             L"[%s], %s; invalid parameter, gameTid:0x%I64X, characterName:%s, pcId:0x%I64X, qqId:0x%I64X"
                             ,L"job context",L"Tencent_RetrieveCharacterInfoJob::verifyParameter",
                             *(undefined8 *)(param_1 + 8),(short *)(param_1 + 0x10),
                             *(undefined8 *)(param_1 + 0x58),*(undefined8 *)(param_1 + 0x60));
    *param_2 = 0xcb;
    return uVar2 & 0xffffffffffffff00;
  }
  return 1;
}



// ===== sub_89D90  Tencent_RetrieveCharacterInfoJob__handleJob  size=205 =====

undefined8 Tencent_RetrieveCharacterInfoJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__Tencent_RetrieveCharacterInfo(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1dd4,
                     L"[%s], %s; failed to retrieve character info, dbRetValue:%d, gameTid:0x%I64X, characterName:%s, pcId:0x%I64X, qqId:0x%I64X"
                     ,L"job context",L"Tencent_RetrieveCharacterInfoJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),param_1 + 0x10,*(undefined8 *)(param_1 + 0x58),
                     *(undefined8 *)(param_1 + 0x60));
    *param_2 = 3;
    return 0;
  }
  if (*(char *)(param_1 + 0x904) == '\0') {
    *param_2 = 0xcc;
    return 0;
  }
  return 1;
}



// ===== sub_89E60  Tencent_CreateGuildJob__verifyParameter  size=442 =====

ulonglong Tencent_CreateGuildJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  short sVar1;
  ulonglong uVar2;
  longlong lVar3;
  undefined2 uVar4;
  short *psVar5;
  undefined4 uVar6;
  
  if (*(int *)(DAT_7ff6742205a0 + 0x730) == 1) {
    if (((0 < *(longlong *)(param_1 + 0x10)) && ('\0' < *(char *)(param_1 + 0x18))) &&
       ('\0' < *(char *)(param_1 + 0x19))) {
      lVar3 = -1;
      psVar5 = (short *)(param_1 + 0x1a);
      do {
        if (lVar3 == 0) break;
        lVar3 = lVar3 + -1;
        sVar1 = *psVar5;
        psVar5 = psVar5 + 1;
      } while (sVar1 != 0);
      if ((lVar3 != -2) && (0 < *(longlong *)(param_1 + 0x60))) {
        lVar3 = -1;
        psVar5 = (short *)(param_1 + 0x1b8);
        do {
          if (lVar3 == 0) break;
          lVar3 = lVar3 + -1;
          sVar1 = *psVar5;
          psVar5 = psVar5 + 1;
        } while (sVar1 != 0);
        if (lVar3 != -2) {
          return 1;
        }
      }
    }
    uVar2 = FUN_7ff674131d20(0,L"JobContext.cpp",0x1dfd,
                             L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, guildType:%d, faction:%d, guildName:%s, guildLeaderPcId:0x%I64X, guildLeaderName:%s, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d, qqId:0x%I64X"
                             ,L"job context",L"Tencent_CreateGuildJob::verifyParameter",
                             *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                             (int)*(char *)(param_1 + 0x18),(int)*(char *)(param_1 + 0x19),
                             param_1 + 0x1a,*(undefined8 *)(param_1 + 0x60),param_1 + 0x1b8,
                             *(undefined4 *)(param_1 + 0x18c),*(undefined4 *)(param_1 + 400),
                             *(undefined4 *)(param_1 + 0x194),*(undefined4 *)(param_1 + 0x198),
                             *(undefined8 *)(param_1 + 0x200));
    uVar4 = 0xcd;
  }
  else {
    uVar6 = 0x7ff6;
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1df1,
                     L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",L"job context",
                     L"Tencent_CreateGuildJob::verifyParameter",*(int *)(DAT_7ff6742205a0 + 0x730));
    uVar2 = FUN_7ff674131110(L"JobContext.cpp",0x1df1,
                             L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",
                             L"job context",L"Tencent_CreateGuildJob::verifyParameter",
                             CONCAT44(uVar6,*(undefined4 *)(DAT_7ff6742205a0 + 0x730)));
    uVar4 = 2;
  }
  *param_2 = uVar4;
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_8A020  Tencent_CreateGuildJob__handleJob  size=287 =====

undefined8 Tencent_CreateGuildJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__CreateGuild(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1e09,
                     L"[%s], %s; failed to create guild, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, guildType:%d, faction:%d, guildName:%s, guildLeaderPcId:0x%I64X, guildLeaderName:%s, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d, qqId:0x%I64X"
                     ,L"job context",L"Tencent_CreateGuildJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     (int)*(char *)(param_1 + 0x18),(int)*(char *)(param_1 + 0x19),param_1 + 0x1a,
                     *(undefined8 *)(param_1 + 0x60),param_1 + 0x1b8,
                     *(undefined4 *)(param_1 + 0x18c),*(undefined4 *)(param_1 + 400),
                     *(undefined4 *)(param_1 + 0x194),*(undefined4 *)(param_1 + 0x198),
                     *(undefined8 *)(param_1 + 0x200));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_8A140  Tencent_JoinGuildJob__verifyParameter  size=332 =====

ulonglong Tencent_JoinGuildJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  
  if (*(int *)(DAT_7ff6742205a0 + 0x730) == 1) {
    if ((((0 < *(longlong *)(param_1 + 0x10)) && (0 < *(longlong *)(param_1 + 0x18))) &&
        ('\0' < *(char *)(param_1 + 0x20))) && ('\0' < *(char *)(param_1 + 0x21))) {
      return CONCAT71((int7)((ulonglong)DAT_7ff6742205a0 >> 8),1);
    }
    uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x1e2b,
                             L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d, joinType:%d, qqId:0x%I64X"
                             ,L"job context",L"Tencent_JoinGuildJob::verifyParameter",
                             *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                             *(undefined8 *)(param_1 + 0x18),(int)*(char *)(param_1 + 0x20),
                             (int)*(char *)(param_1 + 0x21),*(undefined8 *)(param_1 + 0x28));
    uVar2 = 0xce;
  }
  else {
    uVar3 = 0x7ff6;
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1e21,
                     L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",L"job context",
                     L"Tencent_JoinGuildJob::verifyParameter",*(int *)(DAT_7ff6742205a0 + 0x730));
    uVar1 = FUN_7ff674131110(L"JobContext.cpp",0x1e21,
                             L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",
                             L"job context",L"Tencent_JoinGuildJob::verifyParameter",
                             CONCAT44(uVar3,*(undefined4 *)(DAT_7ff6742205a0 + 0x730)));
    uVar2 = 2;
  }
  *param_2 = uVar2;
  return uVar1 & 0xffffffffffffff00;
}



// ===== sub_8A290  Tencent_JoinGuildJob__handleJob  size=205 =====

undefined8 Tencent_JoinGuildJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__JoinGuild(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1e37,
                     L"[%s], %s; failed to join guild, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d, joinType:%d, qqId:0x%I64X"
                     ,L"job context",L"Tencent_JoinGuildJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),(int)*(char *)(param_1 + 0x20),
                     (int)*(char *)(param_1 + 0x21),*(undefined8 *)(param_1 + 0x28));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_8A360  Tencent_LinkQQGroupJob__verifyParameter  size=308 =====

ulonglong Tencent_LinkQQGroupJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  
  if (*(int *)(DAT_7ff6742205a0 + 0x730) == 1) {
    if ((0 < *(longlong *)(param_1 + 0x10)) && (0 < *(longlong *)(param_1 + 0x18))) {
      return CONCAT71((int7)((ulonglong)DAT_7ff6742205a0 >> 8),1);
    }
    uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x1e5b,
                             L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, qqGroupId:0x%I64X, linkReason:%d"
                             ,L"job context",L"Tencent_LinkQQGroupJob::verifyParameter",
                             *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                             *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                             (int)*(char *)(param_1 + 0x28));
    uVar2 = 0xcf;
  }
  else {
    uVar3 = 0x7ff6;
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1e53,
                     L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",L"job context",
                     L"Tencent_LinkQQGroupJob::verifyParameter",*(int *)(DAT_7ff6742205a0 + 0x730));
    uVar1 = FUN_7ff674131110(L"JobContext.cpp",0x1e53,
                             L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",
                             L"job context",L"Tencent_LinkQQGroupJob::verifyParameter",
                             CONCAT44(uVar3,*(undefined4 *)(DAT_7ff6742205a0 + 0x730)));
    uVar2 = 2;
  }
  *param_2 = uVar2;
  return uVar1 & 0xffffffffffffff00;
}



// ===== sub_8A4A0  Tencent_LinkQQGroupJob__handleJob  size=187 =====

undefined8 Tencent_LinkQQGroupJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__Tencent_LinkQQGroup(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1e67,
                     L"[%s], %s; failed to link qq group, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, qqGroupId:0x%I64X, linkReason:%d"
                     ,L"job context",L"Tencent_LinkQQGroupJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                     (int)*(char *)(param_1 + 0x28));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_8A560  Tencent_UnlinkQQGroupJob__verifyParameter  size=297 =====

ulonglong Tencent_UnlinkQQGroupJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  
  if (*(int *)(DAT_7ff6742205a0 + 0x730) == 1) {
    if ((0 < *(longlong *)(param_1 + 0x10)) && (0 < *(longlong *)(param_1 + 0x18))) {
      return CONCAT71((int7)((ulonglong)DAT_7ff6742205a0 >> 8),1);
    }
    uVar1 = FUN_7ff674131d20(0,L"JobContext.cpp",0x1e8a,
                             L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, qqGroupId:0x%I64X"
                             ,L"job context",L"Tencent_UnlinkQQGroupJob::verifyParameter",
                             *(undefined8 *)(param_1 + 8),*(longlong *)(param_1 + 0x10),
                             *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20));
    uVar2 = 0xd0;
  }
  else {
    uVar3 = 0x7ff6;
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1e82,
                     L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",L"job context",
                     L"Tencent_UnlinkQQGroupJob::verifyParameter",*(int *)(DAT_7ff6742205a0 + 0x730)
                    );
    uVar1 = FUN_7ff674131110(L"JobContext.cpp",0x1e82,
                             L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",
                             L"job context",L"Tencent_UnlinkQQGroupJob::verifyParameter",
                             CONCAT44(uVar3,*(undefined4 *)(DAT_7ff6742205a0 + 0x730)));
    uVar2 = 2;
  }
  *param_2 = uVar2;
  return uVar1 & 0xffffffffffffff00;
}



// ===== sub_8A690  Tencent_UnlinkQQGroupJob__handleJob  size=175 =====

undefined8 Tencent_UnlinkQQGroupJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__Tencent_UnlinkQQGroup(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1e96,
                     L"[%s], %s; failed to unlink qq group, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, qqGroupId:0x%I64X"
                     ,L"job context",L"Tencent_UnlinkQQGroupJob::handleJob",local_res18[0],
                     *(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_8A740  Tencent_ChangeQQMessageSubscriptionJob__verifyParameter  size=182 =====

ulonglong Tencent_ChangeQQMessageSubscriptionJob__verifyParameter
                    (undefined8 param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  undefined4 uVar2;
  
  if (*(int *)(DAT_7ff6742205a0 + 0x730) == 1) {
    return CONCAT71((int7)((ulonglong)DAT_7ff6742205a0 >> 8),1);
  }
  uVar2 = 0x7ff6;
  FUN_7ff674131d20(0,L"JobContext.cpp",0x1eb2,
                   L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",L"job context",
                   L"Tencent_ChangeQQMessageSubscriptionJob::verifyParameter",
                   *(int *)(DAT_7ff6742205a0 + 0x730));
  uVar1 = FUN_7ff674131110(L"JobContext.cpp",0x1eb2,
                           L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",
                           L"job context",L"Tencent_ChangeQQMessageSubscriptionJob::verifyParameter"
                           ,CONCAT44(uVar2,*(undefined4 *)(DAT_7ff6742205a0 + 0x730)));
  *param_2 = 2;
  return uVar1 & 0xffffffffffffff00;
}



// ===== sub_8A800  Tencent_ChangeQQMessageSubscriptionJob__handleJob  size=189 =====

undefined8 Tencent_ChangeQQMessageSubscriptionJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined4 local_res18 [4];
  
  local_res18[0] = 0;
  cVar1 = CacheDB__Tencent_ChangeQQMessageSubscription(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"JobContext.cpp",0x1ec1,
                     L"[%s], %s; failed to change qq message subscription, dbRetValue:%d, gameTid:0x%I64X, qqId:0x%I64X, qqGroupId:0x%I64X, messageSubscription:%d, guildId:0x%I64X"
                     ,L"job context",L"Tencent_ChangeQQMessageSubscriptionJob::handleJob",
                     local_res18[0],*(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x10),
                     *(undefined8 *)(param_1 + 0x18),(int)*(char *)(param_1 + 0x20),
                     *(undefined8 *)(param_1 + 0x28));
    *param_2 = 3;
    return 0;
  }
  return 1;
}



// ===== sub_8D560  PropertyTransactionSync__Sync  size=295 =====

void PropertyTransactionSync__Sync(longlong *param_1)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  if (param_1[7] == 0) {
    uVar3 = 0;
    uVar4 = 0;
    FUN_7ff674131d20(0,L"PropertyTransaction.cpp",0x1c0,
                     L"== CRASH == [%s], %s; sync context not exists, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d"
                     ,L"prop tran",L"PropertyTransactionSync::Sync",param_1[4],(int)param_1[5],
                     param_1[6],0,0);
    lVar1 = param_1[7];
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131110(L"PropertyTransaction.cpp",0x1c0,
                     L"== CRASH == [%s], %s; sync context not exists, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d"
                     ,L"prop tran",L"PropertyTransactionSync::Sync",param_1[4],(int)param_1[5],
                     param_1[6],lVar1,CONCAT44(uVar4,uVar3));
    return;
  }
  *(undefined4 *)(param_1 + 8) = *(undefined4 *)(param_1[7] + 0x20);
  cVar2 = FUN_7ff674122b10(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0),param_1[4],param_1);
  if (cVar2 == '\0') {
    (**(code **)(*param_1 + 0x48))(param_1,1);
    FUN_7ff674081210(param_1,L"PropertyTransaction.cpp",0x1c7);
  }
  return;
}



// ===== sub_8D690  PropertyTransactionSync__HandleSuccessCallback  size=713 =====

void PropertyTransactionSync__HandleSuccessCallback
               (longlong param_1,undefined8 param_2,longlong *param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  longlong lVar5;
  char *pcVar6;
  undefined8 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  wchar_t *pwVar10;
  undefined4 uVar12;
  undefined8 uVar11;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar14;
  undefined8 uVar13;
  undefined8 in_stack_ffffffffffffffb8;
  undefined8 uVar15;
  longlong lVar16;
  
  uVar14 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  iVar1 = (**(code **)(*param_3 + 0x20))(param_3);
  if (iVar1 == 2) {
    lVar5 = param_3[0xe];
LAB_7ff67410d6db:
    if (lVar5 != 0) {
      lVar16 = *(longlong *)(param_1 + 0x38);
      uVar9 = 0;
      iVar1 = *(int *)(lVar16 + 0x20);
      iVar4 = 0;
      if (0 < iVar1) {
        pcVar6 = *(char **)(lVar16 + 0x18);
        do {
          if (*pcVar6 == *(char *)(lVar5 + 0x10)) {
            pcVar6 = *(char **)(lVar16 + 0x18) + (longlong)iVar4 * 0x70;
            if (pcVar6 != (char *)0x0) {
              pcVar6[0x3c] = '\x01';
              iVar1 = (**(code **)(*param_3 + 0x20))(param_3);
              if (iVar1 == 2) {
                lVar5 = (**(code **)(*DAT_7ff67421fd50 + 0x20))
                                  (DAT_7ff67421fd50,(longlong)(short)param_3[0xc],
                                   L"PropertyTransaction.cpp",0x1fb);
                *(longlong *)(pcVar6 + 0x40) = lVar5;
                if (((longlong *)(pcVar6 + 0x10) == (longlong *)0x0) || (lVar5 == 0)) {
                  pcVar6[0x48] = -1;
                  pcVar6[0x49] = -1;
                }
                else {
                  *(longlong *)(pcVar6 + 0x10) = param_3[4];
                  FUN_7ff674158576(lVar5,param_3[0xb],(longlong)(short)param_3[0xc]);
                  *(short *)(pcVar6 + 0x48) = (short)param_3[0xc];
                }
              }
              goto LAB_7ff67410d8a9;
            }
            break;
          }
          iVar4 = iVar4 + 1;
          pcVar6 = pcVar6 + 0x70;
        } while (iVar4 < iVar1);
      }
      if (lVar16 == 0) {
        iVar1 = 0;
      }
      uVar8 = 0x7ff6;
      FUN_7ff674131d20(0,L"PropertyTransaction.cpp",0x1f2,
                       L"== CRASH == [%s], %s; failed to handle succeeded property transacton callback; sync result not found, opIndex:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d"
                       ,L"prop tran",L"PropertyTransactionSync::HandleSuccessCallback",
                       CONCAT44(uVar14,(int)*(char *)(lVar5 + 0x10)),*(undefined8 *)(param_1 + 0x20)
                       ,CONCAT44(uVar3,*(undefined4 *)(param_1 + 0x28)),
                       *(undefined8 *)(param_1 + 0x30),lVar16,iVar1);
      lVar16 = *(longlong *)(param_1 + 0x38);
      if (lVar16 != 0) {
        uVar9 = *(undefined4 *)(lVar16 + 0x20);
      }
      uVar15 = *(undefined8 *)(param_1 + 0x30);
      uVar14 = *(undefined4 *)(param_1 + 0x28);
      uVar13 = *(undefined8 *)(param_1 + 0x20);
      pwVar10 = 
      L"== CRASH == [%s], %s; failed to handle succeeded property transacton callback; sync result not found, opIndex:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d"
      ;
      uVar11 = CONCAT44(uVar8,(int)*(char *)(lVar5 + 0x10));
      uVar7 = 0x1f2;
      goto LAB_7ff67410d895;
    }
  }
  else {
    if (iVar1 == 3) {
      lVar5 = param_3[9];
      goto LAB_7ff67410d6db;
    }
    if (iVar1 == 4) {
      lVar5 = param_3[0xb];
      goto LAB_7ff67410d6db;
    }
  }
  lVar5 = *(longlong *)(param_1 + 0x38);
  uVar9 = 0;
  if (lVar5 == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = *(undefined4 *)(lVar5 + 0x20);
  }
  uVar2 = (**(code **)(*param_3 + 0x20))(param_3);
  uVar12 = 0x7ff6;
  FUN_7ff674131d20(0,L"PropertyTransaction.cpp",0x1e9,
                   L"== CRASH == [%s], %s; failed to handle succeeded property transacton callback; unknown operation id, operationId:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d"
                   ,L"prop tran",L"PropertyTransactionSync::HandleSuccessCallback",
                   CONCAT44(uVar14,uVar2),*(undefined8 *)(param_1 + 0x20),
                   CONCAT44(uVar3,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30),
                   lVar5,uVar8);
  lVar16 = *(longlong *)(param_1 + 0x38);
  if (lVar16 != 0) {
    uVar9 = *(undefined4 *)(lVar16 + 0x20);
  }
  uVar3 = (**(code **)(*param_3 + 0x20))(param_3);
  uVar15 = *(undefined8 *)(param_1 + 0x30);
  uVar14 = *(undefined4 *)(param_1 + 0x28);
  uVar13 = *(undefined8 *)(param_1 + 0x20);
  pwVar10 = 
  L"== CRASH == [%s], %s; failed to handle succeeded property transacton callback; unknown operation id, operationId:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d"
  ;
  uVar11 = CONCAT44(uVar12,uVar3);
  uVar7 = 0x1e9;
LAB_7ff67410d895:
  FUN_7ff674131110(L"PropertyTransaction.cpp",uVar7,pwVar10,L"prop tran",
                   L"PropertyTransactionSync::HandleSuccessCallback",uVar11,uVar13,uVar14,uVar15,
                   lVar16,uVar9);
LAB_7ff67410d8a9:
  FUN_7ff67410dd80(param_1,param_2);
  return;
}



// ===== sub_8D960  PropertyTransactionSync__HandleFailureCallback  size=1006 =====

void PropertyTransactionSync__HandleFailureCallback
               (longlong param_1,undefined8 param_2,longlong *param_3)

{
  longlong lVar1;
  char cVar2;
  undefined1 uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  char *pcVar7;
  longlong lVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined1 local_res18 [16];
  undefined8 in_stack_ffffffffffffff78;
  undefined4 uVar11;
  undefined8 in_stack_ffffffffffffff80;
  undefined8 uVar12;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar13;
  undefined8 in_stack_ffffffffffffff98;
  undefined8 in_stack_ffffffffffffffa0;
  undefined4 uVar14;
  undefined8 in_stack_ffffffffffffffa8;
  undefined1 local_38 [8];
  undefined8 local_30;
  
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffff80 >> 0x20);
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffff78 >> 0x20);
  uVar13 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar14 = (undefined4)((ulonglong)in_stack_ffffffffffffffa0 >> 0x20);
  iVar4 = (**(code **)(*param_3 + 0x20))(param_3);
  if (iVar4 == 2) {
    lVar8 = param_3[0xe];
LAB_7ff67410d9a8:
    if (lVar8 != 0) {
      lVar1 = *(longlong *)(param_1 + 0x38);
      uVar10 = 0;
      if (lVar1 != 0) {
        iVar4 = 0;
        if (0 < *(int *)(lVar1 + 0x20)) {
          pcVar7 = *(char **)(lVar1 + 0x18);
          do {
            if (*pcVar7 == *(char *)(lVar8 + 0x10)) {
              pcVar7 = *(char **)(lVar1 + 0x18) + (longlong)iVar4 * 0x70;
              goto LAB_7ff67410dac3;
            }
            iVar4 = iVar4 + 1;
            pcVar7 = pcVar7 + 0x70;
          } while (iVar4 < *(int *)(lVar1 + 0x20));
        }
      }
      pcVar7 = (char *)0x0;
LAB_7ff67410dac3:
      if (pcVar7 == (char *)0x0) {
        if (lVar1 == 0) {
          uVar9 = 0;
        }
        else {
          uVar9 = *(undefined4 *)(lVar1 + 0x20);
        }
        uVar6 = 0x7ff6;
        FUN_7ff674131d20(0,L"PropertyTransaction.cpp",0x229,
                         L"== CRASH == [%s], %s; failed to handle failed property transacton callback; sync result not found, opIndex:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d"
                         ,L"prop tran",L"PropertyTransactionSync::HandleFailureCallback",
                         CONCAT44(uVar11,(int)*(char *)(lVar8 + 0x10)),
                         *(undefined8 *)(param_1 + 0x20),
                         CONCAT44(uVar13,*(undefined4 *)(param_1 + 0x28)),
                         *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar14,uVar9));
        lVar1 = *(longlong *)(param_1 + 0x38);
        if (lVar1 != 0) {
          uVar10 = *(undefined4 *)(lVar1 + 0x20);
        }
        FUN_7ff674131110(L"PropertyTransaction.cpp",0x229,
                         L"== CRASH == [%s], %s; failed to handle failed property transacton callback; sync result not found, opIndex:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d"
                         ,L"prop tran",L"PropertyTransactionSync::HandleFailureCallback",
                         CONCAT44(uVar6,(int)*(char *)(lVar8 + 0x10)),
                         *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                         *(undefined8 *)(param_1 + 0x30),lVar1,uVar10);
      }
      else {
        if (*(short *)(pcVar7 + 2) == 0x55) {
          local_res18[0] = 0;
          FUN_7ff67410cc70(pcVar7[0x18],local_res18);
          local_38[0] = 0;
          local_30 = 0;
          cVar2 = FUN_7ff674126270(param_2,local_res18[0],*(undefined8 *)(pcVar7 + 0x10),
                                   *(undefined8 *)(pcVar7 + 0x30),*(undefined2 *)(pcVar7 + 0x38),
                                   local_38,&local_30);
          if (cVar2 == '\0') {
            uVar11 = 0x7ff6;
            FUN_7ff674131d20(0,L"PropertyTransaction.cpp",0x239,
                             L"== CRASH == [%s], %s; failed to rollback update sync buffer, opIndex:%d, syncType:%c, objectId:0x%I64X, dbId:0x%I64X, propertyType:%d, syncFieldData:0x%p, syncFieldCount:%d, undoFieldData:0x%p, undoFieldCount:%d"
                             ,L"prop tran",L"PropertyTransactionSync::HandleFailureCallback",
                             (int)*pcVar7,CONCAT44(uVar9,(uint)*(ushort *)(pcVar7 + 2)),
                             *(undefined8 *)(pcVar7 + 8),*(undefined8 *)(pcVar7 + 0x10),
                             CONCAT44(uVar6,(int)pcVar7[0x18]),*(undefined8 *)(pcVar7 + 0x20),
                             CONCAT44(uVar5,(int)*(short *)(pcVar7 + 0x2a)),
                             *(undefined8 *)(pcVar7 + 0x30),(int)*(short *)(pcVar7 + 0x3a));
            FUN_7ff674131110(L"PropertyTransaction.cpp",0x239,
                             L"== CRASH == [%s], %s; failed to rollback update sync buffer, opIndex:%d, syncType:%c, objectId:0x%I64X, dbId:0x%I64X, propertyType:%d, syncFieldData:0x%p, syncFieldCount:%d, undoFieldData:0x%p, undoFieldCount:%d"
                             ,L"prop tran",L"PropertyTransactionSync::HandleFailureCallback",
                             CONCAT44(uVar11,(int)*pcVar7),*(undefined2 *)(pcVar7 + 2),
                             *(undefined8 *)(pcVar7 + 8),*(undefined8 *)(pcVar7 + 0x10),
                             (int)pcVar7[0x18],*(undefined8 *)(pcVar7 + 0x20),
                             (int)*(short *)(pcVar7 + 0x2a),*(undefined8 *)(pcVar7 + 0x30),
                             (int)*(short *)(pcVar7 + 0x3a));
          }
        }
        pcVar7[0x3c] = '\0';
        lVar8 = *(longlong *)(param_1 + 0x38);
        if (*(char *)(lVar8 + 0x24) == '\0') {
          uVar3 = *(undefined1 *)(lVar8 + 0x25);
          if (*(char *)(lVar8 + 0x25) == '\0') {
            uVar3 = 1;
          }
          *(undefined1 *)(lVar8 + 0x25) = uVar3;
        }
      }
      goto LAB_7ff67410dd28;
    }
  }
  else {
    if (iVar4 == 3) {
      lVar8 = param_3[9];
      goto LAB_7ff67410d9a8;
    }
    if (iVar4 == 4) {
      lVar8 = param_3[0xb];
      goto LAB_7ff67410d9a8;
    }
  }
  lVar8 = *(longlong *)(param_1 + 0x38);
  uVar9 = 0;
  if (lVar8 == 0) {
    uVar6 = 0;
  }
  else {
    uVar6 = *(undefined4 *)(lVar8 + 0x20);
  }
  uVar5 = (**(code **)(*param_3 + 0x20))(param_3);
  uVar12 = *(undefined8 *)(param_1 + 0x20);
  uVar10 = 0x7ff6;
  FUN_7ff674131d20(0,L"PropertyTransaction.cpp",0x220,
                   L"== CRASH == [%s], %s; failed to handle failed property transacton callback; unknown operation id, operationId:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d"
                   ,L"prop tran",L"PropertyTransactionSync::HandleFailureCallback",
                   CONCAT44(uVar11,uVar5),uVar12,CONCAT44(uVar13,*(undefined4 *)(param_1 + 0x28)),
                   *(undefined8 *)(param_1 + 0x30),lVar8,CONCAT44(uVar14,uVar6));
  uVar11 = (undefined4)((ulonglong)uVar12 >> 0x20);
  uVar13 = (undefined4)((ulonglong)lVar8 >> 0x20);
  lVar8 = *(longlong *)(param_1 + 0x38);
  if (lVar8 != 0) {
    uVar9 = *(undefined4 *)(lVar8 + 0x20);
  }
  uVar6 = (**(code **)(*param_3 + 0x20))(param_3);
  FUN_7ff674131110(L"PropertyTransaction.cpp",0x220,
                   L"== CRASH == [%s], %s; failed to handle failed property transacton callback; unknown operation id, operationId:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d"
                   ,L"prop tran",L"PropertyTransactionSync::HandleFailureCallback",
                   CONCAT44(uVar10,uVar6),*(undefined8 *)(param_1 + 0x20),
                   CONCAT44(uVar11,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30),
                   lVar8,CONCAT44(uVar13,uVar9));
LAB_7ff67410dd28:
  FUN_7ff67410dd80(param_1,param_2);
  return;
}



// ===== sub_8DE00  PropertyTransactionSync__rollback  size=1243 =====

undefined8 PropertyTransactionSync__rollback(longlong param_1,longlong *param_2)

{
  short sVar1;
  undefined8 uVar2;
  char cVar3;
  char cVar4;
  byte bVar5;
  longlong lVar6;
  char *pcVar7;
  int iVar8;
  undefined4 uVar9;
  undefined8 uVar10;
  byte local_res8 [8];
  undefined1 local_res18 [8];
  undefined8 local_res20;
  undefined4 uVar11;
  undefined4 local_58 [2];
  undefined8 local_50;
  char local_48;
  undefined1 local_47;
  
  lVar6 = *(longlong *)(param_1 + 0x38);
  iVar8 = 0;
  uVar10 = 1;
  if (0 < *(int *)(lVar6 + 0x20)) {
    do {
      if ((((-1 < iVar8) && (iVar8 < *(int *)(lVar6 + 0x20))) &&
          (pcVar7 = (char *)((longlong)iVar8 * 0x70 + *(longlong *)(lVar6 + 0x18)),
          pcVar7 != (char *)0x0)) && (pcVar7[0x3c] != '\0')) {
        cVar4 = '\0';
        if (param_2 != (longlong *)0x0) {
          cVar3 = FUN_7ff67410cc70(pcVar7[0x18],local_res8);
          bVar5 = local_res8[0];
          if (cVar3 != '\0') {
            sVar1 = *(short *)(pcVar7 + 2);
            local_58[0] = *(undefined4 *)(param_1 + 0x28);
            local_50 = *(undefined8 *)(param_1 + 0x30);
            local_48 = *pcVar7;
            local_47 = 1;
            if (sVar1 == 0x44) {
              cVar4 = FUN_7ff674126180(param_2,local_res8[0],param_2,*(undefined8 *)(pcVar7 + 0x30),
                                       *(undefined2 *)(pcVar7 + 0x38),0,0,0,local_58);
            }
            else if (sVar1 == 0x49) {
              uVar2 = *(undefined8 *)(pcVar7 + 0x10);
              bVar5 = (**(code **)(*param_2 + 0x40))(param_2);
              if ((local_res8[0] == bVar5) || (local_res8[0] == 0)) {
                cVar4 = FUN_7ff674126d70(param_2,local_58);
              }
              else {
                cVar4 = FUN_7ff674127050(param_2,local_res8[0],uVar2,local_58);
              }
            }
            else if (sVar1 == 0x55) {
              local_res18[0] = 0;
              local_res20 = 0;
              cVar3 = FUN_7ff674126270(param_2,local_res8[0],*(undefined8 *)(pcVar7 + 0x10),
                                       *(undefined8 *)(pcVar7 + 0x30),*(undefined2 *)(pcVar7 + 0x38)
                                       ,local_res18,&local_res20);
              if (((cVar3 != '\0') &&
                  (cVar4 = FUN_7ff674125f40(local_res20,1,local_58), cVar4 == '\0')) &&
                 (cVar3 = FUN_7ff674126270(param_2,bVar5,*(undefined8 *)(pcVar7 + 0x10),
                                           *(undefined8 *)(pcVar7 + 0x20),
                                           *(undefined2 *)(pcVar7 + 0x28),local_res18,&local_res20),
                 cVar3 == '\0')) {
                uVar9 = 0x7ff6;
                FUN_7ff674131d20(0,L"PropertyTransaction.cpp",0x285,
                                 L"== CRASH == [%s], %s; failed to rollforward update sync buffer, opIndex:%d, syncType:%c, objectId:0x%I64X, dbId:0x%I64X, propertyType:%d, syncFieldData:0x%p, syncFieldCount:%d, undoFieldData:0x%p, undoFieldCount:%d"
                                 ,L"prop tran",L"PropertyTransactionSync::rollback",(int)*pcVar7,
                                 *(undefined2 *)(pcVar7 + 2),*(undefined8 *)(pcVar7 + 8),
                                 *(undefined8 *)(pcVar7 + 0x10),(int)pcVar7[0x18],
                                 *(undefined8 *)(pcVar7 + 0x20),(int)*(short *)(pcVar7 + 0x2a),
                                 *(undefined8 *)(pcVar7 + 0x30),(int)*(short *)(pcVar7 + 0x3a));
                FUN_7ff674131110(L"PropertyTransaction.cpp",0x285,
                                 L"== CRASH == [%s], %s; failed to rollforward update sync buffer, opIndex:%d, syncType:%c, objectId:0x%I64X, dbId:0x%I64X, propertyType:%d, syncFieldData:0x%p, syncFieldCount:%d, undoFieldData:0x%p, undoFieldCount:%d"
                                 ,L"prop tran",L"PropertyTransactionSync::rollback",
                                 CONCAT44(uVar9,(int)*pcVar7),*(undefined2 *)(pcVar7 + 2),
                                 *(undefined8 *)(pcVar7 + 8),*(undefined8 *)(pcVar7 + 0x10),
                                 (int)pcVar7[0x18],*(undefined8 *)(pcVar7 + 0x20),
                                 (int)*(short *)(pcVar7 + 0x2a),*(undefined8 *)(pcVar7 + 0x30),
                                 (int)*(short *)(pcVar7 + 0x3a));
              }
            }
            else {
              lVar6 = *(longlong *)(param_1 + 0x38);
              if (lVar6 == 0) {
                uVar9 = 0;
              }
              else {
                uVar9 = *(undefined4 *)(lVar6 + 0x20);
              }
              uVar11 = 0x7ff6;
              FUN_7ff674131d20(0,L"PropertyTransaction.cpp",0x295,
                               L"== CRASH == [%s], %s; unknown syncType, opIndex:%d, syncType:%c, objectId:0x%I64X, dbId:0x%I64X, propertyType:%d, syncFieldData:0x%p, syncFieldCount:%d, undoFieldData:0x%p, undoFieldCount:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d"
                               ,L"prop tran",L"PropertyTransactionSync::rollback",(int)local_48,
                               sVar1,*(undefined8 *)(pcVar7 + 8),*(undefined8 *)(pcVar7 + 0x10),
                               (int)pcVar7[0x18],*(undefined8 *)(pcVar7 + 0x20),
                               (int)*(short *)(pcVar7 + 0x2a),*(undefined8 *)(pcVar7 + 0x30),
                               (int)*(short *)(pcVar7 + 0x3a),*(undefined8 *)(param_1 + 0x20),
                               local_58[0],local_50,lVar6,uVar9);
              lVar6 = *(longlong *)(param_1 + 0x38);
              if (lVar6 == 0) {
                uVar9 = 0;
              }
              else {
                uVar9 = *(undefined4 *)(lVar6 + 0x20);
              }
              FUN_7ff674131110(L"PropertyTransaction.cpp",0x295,
                               L"== CRASH == [%s], %s; unknown syncType, opIndex:%d, syncType:%c, objectId:0x%I64X, dbId:0x%I64X, propertyType:%d, syncFieldData:0x%p, syncFieldCount:%d, undoFieldData:0x%p, undoFieldCount:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d"
                               ,L"prop tran",L"PropertyTransactionSync::rollback",
                               CONCAT44(uVar11,(int)*pcVar7),*(undefined2 *)(pcVar7 + 2),
                               *(undefined8 *)(pcVar7 + 8),*(undefined8 *)(pcVar7 + 0x10),
                               (int)pcVar7[0x18],*(undefined8 *)(pcVar7 + 0x20),
                               (int)*(short *)(pcVar7 + 0x2a),*(undefined8 *)(pcVar7 + 0x30),
                               (int)*(short *)(pcVar7 + 0x3a),*(undefined8 *)(param_1 + 0x20),
                               *(undefined4 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x30),lVar6
                               ,uVar9);
            }
            pcVar7[0x3c] = cVar4 == '\0';
            if (cVar4 != '\0') goto LAB_7ff67410e299;
          }
        }
        uVar10 = 0;
      }
LAB_7ff67410e299:
      lVar6 = *(longlong *)(param_1 + 0x38);
      iVar8 = iVar8 + 1;
    } while (iVar8 < *(int *)(lVar6 + 0x20));
  }
  return uVar10;
}



// ===== sub_8E3A0  PropertyTransactionJobContext__verifyParameter  size=211 =====

ulonglong PropertyTransactionJobContext__verifyParameter(longlong param_1,undefined2 *param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  ulonglong uVar5;
  char *pcVar6;
  undefined8 uVar7;
  wchar_t *pwVar8;
  longlong lVar9;
  
  iVar1 = *(int *)(param_1 + 8);
  if (((iVar1 < 1) || (0x15 < iVar1)) || (lVar9 = *(longlong *)(param_1 + 0x10), lVar9 == 0)) {
    lVar9 = *(longlong *)(param_1 + 0x10);
    if (lVar9 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(lVar9 + 0x20);
    }
    pwVar8 = L"[%s], %s; invalid parameter, transactionType:%d, syncContext:0x%p, syncCount:%d";
    uVar7 = 0x6e;
  }
  else {
    pcVar6 = *(char **)(lVar9 + 0x18);
    if ((pcVar6 != (char *)0x0) && (iVar2 = *(int *)(lVar9 + 0x20), 0 < iVar2)) {
      uVar5 = 0;
      if (0 < iVar2) {
        do {
          if (*pcVar6 < '\x01') goto LAB_7ff67410e3ef;
          uVar3 = (int)uVar5 + 1;
          uVar5 = (ulonglong)uVar3;
          pcVar6 = pcVar6 + 0x70;
        } while ((int)uVar3 < iVar2);
      }
      return CONCAT71((int7)(uVar5 >> 8),1);
    }
LAB_7ff67410e3ef:
    uVar4 = *(undefined4 *)(lVar9 + 0x20);
    pwVar8 = 
    L"[%s], %s; failed to verify sync context, transactionType:%d, syncContext:0x%p, syncCount:%d";
    uVar7 = 0x74;
  }
  uVar5 = FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",uVar7,pwVar8,L"prop tran job",
                           L"PropertyTransactionJobContext::verifyParameter",iVar1,lVar9,uVar4);
  *param_2 = 0x5c;
  return uVar5 & 0xffffffffffffff00;
}



// ===== sub_8E480  BeginPropertyTransactionJob__verifyParameter  size=181 =====

undefined8 BeginPropertyTransactionJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  
  cVar2 = PropertyTransactionJobContext__verifyParameter();
  if (cVar2 != '\0') {
    if ((*(longlong *)(param_1 + 0x18) != 0) && (*(longlong *)(param_1 + 0x20) != 0)) {
      return 1;
    }
    lVar1 = *(longlong *)(param_1 + 0x10);
    if (lVar1 == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x96,
                     L"[%s], %s; invalid parameter, transactionType:%d, syncContext:0x%p, syncCount:%d, pcId:0x%I64X, transactionId:0x%I64X"
                     ,L"prop tran job",L"BeginPropertyTransactionJob::verifyParameter",
                     *(undefined4 *)(param_1 + 8),lVar1,uVar3,*(longlong *)(param_1 + 0x18),
                     *(undefined8 *)(param_1 + 0x20));
    *param_2 = 0x5c;
  }
  return 0;
}



// ===== sub_8E540  TryWarehouseItemAcquisitionJob__verifyParameter  size=128 =====

undefined8 TryWarehouseItemAcquisitionJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  
  cVar1 = BeginPropertyTransactionJob__verifyParameter();
  if (cVar1 != '\0') {
    if (*(longlong *)(param_1 + 0x28) != 0) {
      return 1;
    }
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0xb4,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X",L"prop tran job",
                     L"TryWarehouseItemAcquisitionJob::verifyParameter",
                     *(undefined8 *)(param_1 + 0x30));
    *param_2 = 0x9d;
  }
  return 0;
}



// ===== sub_8E5C0  TryWarehouseItemAcquisitionJob__handleJob  size=332 =====

undefined8 TryWarehouseItemAcquisitionJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined8 *puVar2;
  undefined4 local_res10 [2];
  undefined8 *local_res18;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar3;
  undefined8 uVar4;
  
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  uVar4 = 0xfffffffffffffffe;
  *param_2 = 1;
  local_res10[0] = 0;
  cVar1 = CacheDB__BeginPropertyTransaction(local_res10,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0xc2,
                     L"[%s], %s; failed to begin property transaction, dbRetValue:%d, gameTid:0x%I64X"
                     ,L"prop tran job",L"TryWarehouseItemAcquisitionJob::handleJob",
                     CONCAT44(uVar3,local_res10[0]),*(undefined8 *)(param_1 + 0x30),uVar4);
    *param_2 = 0x5d;
    uVar4 = 0;
  }
  else {
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",199,
                     L"[%s], %s; succeeded to try warehouse item acquisition, gameTid:0x%I64X",
                     L"prop tran job",L"TryWarehouseItemAcquisitionJob::handleJob",
                     *(undefined8 *)(param_1 + 0x30));
    puVar2 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x50,L"PropertyTransactionJobContext.cpp");
    local_res18 = puVar2;
    if (puVar2 == (undefined8 *)0x0) {
      puVar2 = (undefined8 *)0x0;
    }
    else {
      uVar4 = *(undefined8 *)(param_1 + 0x30);
      FUN_7ff67410d430(puVar2,*(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x18),
                       *(undefined4 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x20),
                       *(undefined8 *)(param_1 + 0x10));
      *puVar2 = &DAT_7ff6741de560;
      puVar2[9] = uVar4;
    }
    if (puVar2 != (undefined8 *)0x0) {
      PropertyTransactionSync__Sync(puVar2);
    }
    uVar4 = 1;
  }
  return uVar4;
}



// ===== sub_8E710  DepositInGuildBankJob__verifyParameter  size=530 =====

undefined1 DepositInGuildBankJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int *piVar4;
  longlong lVar5;
  undefined8 uVar6;
  wchar_t *pwVar7;
  int iVar8;
  longlong lVar9;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar10;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar11;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar13;
  longlong lVar12;
  undefined8 in_stack_ffffffffffffffc0;
  undefined4 uVar14;
  longlong lVar15;
  
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar13 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar14 = (undefined4)((ulonglong)in_stack_ffffffffffffffc0 >> 0x20);
  cVar2 = PropertyTransactionJobContext__verifyParameter();
  if (cVar2 == '\0') {
    return 0;
  }
  if ((((*(longlong *)(param_1 + 0x18) != 0) && (lVar9 = *(longlong *)(param_1 + 0x28), lVar9 != 0))
      && (lVar12 = *(longlong *)(param_1 + 0x30), lVar12 != 0)) &&
     (lVar15 = *(longlong *)(param_1 + 0x80), 0 < lVar15)) {
    iVar8 = 0;
    if (*(longlong *)(param_1 + 0x10) == 0) {
      iVar3 = 0;
    }
    else {
      iVar3 = *(int *)(*(longlong *)(param_1 + 0x10) + 0x20);
    }
    iVar1 = *(int *)(param_1 + 0x100);
    if (iVar1 == iVar3) {
      if (0 < iVar1) {
        piVar4 = (int *)(param_1 + 0x90);
        do {
          if (((short)piVar4[-1] < 0) || (*piVar4 < 1)) {
            lVar5 = (longlong)iVar8;
            FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x102,
                             L"[%s], %s; invalid item, index:%d, itemDataId:%u, itemLevel:%d, itemAmount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, depositQuota:%I64d"
                             ,L"prop tran job",L"DepositInGuildBankJob::verifyParameter",
                             CONCAT44(uVar10,iVar8),
                             CONCAT44(uVar11,*(undefined4 *)(param_1 + 0x88 + lVar5 * 0xc)),
                             CONCAT44(uVar13,(int)*(short *)(param_1 + 0x8c + lVar5 * 0xc)),
                             CONCAT44(uVar14,*(undefined4 *)(param_1 + (lVar5 * 3 + 0x24) * 4)),
                             *(undefined8 *)(param_1 + 0x20),lVar9,lVar12,param_1 + 0x38,lVar15);
            goto LAB_7ff67410e8f5;
          }
          iVar8 = iVar8 + 1;
          piVar4 = piVar4 + 3;
        } while (iVar8 < iVar1);
      }
      cVar2 = FUN_7ff67410e350(param_1 + 0x88);
      if (cVar2 != '\0') {
        return 1;
      }
      pwVar7 = 
      L"[%s], %s; not same items, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, depositQuota:%I64d"
      ;
      uVar6 = 0x109;
      goto LAB_7ff67410e8c6;
    }
  }
  lVar15 = *(longlong *)(param_1 + 0x80);
  pwVar7 = 
  L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, depositQuota:%I64d"
  ;
  lVar12 = *(longlong *)(param_1 + 0x30);
  lVar9 = *(longlong *)(param_1 + 0x28);
  uVar6 = 0xfa;
LAB_7ff67410e8c6:
  FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",uVar6,pwVar7,L"prop tran job",
                   L"DepositInGuildBankJob::verifyParameter",*(undefined8 *)(param_1 + 0x20),lVar9,
                   lVar12,param_1 + 0x38,lVar15);
LAB_7ff67410e8f5:
  *param_2 = 0x70;
  return 0;
}



// ===== sub_8E930  DepositInGuildBankJob__handleJob  size=451 =====

undefined8 DepositInGuildBankJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined2 uVar2;
  undefined8 uVar3;
  longlong lVar4;
  int local_res10 [2];
  longlong local_res18;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar5;
  undefined8 uVar6;
  
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar6 = 0xfffffffffffffffe;
  *param_2 = 1;
  lVar4 = 0;
  local_res10[0] = 0;
  cVar1 = CacheDB__TryToDepositInGuildBank(local_res10,param_1);
  uVar3 = *(undefined8 *)(param_1 + 0x80);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x117,
                     L"[%s], %s; failed to try to deposit in guild bank, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, depositQuota:%I64d"
                     ,L"prop tran job",L"DepositInGuildBankJob::handleJob",
                     CONCAT44(uVar5,local_res10[0]),*(undefined8 *)(param_1 + 0x20),
                     *(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x30),param_1 + 0x38,
                     uVar3,uVar6);
    uVar2 = 0x5d;
    if (local_res10[0] == 2) {
      uVar2 = 0x71;
    }
    *param_2 = uVar2;
    uVar3 = 0;
  }
  else {
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x123,
                     L"[%s], %s; succeeded to deposit in guild bank, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, depositQuota:%I64d"
                     ,L"prop tran job",L"DepositInGuildBankJob::handleJob",
                     *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),param_1 + 0x38,uVar3);
    uVar5 = (undefined4)((ulonglong)uVar3 >> 0x20);
    local_res18 = (**(code **)(*DAT_7ff67421fd50 + 0x18))
                            (DAT_7ff67421fd50,0xb0,L"PropertyTransactionJobContext.cpp");
    if (local_res18 != 0) {
      lVar4 = FUN_7ff674115470(local_res18,*(undefined8 *)(param_1 + 0x18),
                               *(undefined8 *)(param_1 + 0x30),*(undefined4 *)(param_1 + 8),
                               *(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x10),
                               *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                               param_1 + 0x38,param_1 + 0x88,
                               CONCAT44(uVar5,*(undefined4 *)(param_1 + 0x100)));
    }
    if (lVar4 != 0) {
      PropertyTransactionSync__Sync(lVar4);
    }
    uVar3 = 1;
  }
  return uVar3;
}



// ===== sub_8EB00  ContractGuildCraftJob__verifyParameter  size=1085 =====

undefined8 ContractGuildCraftJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  short sVar1;
  char cVar2;
  char cVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  char cVar7;
  int *piVar8;
  longlong lVar9;
  int iVar10;
  short *psVar11;
  undefined8 uVar12;
  wchar_t *pwVar13;
  int iVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  undefined8 uVar17;
  longlong lVar18;
  longlong lVar19;
  int iVar20;
  undefined8 uVar21;
  
  if ((((((*(longlong *)(param_1 + 0x18) == 0) ||
         (lVar18 = *(longlong *)(param_1 + 0x28), lVar18 == 0)) ||
        (lVar19 = *(longlong *)(param_1 + 0x30), lVar19 == 0)) ||
       (((cVar7 = *(char *)(param_1 + 0x7a), cVar7 < '\x01' || ('\x02' < cVar7)) ||
        ((cVar2 = *(char *)(param_1 + 0x7b), cVar2 < '\x01' ||
         (('\x02' < cVar2 || (sVar4 = *(short *)(param_1 + 0x7c), sVar4 < 1)))))))) ||
      (iVar20 = *(int *)(param_1 + 0x80), iVar20 == 0)) ||
     ((cVar3 = *(char *)(param_1 + 0x84), cVar3 < '\0' || ('\x01' < cVar3)))) goto LAB_7ff67410ee8d;
  if (cVar3 == '\x01') {
    if (*(longlong *)(param_1 + 0x88) == 0) goto LAB_7ff67410ee8d;
    lVar9 = -1;
    psVar11 = (short *)(param_1 + 0x90);
    do {
      if (lVar9 == 0) break;
      lVar9 = lVar9 + -1;
      sVar1 = *psVar11;
      psVar11 = psVar11 + 1;
    } while (sVar1 != 0);
    if (lVar9 == -2) goto LAB_7ff67410ee8d;
  }
  iVar5 = *(int *)(param_1 + 0x14c);
  if ((0 < iVar5) || (0 < *(int *)(param_1 + 0x1c8))) {
    iVar14 = 0;
    if (*(longlong *)(param_1 + 0x10) == 0) {
      iVar10 = 0;
    }
    else {
      iVar10 = *(int *)(*(longlong *)(param_1 + 0x10) + 0x20);
    }
    iVar6 = *(int *)(param_1 + 0x1c8);
    if ((iVar6 == iVar10) && ((cVar2 != '\x02' || (0 < iVar6)))) {
      iVar10 = 0;
      if (0 < iVar5) {
        piVar8 = (int *)(param_1 + 0xdc);
        do {
          if (((short)piVar8[-1] < 0) || (*piVar8 < 1)) {
            lVar9 = (longlong)iVar10;
            sVar1 = *(short *)(param_1 + (lVar9 * 3 + 0x36) * 4);
            uVar21 = *(undefined8 *)(param_1 + 0x88);
            uVar17 = *(undefined8 *)(param_1 + 0x20);
            uVar16 = *(undefined4 *)(param_1 + 0xdc + lVar9 * 0xc);
            pwVar13 = 
            L"[%s], %s; invalid bank balance item, index:%d, itemDataId:%u, itemLevel:%d, itemAmount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, contractQuota:%d, recipeId:%u, designatedRecipient:%d, recipientPcId:0x%I64X, recipientName:%s"
            ;
            uVar12 = 0x179;
            uVar15 = *(undefined4 *)(param_1 + 0xd4 + lVar9 * 0xc);
            goto LAB_7ff67410ed71;
          }
          iVar10 = iVar10 + 1;
          piVar8 = piVar8 + 3;
        } while (iVar10 < iVar5);
      }
      if (0 < iVar6) {
        cVar7 = PropertyTransactionJobContext__verifyParameter(param_1,param_2);
        if (cVar7 == '\0') {
          return 0;
        }
        if (0 < *(int *)(param_1 + 0x1c8)) {
          piVar8 = (int *)(param_1 + 0x158);
          do {
            if (((piVar8[-2] == 0) || ((short)piVar8[-1] < 1)) || (*piVar8 < 1)) {
              cVar2 = *(char *)(param_1 + 0x7b);
              cVar7 = *(char *)(param_1 + 0x7a);
              cVar3 = *(char *)(param_1 + 0x84);
              sVar4 = *(short *)(param_1 + 0x7c);
              lVar9 = (longlong)iVar14;
              uVar21 = *(undefined8 *)(param_1 + 0x88);
              sVar1 = *(short *)(param_1 + 0x154 + lVar9 * 0xc);
              iVar20 = *(int *)(param_1 + 0x80);
              lVar19 = *(longlong *)(param_1 + 0x30);
              pwVar13 = 
              L"[%s], %s; invalid bm item, index:%d, itemDataId:%u, itemLevel:%d, itemAmount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, contractQuota:%d, recipeId:%u, designatedRecipient:%d, recipientPcId:0x%I64X, recipientName:%s"
              ;
              lVar18 = *(longlong *)(param_1 + 0x28);
              uVar17 = *(undefined8 *)(param_1 + 0x20);
              uVar12 = 0x186;
              uVar16 = *(undefined4 *)(param_1 + 0x158 + lVar9 * 0xc);
              uVar15 = *(undefined4 *)(param_1 + (lVar9 * 3 + 0x54) * 4);
              iVar10 = iVar14;
LAB_7ff67410ed71:
              FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",uVar12,pwVar13,
                               L"prop tran job",L"ContractGuildCraftJob::verifyParameter",iVar10,
                               uVar15,(int)sVar1,uVar16,uVar17,lVar18,lVar19,param_1 + 0x38,
                               (int)cVar7,(int)cVar2,(int)sVar4,iVar20,(int)cVar3,uVar21,
                               param_1 + 0x90);
              *param_2 = 0x76;
              return 0;
            }
            iVar14 = iVar14 + 1;
            piVar8 = piVar8 + 3;
          } while (iVar14 < *(int *)(param_1 + 0x1c8));
        }
      }
      return 1;
    }
  }
LAB_7ff67410ee8d:
  FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x171,
                   L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, contractQuota:%d, recipeId:%u, designatedRecipient:%d, recipientPcId:0x%I64X, recipientName:%s"
                   ,L"prop tran job",L"ContractGuildCraftJob::verifyParameter",
                   *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x30),param_1 + 0x38,(int)*(char *)(param_1 + 0x7a),
                   (int)*(char *)(param_1 + 0x7b),(int)*(short *)(param_1 + 0x7c),
                   *(undefined4 *)(param_1 + 0x80),(int)*(char *)(param_1 + 0x84),
                   *(undefined8 *)(param_1 + 0x88),param_1 + 0x90);
  *param_2 = 0x76;
  return 0;
}



// ===== sub_8EF40  ContractGuildCraftJob__handleJob  size=1909 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 ContractGuildCraftJob__handleJob(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  char cVar2;
  short sVar3;
  longlong lVar4;
  short *psVar5;
  undefined8 uVar6;
  wchar_t *pwVar7;
  int iVar8;
  undefined1 auStack_1c8 [32];
  wchar_t *local_1a8;
  wchar_t *local_1a0;
  longlong local_198;
  undefined8 local_190;
  longlong local_188;
  longlong local_180;
  longlong local_178;
  wchar_t *local_170;
  longlong local_168;
  int local_160;
  undefined8 local_158;
  longlong local_150;
  longlong local_148;
  longlong local_140;
  int local_138 [2];
  longlong local_130 [7];
  undefined *local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined8 auStack_e0 [3];
  int aiStack_c8 [10];
  int aiStack_a0 [18];
  int local_58;
  ulonglong local_48;
  
  local_130[5] = 0xfffffffffffffffe;
  local_48 = DAT_7ff674217020 ^ (ulonglong)auStack_1c8;
  lVar4 = 0;
  local_138[0] = 0;
  if (*(int *)(param_1 + 0x1c8) < 1) {
    cVar2 = CacheDB__ContractGuildCraft();
    local_158._0_4_ = (int)*(char *)(param_1 + 0x84);
    local_170._0_4_ = (int)*(char *)(param_1 + 0x7b);
    local_178._0_4_ = (int)*(char *)(param_1 + 0x7a);
    if (cVar2 != '\0') {
      lVar1 = param_1 + 0x90;
      lVar4 = param_1 + 0x38;
      local_150 = *(undefined8 *)(param_1 + 0x88);
      local_160 = *(undefined4 *)(param_1 + 0x80);
      local_188 = *(undefined8 *)(param_1 + 0x30);
      local_190 = *(undefined8 *)(param_1 + 0x28);
      local_198 = *(undefined8 *)(param_1 + 0x20);
      local_1a0 = L"ContractGuildCraftJob::handleJob";
      local_1a8 = L"prop tran job";
      local_180 = lVar4;
      local_148 = lVar1;
      local_168._0_4_ = (int)*(short *)(param_1 + 0x7c);
      FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x1a2,
                       L"[%s], %s; succeeded to contract (bank payment only) guild craft, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, contractQuota:%d, recipeId:%u, designatedRecipient:%d, recipientPcId:0x%I64X, recipientName:%s"
                      );
      if (*(longlong *)(param_1 + 0x18) != 0) {
        local_130[2] = 0;
        local_130[1] = 0;
        local_130[3] = 0;
        local_130[4] = 0;
        local_f8 = &DAT_7ff67417a430;
        local_f0 = 0;
        local_e8 = 0;
        FUN_7ff674096fd0(&local_f8,"hqqsqqCihi;",0);
        local_f8 = &DAT_7ff67419e9b0;
        aiStack_c8[3] = -1;
        local_58 = -1;
        FUN_7ff6741321a0(local_130 + 1);
        local_188 = *(undefined8 *)(param_1 + 0x1d8);
        local_190 = *(undefined8 *)(param_1 + 0x1d0);
        local_1a0 = *(wchar_t **)(param_1 + 0x28);
        local_1a8 = *(wchar_t **)(param_1 + 0x20);
        local_198 = lVar4;
        sVar3 = FUN_7ff6741323c0(local_130 + 1,&local_f8,6,0x96);
        if (sVar3 == 0) {
          local_168._0_4_ = (int)*(short *)(param_1 + 0x7c);
          local_170._0_4_ = (int)*(char *)(param_1 + 0x7b);
          local_178._0_4_ = (int)*(char *)(param_1 + 0x7a);
          local_150 = *(undefined8 *)(param_1 + 0x88);
          local_158 = CONCAT44(local_158._4_4_,(int)*(char *)(param_1 + 0x84));
          local_160 = *(undefined4 *)(param_1 + 0x80);
          local_188 = *(undefined8 *)(param_1 + 0x30);
          local_190 = *(undefined8 *)(param_1 + 0x28);
          local_198 = *(undefined8 *)(param_1 + 0x20);
          local_1a0 = L"ContractGuildCraftJob::handleJob";
          local_1a8 = L"prop tran job";
          local_180 = lVar4;
          local_148 = lVar1;
          FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x1aa,
                           L"== CRASH == [%s], %s; failed to compose contract guild craft ok packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, contractQuota:%d, recipeId:%u, designatedRecipient:%d, recipientPcId:0x%I64X, recipientName:%s"
                          );
          local_160 = (int)*(char *)(param_1 + 0x84);
          local_158 = *(undefined8 *)(param_1 + 0x88);
          local_168 = CONCAT44(local_168._4_4_,*(undefined4 *)(param_1 + 0x80));
          local_170 = (wchar_t *)CONCAT44(local_170._4_4_,(int)*(short *)(param_1 + 0x7c));
          local_178 = CONCAT44(local_178._4_4_,(int)*(char *)(param_1 + 0x7b));
          local_180 = CONCAT44(local_180._4_4_,(int)*(char *)(param_1 + 0x7a));
          local_190 = *(undefined8 *)(param_1 + 0x30);
          local_198 = *(undefined8 *)(param_1 + 0x28);
          local_1a0 = *(wchar_t **)(param_1 + 0x20);
          local_1a8 = L"ContractGuildCraftJob::handleJob";
          local_188 = lVar4;
          local_150 = lVar1;
          FUN_7ff674131110(L"PropertyTransactionJobContext.cpp",0x1aa,
                           L"== CRASH == [%s], %s; failed to compose contract guild craft ok packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, contractQuota:%d, recipeId:%u, designatedRecipient:%d, recipientPcId:0x%I64X, recipientName:%s"
                           ,L"prop tran job");
          FUN_7ff674132010(local_130 + 1);
        }
        else {
          FUN_7ff67413a200(&local_f8,local_130 + 1);
          iVar8 = 0;
          if (0 < *(int *)(param_1 + 0x14c)) {
            psVar5 = (short *)(param_1 + 0xd8);
            do {
              local_1a0 = (wchar_t *)CONCAT44(local_1a0._4_4_,*(undefined4 *)(psVar5 + 2));
              local_1a8 = (wchar_t *)CONCAT44(local_1a8._4_4_,(int)*psVar5);
              sVar3 = FUN_7ff6741323c0(local_130 + 1,&local_f8,3,*(undefined4 *)(psVar5 + -2));
              if (sVar3 == 0) {
                local_168._0_4_ = (int)*(short *)(param_1 + 0x7c);
                local_170._0_4_ = (int)*(char *)(param_1 + 0x7b);
                local_178._0_4_ = (int)*(char *)(param_1 + 0x7a);
                local_150 = *(undefined8 *)(param_1 + 0x88);
                local_158 = CONCAT44(local_158._4_4_,(int)*(char *)(param_1 + 0x84));
                local_160 = *(undefined4 *)(param_1 + 0x80);
                local_188 = *(undefined8 *)(param_1 + 0x30);
                local_190 = *(undefined8 *)(param_1 + 0x28);
                local_198 = *(undefined8 *)(param_1 + 0x20);
                local_1a0 = L"ContractGuildCraftJob::handleJob";
                local_1a8 = L"prop tran job";
                local_180 = param_1 + 0x38;
                local_148 = param_1 + 0x90;
                FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x1b2,
                                 L"== CRASH == [%s], %s; failed to compose contract guild craft ok balance list packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, contractQuota:%d, recipeId:%u, designatedRecipient:%d, recipientPcId:0x%I64X, recipientName:%s"
                                );
                local_160 = (int)*(char *)(param_1 + 0x84);
                local_158 = *(undefined8 *)(param_1 + 0x88);
                local_168 = CONCAT44(local_168._4_4_,*(undefined4 *)(param_1 + 0x80));
                local_170 = (wchar_t *)CONCAT44(local_170._4_4_,(int)*(short *)(param_1 + 0x7c));
                local_178 = CONCAT44(local_178._4_4_,(int)*(char *)(param_1 + 0x7b));
                local_180 = CONCAT44(local_180._4_4_,(int)*(char *)(param_1 + 0x7a));
                local_190 = *(undefined8 *)(param_1 + 0x30);
                local_198 = *(undefined8 *)(param_1 + 0x28);
                local_1a0 = *(wchar_t **)(param_1 + 0x20);
                local_1a8 = L"ContractGuildCraftJob::handleJob";
                local_188 = param_1 + 0x38;
                local_150 = param_1 + 0x90;
                FUN_7ff674131110(L"PropertyTransactionJobContext.cpp",0x1b2,
                                 L"== CRASH == [%s], %s; failed to compose contract guild craft ok balance list packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, contractQuota:%d, recipeId:%u, designatedRecipient:%d, recipientPcId:0x%I64X, recipientName:%s"
                                 ,L"prop tran job");
                FUN_7ff674132010(local_130 + 1);
                return 1;
              }
              if (local_58 < 0) {
                local_e8 = CONCAT44(aiStack_c8[aiStack_c8[3]] + 1,(undefined4)local_e8);
              }
              else {
                aiStack_a0[(longlong)local_58 * 8] = aiStack_c8[aiStack_c8[3]] + 1;
              }
              *(short *)auStack_e0[aiStack_c8[3]] = *(short *)auStack_e0[aiStack_c8[3]] + 1;
              iVar8 = iVar8 + 1;
              psVar5 = psVar5 + 6;
            } while (iVar8 < *(int *)(param_1 + 0x14c));
          }
          FUN_7ff67413a4d0(&local_f8);
          lVar1 = local_130[3];
          lVar4 = *(longlong *)(param_1 + 0x18);
          FUN_7ff674143c80(local_130[3],*(undefined8 *)(lVar4 + 0x108),
                           *(undefined8 *)(lVar4 + 0x120));
          local_130[0] = lVar1;
          (*(code *)0x7ffddd12d780)(lVar4 + 0x18);
          FUN_7ff6741349a0(lVar4,local_130);
          (*(code *)0x7ffddd12d880)(lVar4 + 0x18);
          FUN_7ff674132010(local_130 + 1);
        }
      }
      return 1;
    }
    local_148 = *(undefined8 *)(param_1 + 0x88);
    local_150 = CONCAT44(local_150._4_4_,(int)local_158);
    local_158 = CONCAT44(local_158._4_4_,*(undefined4 *)(param_1 + 0x80));
    local_168 = CONCAT44(local_168._4_4_,(int)local_170);
    local_170 = (wchar_t *)CONCAT44(local_170._4_4_,(int)local_178);
    pwVar7 = 
    L"[%s], %s; failed to contract (bank payment only) guild craft, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, contractQuota:%d, recipeId:%u, designatedRecipient:%d, recipientPcId:0x%I64X, recipientName:%s"
    ;
    uVar6 = 0x196;
    local_160 = (int)*(short *)(param_1 + 0x7c);
  }
  else {
    cVar2 = CacheDB__TryToContractGuildCraft(local_138,param_1);
    local_148 = param_1 + 0x90;
    if (cVar2 != '\0') {
      local_150 = *(undefined8 *)(param_1 + 0x88);
      local_158 = CONCAT44(local_158._4_4_,(int)*(char *)(param_1 + 0x84));
      local_160 = *(undefined4 *)(param_1 + 0x80);
      local_168 = CONCAT44(local_168._4_4_,(int)*(short *)(param_1 + 0x7c));
      local_170 = (wchar_t *)CONCAT44(local_170._4_4_,(int)*(char *)(param_1 + 0x7b));
      local_178 = CONCAT44(local_178._4_4_,(int)*(char *)(param_1 + 0x7a));
      local_188 = *(longlong *)(param_1 + 0x30);
      local_190 = *(undefined8 *)(param_1 + 0x28);
      local_198 = *(undefined8 *)(param_1 + 0x20);
      local_1a0 = L"ContractGuildCraftJob::handleJob";
      local_1a8 = L"prop tran job";
      local_180 = param_1 + 0x38;
      FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x1ce,
                       L"[%s], %s; succeeded to try contract guild craft, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, contractQuota:%d, recipeId:%u, designatedRecipient:%d, recipientPcId:0x%I64X, recipientName:%s"
                      );
      local_130[0] = (**(code **)(*DAT_7ff67421fd50 + 0x18))
                               (DAT_7ff67421fd50,0xc0,L"PropertyTransactionJobContext.cpp",0x1d0);
      if (local_130[0] != 0) {
        local_1a8 = *(wchar_t **)(param_1 + 0x1d0);
        local_168 = param_1 + 0xd4;
        local_158 = *(undefined8 *)(param_1 + 0x1d8);
        local_160 = *(undefined4 *)(param_1 + 0x14c);
        local_178 = CONCAT71(local_178._1_7_,*(undefined1 *)(param_1 + 0x7b));
        local_180 = CONCAT71(local_180._1_7_,*(undefined1 *)(param_1 + 0x7a));
        local_190 = *(undefined8 *)(param_1 + 0x28);
        local_198 = *(undefined8 *)(param_1 + 0x20);
        local_1a0 = *(wchar_t **)(param_1 + 0x10);
        local_188 = param_1 + 0x38;
        local_170 = local_1a8;
        lVar4 = FUN_7ff674116070(local_130[0],*(undefined8 *)(param_1 + 0x18),
                                 *(undefined8 *)(param_1 + 0x30),*(undefined4 *)(param_1 + 8));
      }
      if (lVar4 == 0) {
        return 1;
      }
      PropertyTransactionSync__Sync(lVar4);
      return 1;
    }
    local_148 = *(undefined8 *)(param_1 + 0x88);
    local_150 = CONCAT44(local_150._4_4_,(int)*(char *)(param_1 + 0x84));
    local_158 = CONCAT44(local_158._4_4_,*(undefined4 *)(param_1 + 0x80));
    local_168 = CONCAT44(local_168._4_4_,(int)*(char *)(param_1 + 0x7b));
    local_170 = (wchar_t *)CONCAT44(local_170._4_4_,(int)*(char *)(param_1 + 0x7a));
    pwVar7 = 
    L"[%s], %s; failed to try to contract guild craft, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, contractQuota:%d, recipeId:%u, designatedRecipient:%d, recipientPcId:0x%I64X, recipientName:%s"
    ;
    uVar6 = 0x1c2;
    local_160 = (int)*(short *)(param_1 + 0x7c);
  }
  local_140 = param_1 + 0x90;
  local_178 = param_1 + 0x38;
  local_180 = *(undefined8 *)(param_1 + 0x30);
  local_188 = *(undefined8 *)(param_1 + 0x28);
  local_190 = *(undefined8 *)(param_1 + 0x20);
  local_198 = CONCAT44(local_198._4_4_,local_138[0]);
  local_1a0 = L"ContractGuildCraftJob::handleJob";
  local_1a8 = L"prop tran job";
  FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",uVar6,pwVar7);
  if (local_138[0] == 2) {
    *param_2 = 0x77;
  }
  else {
    *param_2 = 3;
  }
  return 0;
}



// ===== sub_8F720  DonateGuildCraftNormalMaterialJob__verifyParameter  size=623 =====

undefined1 DonateGuildCraftNormalMaterialJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int *piVar4;
  longlong lVar5;
  undefined8 uVar6;
  wchar_t *pwVar7;
  int iVar8;
  int iVar9;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar10;
  undefined8 in_stack_ffffffffffffff90;
  undefined4 uVar12;
  longlong lVar11;
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar14;
  longlong lVar13;
  undefined8 in_stack_ffffffffffffffa0;
  undefined4 uVar16;
  longlong lVar15;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar18;
  undefined8 uVar17;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar20;
  undefined8 uVar19;
  
  uVar18 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar20 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar12 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  uVar14 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  uVar16 = (undefined4)((ulonglong)in_stack_ffffffffffffffa0 >> 0x20);
  cVar2 = PropertyTransactionJobContext__verifyParameter();
  if (cVar2 == '\0') {
    return 0;
  }
  if (((((*(longlong *)(param_1 + 0x18) != 0) &&
        (lVar11 = *(longlong *)(param_1 + 0x28), lVar11 != 0)) &&
       (lVar13 = *(longlong *)(param_1 + 0x30), lVar13 != 0)) &&
      ((lVar15 = *(longlong *)(param_1 + 0x38), lVar15 != 0 &&
       (iVar1 = *(int *)(param_1 + 0x84), 0 < iVar1)))) &&
     (iVar9 = *(int *)(param_1 + 0x100), 0 < iVar9)) {
    iVar8 = 0;
    if (*(longlong *)(param_1 + 0x10) == 0) {
      iVar3 = 0;
    }
    else {
      iVar3 = *(int *)(*(longlong *)(param_1 + 0x10) + 0x20);
    }
    if (iVar9 == iVar3) {
      if (0 < iVar9) {
        piVar4 = (int *)(param_1 + 0x90);
        do {
          if (((piVar4[-2] == 0) || ((short)piVar4[-1] < 1)) || (*piVar4 < 1)) {
            lVar5 = (longlong)iVar8;
            FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x217,
                             L"[%s], %s; invalid material, index:%d, itemDataId:%u, itemLevel:%d, itemAmount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcId:0x%I64X, pcName:%s, materialQuota:%d, materialCount:%d"
                             ,L"prop tran job",L"DonateGuildCraftNormalMaterialJob::verifyParameter"
                             ,CONCAT44(uVar10,iVar8),
                             CONCAT44(uVar12,*(undefined4 *)(param_1 + 0x88 + lVar5 * 0xc)),
                             CONCAT44(uVar14,(int)*(short *)(param_1 + 0x8c + lVar5 * 0xc)),
                             CONCAT44(uVar16,*(undefined4 *)(param_1 + (lVar5 * 3 + 0x24) * 4)),
                             *(undefined8 *)(param_1 + 0x20),lVar11,lVar13,lVar15,param_1 + 0x40,
                             iVar1,iVar9);
            goto LAB_7ff67410f959;
          }
          iVar8 = iVar8 + 1;
          piVar4 = piVar4 + 3;
        } while (iVar8 < iVar9);
      }
      cVar2 = FUN_7ff67410e350(param_1 + 0x88,iVar9);
      if (cVar2 != '\0') {
        return 1;
      }
      uVar19 = CONCAT44(uVar20,iVar9);
      uVar17 = CONCAT44(uVar18,iVar1);
      pwVar7 = 
      L"[%s], %s; not same item, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcId:0x%I64X, pcName:%s, materialQuota:%d, materialCount:%d"
      ;
      uVar6 = 0x21e;
      goto LAB_7ff67410f92a;
    }
  }
  pwVar7 = 
  L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcId:0x%I64X, pcName:%s, materialQuota:%d, materialCount:%d"
  ;
  uVar19 = CONCAT44(uVar20,*(undefined4 *)(param_1 + 0x100));
  uVar6 = 0x20f;
  uVar17 = CONCAT44(uVar18,*(undefined4 *)(param_1 + 0x84));
  lVar15 = *(longlong *)(param_1 + 0x38);
  lVar13 = *(longlong *)(param_1 + 0x30);
  lVar11 = *(longlong *)(param_1 + 0x28);
LAB_7ff67410f92a:
  FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",uVar6,pwVar7,L"prop tran job",
                   L"DonateGuildCraftNormalMaterialJob::verifyParameter",
                   *(undefined8 *)(param_1 + 0x20),lVar11,lVar13,lVar15,param_1 + 0x40,uVar17,uVar19
                  );
LAB_7ff67410f959:
  *param_2 = 0x79;
  return 0;
}



// ===== sub_8F990  DonateGuildCraftNormalMaterialJob__handleJob  size=525 =====

undefined8 DonateGuildCraftNormalMaterialJob__handleJob(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  char cVar4;
  undefined2 uVar5;
  undefined8 *puVar6;
  int local_res18 [2];
  undefined8 *local_res20;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar8;
  undefined8 uVar9;
  
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar9 = 0xfffffffffffffffe;
  local_res18[0] = 0;
  cVar4 = CacheDB__TryToDonateGuildCraftNormalMaterial(local_res18,param_1);
  if (cVar4 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x22a,
                     L"[%s], %s; failed to try to donate guild craft normal material, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcId:0x%I64X, pcName:%s, materialQuota:%d, materialCount:%d"
                     ,L"prop tran job",L"DonateGuildCraftNormalMaterialJob::handleJob",
                     CONCAT44(uVar7,local_res18[0]),*(undefined8 *)(param_1 + 0x20),
                     *(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x30),
                     *(undefined8 *)(param_1 + 0x38),param_1 + 0x40,*(undefined4 *)(param_1 + 0x84),
                     *(undefined4 *)(param_1 + 0x100),uVar9);
    uVar5 = 0x5d;
    if (local_res18[0] == 2) {
      uVar5 = 0x7a;
    }
    *param_2 = uVar5;
    uVar9 = 0;
  }
  else {
    lVar1 = param_1 + 0x40;
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x236,
                     L"[%s], %s; succeeded to try to donate guild craft normal material, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcId:0x%I64X, pcName:%s, materialQuota:%d, materialCount:%d"
                     ,L"prop tran job",L"DonateGuildCraftNormalMaterialJob::handleJob",
                     *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),*(undefined8 *)(param_1 + 0x38),lVar1,
                     CONCAT44(uVar8,*(undefined4 *)(param_1 + 0x84)),
                     *(undefined4 *)(param_1 + 0x100));
    puVar6 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0xa8,L"PropertyTransactionJobContext.cpp",0x238);
    local_res20 = puVar6;
    if (puVar6 == (undefined8 *)0x0) {
      puVar6 = (undefined8 *)0x0;
    }
    else {
      uVar9 = *(undefined8 *)(param_1 + 0x30);
      uVar2 = *(undefined8 *)(param_1 + 0x28);
      uVar3 = *(undefined8 *)(param_1 + 0x20);
      FUN_7ff67410d430(puVar6,*(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x38),
                       *(undefined4 *)(param_1 + 8),uVar9,*(undefined8 *)(param_1 + 0x10));
      *puVar6 = &DAT_7ff6741de650;
      puVar6[9] = uVar3;
      puVar6[10] = uVar2;
      puVar6[0xb] = uVar9;
      *(undefined2 *)(puVar6 + 0xc) = 0;
      if (lVar1 != 0) {
        (*(code *)0x761269a8)(puVar6 + 0xc,0x21,lVar1);
      }
    }
    if (puVar6 != (undefined8 *)0x0) {
      PropertyTransactionSync__Sync(puVar6);
    }
    uVar9 = 1;
  }
  return uVar9;
}



// ===== sub_8FBA0  DonateGuildCraftBrandMaterialJob__verifyParameter  size=652 =====

ulonglong DonateGuildCraftBrandMaterialJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  int iVar1;
  int iVar2;
  ulonglong uVar3;
  int *piVar4;
  longlong lVar5;
  uint *puVar6;
  undefined8 uVar7;
  wchar_t *pwVar8;
  int iVar9;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar10;
  undefined8 in_stack_ffffffffffffff90;
  undefined4 uVar12;
  longlong lVar11;
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar14;
  longlong lVar13;
  undefined8 in_stack_ffffffffffffffa0;
  undefined4 uVar16;
  longlong lVar15;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar17;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar18;
  
  uVar17 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar18 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar12 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  uVar14 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  uVar16 = (undefined4)((ulonglong)in_stack_ffffffffffffffa0 >> 0x20);
  uVar3 = PropertyTransactionJobContext__verifyParameter();
  if ((char)uVar3 == '\0') {
    return uVar3;
  }
  if (((((*(longlong *)(param_1 + 0x18) != 0) &&
        (lVar11 = *(longlong *)(param_1 + 0x28), lVar11 != 0)) &&
       (lVar13 = *(longlong *)(param_1 + 0x30), lVar13 != 0)) &&
      ((lVar15 = *(longlong *)(param_1 + 0x38), lVar15 != 0 &&
       (iVar1 = *(int *)(param_1 + 0x84), 0 < iVar1)))) &&
     (iVar2 = *(int *)(param_1 + 0x100), 0 < iVar2)) {
    iVar9 = 0;
    if (*(longlong *)(param_1 + 0x10) == 0) {
      piVar4 = (int *)0x0;
    }
    else {
      piVar4 = (int *)(ulonglong)*(uint *)(*(longlong *)(param_1 + 0x10) + 0x20);
    }
    if (iVar2 == (int)piVar4) {
      if (0 < iVar2) {
        piVar4 = (int *)(param_1 + 0x90);
        do {
          if (((piVar4[-2] == 0) || ((char)piVar4[-1] < '\x01')) || (*piVar4 < 1)) {
            lVar5 = (longlong)iVar9;
            uVar3 = FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x277,
                                     L"[%s], %s; invalid material, index:%d, brandId:%u, conditionType:%d, amount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcId:0x%I64X, pcName:%s, materialQuota:%d, materialCount:%d"
                                     ,L"prop tran job",
                                     L"DonateGuildCraftBrandMaterialJob::verifyParameter",
                                     CONCAT44(uVar10,iVar9),
                                     CONCAT44(uVar12,*(undefined4 *)(param_1 + 0x88 + lVar5 * 0xc)),
                                     CONCAT44(uVar14,(int)*(char *)(param_1 + 0x8c + lVar5 * 0xc)),
                                     CONCAT44(uVar16,*(undefined4 *)
                                                      (param_1 + (lVar5 * 3 + 0x24) * 4)),
                                     *(undefined8 *)(param_1 + 0x20),lVar11,lVar13,lVar15,
                                     param_1 + 0x40,iVar1,iVar2);
            goto LAB_7ff67410fdf6;
          }
          iVar9 = iVar9 + 1;
          piVar4 = piVar4 + 3;
        } while (iVar9 < iVar2);
      }
      puVar6 = (uint *)(param_1 + 0x88);
      if ((puVar6 != (uint *)0x0) && (iVar9 = 1, 1 < iVar2)) {
        do {
          piVar4 = (int *)(ulonglong)*puVar6;
          if ((puVar6[3] != *puVar6) && (piVar4 = (int *)0x0, (char)puVar6[4] != (char)puVar6[1])) {
            pwVar8 = 
            L"[%s], %s; not same items, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcId:0x%I64X, pcName:%s, materialQuota:%d, materialCount:%d"
            ;
            uVar7 = 0x27e;
            goto LAB_7ff67410fdc7;
          }
          iVar9 = iVar9 + 1;
          puVar6 = puVar6 + 3;
        } while (iVar9 < iVar2);
      }
      return CONCAT71((int7)((ulonglong)piVar4 >> 8),1);
    }
  }
  iVar2 = *(int *)(param_1 + 0x100);
  pwVar8 = 
  L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcId:0x%I64X, pcName:%s, materialQuota:%d, materialCount:%d"
  ;
  iVar1 = *(int *)(param_1 + 0x84);
  uVar7 = 0x26f;
  lVar15 = *(longlong *)(param_1 + 0x38);
  lVar13 = *(longlong *)(param_1 + 0x30);
  lVar11 = *(longlong *)(param_1 + 0x28);
LAB_7ff67410fdc7:
  uVar3 = FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",uVar7,pwVar8,L"prop tran job",
                           L"DonateGuildCraftBrandMaterialJob::verifyParameter",
                           *(undefined8 *)(param_1 + 0x20),lVar11,lVar13,lVar15,param_1 + 0x40,
                           CONCAT44(uVar17,iVar1),CONCAT44(uVar18,iVar2));
LAB_7ff67410fdf6:
  *param_2 = 0x79;
  return uVar3 & 0xffffffffffffff00;
}



// ===== sub_8FE30  DonateGuildCraftBrandMaterialJob__handleJob  size=525 =====

undefined8 DonateGuildCraftBrandMaterialJob__handleJob(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  char cVar4;
  undefined2 uVar5;
  undefined8 *puVar6;
  int local_res18 [2];
  undefined8 *local_res20;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar8;
  undefined8 uVar9;
  
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar9 = 0xfffffffffffffffe;
  local_res18[0] = 0;
  cVar4 = CacheDB__TryToDonateGuildCraftBrandMaterial(local_res18,param_1);
  if (cVar4 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x28a,
                     L"[%s], %s; failed to try to donate guild craft brand material, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcId:0x%I64X, pcName:%s, materialQuota:%d, materialCount:%d"
                     ,L"prop tran job",L"DonateGuildCraftBrandMaterialJob::handleJob",
                     CONCAT44(uVar7,local_res18[0]),*(undefined8 *)(param_1 + 0x20),
                     *(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x30),
                     *(undefined8 *)(param_1 + 0x38),param_1 + 0x40,*(undefined4 *)(param_1 + 0x84),
                     *(undefined4 *)(param_1 + 0x100),uVar9);
    uVar5 = 0x5d;
    if (local_res18[0] == 2) {
      uVar5 = 0x7c;
    }
    *param_2 = uVar5;
    uVar9 = 0;
  }
  else {
    lVar1 = param_1 + 0x40;
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x296,
                     L"[%s], %s; succeeded to try to donate guild craft brand material, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcId:0x%I64X, pcName:%s, materialQuota:%d, materialCount:%d"
                     ,L"prop tran job",L"DonateGuildCraftBrandMaterialJob::handleJob",
                     *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),*(undefined8 *)(param_1 + 0x38),lVar1,
                     CONCAT44(uVar8,*(undefined4 *)(param_1 + 0x84)),
                     *(undefined4 *)(param_1 + 0x100));
    puVar6 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0xa8,L"PropertyTransactionJobContext.cpp",0x298);
    local_res20 = puVar6;
    if (puVar6 == (undefined8 *)0x0) {
      puVar6 = (undefined8 *)0x0;
    }
    else {
      uVar9 = *(undefined8 *)(param_1 + 0x30);
      uVar2 = *(undefined8 *)(param_1 + 0x28);
      uVar3 = *(undefined8 *)(param_1 + 0x20);
      FUN_7ff67410d430(puVar6,*(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x38),
                       *(undefined4 *)(param_1 + 8),uVar9,*(undefined8 *)(param_1 + 0x10));
      *puVar6 = &DAT_7ff6741de6a0;
      puVar6[9] = uVar3;
      puVar6[10] = uVar2;
      puVar6[0xb] = uVar9;
      *(undefined2 *)(puVar6 + 0xc) = 0;
      if (lVar1 != 0) {
        (*(code *)0x761269a8)(puVar6 + 0xc,0x21,lVar1);
      }
    }
    if (puVar6 != (undefined8 *)0x0) {
      PropertyTransactionSync__Sync(puVar6);
    }
    uVar9 = 1;
  }
  return uVar9;
}



// ===== sub_90040  TakeGuildCraftJob__verifyParameter  size=254 =====

undefined8 TakeGuildCraftJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  
  cVar1 = PropertyTransactionJobContext__verifyParameter();
  if (cVar1 != '\0') {
    if ((((*(longlong *)(param_1 + 0x18) != 0) && (*(longlong *)(param_1 + 0x28) != 0)) &&
        (*(longlong *)(param_1 + 0x30) != 0)) &&
       (((*(longlong *)(param_1 + 0x38) != 0 && (*(int *)(param_1 + 0x84) != 0)) &&
        ((0 < *(short *)(param_1 + 0x88) && (0 < *(int *)(param_1 + 0x8c))))))) {
      return 1;
    }
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x2cb,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcId:0x%I64X, pcName:%s, itemDataId:%u, itemLevel:%d, itemAmount:%d"
                     ,L"prop tran job",L"TakeGuildCraftJob::verifyParameter",
                     *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),*(undefined8 *)(param_1 + 0x38),param_1 + 0x40,
                     *(undefined4 *)(param_1 + 0x84),(int)*(short *)(param_1 + 0x88),
                     *(undefined4 *)(param_1 + 0x8c));
    *param_2 = 0x7f;
  }
  return 0;
}



// ===== sub_90140  TakeGuildCraftJob__handleJob  size=587 =====

undefined8 TakeGuildCraftJob__handleJob(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  char cVar4;
  undefined2 uVar5;
  undefined8 uVar6;
  undefined8 *puVar7;
  int local_res18 [2];
  undefined8 *local_res20;
  undefined8 in_stack_ffffffffffffff68;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffff90;
  undefined4 uVar9;
  
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffff68 >> 0x20);
  local_res18[0] = 0;
  cVar4 = CacheDB__TryToTakeGuildCraft(local_res18,param_1);
  if (cVar4 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x2d7,
                     L"[%s], %s; failed to try to take guild craft, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcId:0x%I64X, pcName:%s, itemDataId:%u, itemLevel:%d, itemAmount:%d"
                     ,L"prop tran job",L"TakeGuildCraftJob::handleJob",
                     CONCAT44(uVar8,local_res18[0]),*(undefined8 *)(param_1 + 0x20),
                     *(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x30),
                     *(undefined8 *)(param_1 + 0x38),param_1 + 0x40,*(undefined4 *)(param_1 + 0x84),
                     (int)*(short *)(param_1 + 0x88),*(undefined4 *)(param_1 + 0x8c));
    uVar5 = 0x5d;
    if (local_res18[0] == 2) {
      uVar5 = 0x80;
    }
    *param_2 = uVar5;
    uVar6 = 0;
  }
  else {
    lVar1 = param_1 + 0x40;
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x2e3,
                     L"[%s], %s; succeeded to try to take guild craft, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcId:0x%I64X, pcName:%s, itemDataId:%u, itemLevel:%d, itemAmount:%d"
                     ,L"prop tran job",L"TakeGuildCraftJob::handleJob",
                     *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),*(undefined8 *)(param_1 + 0x38),lVar1,
                     CONCAT44(uVar9,*(undefined4 *)(param_1 + 0x84)),(int)*(short *)(param_1 + 0x88)
                     ,*(undefined4 *)(param_1 + 0x8c));
    puVar7 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0xa8,L"PropertyTransactionJobContext.cpp",0x2e5);
    local_res20 = puVar7;
    if (puVar7 == (undefined8 *)0x0) {
      puVar7 = (undefined8 *)0x0;
    }
    else {
      uVar8 = *(undefined4 *)(param_1 + 0x8c);
      uVar6 = *(undefined8 *)(param_1 + 0x30);
      uVar2 = *(undefined8 *)(param_1 + 0x28);
      uVar3 = *(undefined8 *)(param_1 + 0x20);
      FUN_7ff67410d430(puVar7,*(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x38),
                       *(undefined4 *)(param_1 + 8),uVar6,*(undefined8 *)(param_1 + 0x10));
      *puVar7 = &DAT_7ff6741de6f0;
      puVar7[9] = uVar3;
      puVar7[10] = uVar2;
      puVar7[0xb] = uVar6;
      *(undefined4 *)((longlong)puVar7 + 0xa4) = uVar8;
      *(undefined2 *)(puVar7 + 0xc) = 0;
      if (lVar1 != 0) {
        (*(code *)0x761269a8)(puVar7 + 0xc,0x21,lVar1);
      }
    }
    if (puVar7 != (undefined8 *)0x0) {
      PropertyTransactionSync__Sync(puVar7);
    }
    uVar6 = 1;
  }
  return uVar6;
}



// ===== sub_90440  DonateGuildUniformMaterialJob__Initialize  size=930 =====

undefined8
DonateGuildUniformMaterialJob__Initialize(longlong param_1,longlong *param_2,longlong *param_3)

{
  short *psVar1;
  longlong lVar2;
  longlong lVar3;
  char cVar4;
  short sVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  longlong *plVar8;
  int iVar9;
  int iVar10;
  wchar_t *pwVar11;
  int iVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  
  if ((*param_2 == 0) || (*param_3 == 0)) {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x315,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p, fpc:0x%p",
                     L"prop tran job",L"DonateGuildUniformMaterialJob::Initialize",*param_2,*param_3
                    );
    FUN_7ff674131110(L"PropertyTransactionJobContext.cpp",0x315,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p, fpc:0x%p",
                     L"prop tran job",L"DonateGuildUniformMaterialJob::Initialize",*param_2,*param_3
                    );
    return 0;
  }
  plVar8 = (longlong *)(*param_3 + 0x28);
  (**(code **)(*plVar8 + 8))(plVar8,"hiqqqqiCQqqcbhbhss;Cihi;",2);
  cVar4 = FUN_7ff67413acb0(*param_3,5,param_1 + 0x18,param_1 + 0x20,(undefined8 *)(param_1 + 0x28),
                           (undefined8 *)(param_1 + 0x30),(undefined4 *)(param_1 + 0x38));
  if (cVar4 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",799,
                     L"[%s], %s; failed to decompose packet",L"prop tran job",
                     L"DonateGuildUniformMaterialJob::Initialize");
    uVar6 = 0;
  }
  else {
    uVar17 = *(undefined4 *)(param_1 + 0xb4);
    uVar16 = *(undefined4 *)(param_1 + 0x38);
    uVar6 = *(undefined8 *)(param_1 + 0x30);
    uVar15 = *(undefined8 *)(param_1 + 0x28);
    uVar14 = *(undefined8 *)(param_1 + 0x20);
    uVar13 = *(undefined8 *)(param_1 + 0x18);
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x322,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X, itemAmountLimit:%d, materialCount:%d"
                     ,L"prop tran job",L"DonateGuildUniformMaterialJob::Initialize",uVar13,uVar14,
                     uVar15,uVar6,uVar16,uVar17);
    lVar2 = *(longlong *)(param_1 + 0x10);
    lVar3 = *param_3;
    if (((lVar2 == 0) || (lVar3 == 0)) || (*(longlong *)(lVar2 + 0x18) != 0)) {
LAB_7ff674110733:
      pwVar11 = L"[%s], %s; failed to decompose packet; sync params";
      uVar7 = 0x325;
LAB_7ff674110740:
      FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",uVar7,pwVar11,L"prop tran job",
                       L"DonateGuildUniformMaterialJob::Initialize",uVar13,uVar14,uVar15,uVar6,
                       uVar16,uVar17);
      uVar6 = 0;
    }
    else {
      sVar5 = FUN_7ff67413a9a0(lVar3 + 0x28,
                               (ulonglong)*(uint *)(lVar3 + 0x40) + *(longlong *)(lVar3 + 8),
                               *(int *)(lVar3 + 0x10) - *(uint *)(lVar3 + 0x40));
      iVar10 = 0;
      if (0 < sVar5) {
        uVar7 = (**(code **)(*DAT_7ff67421fd50 + 0x20))
                          (DAT_7ff67421fd50,(longlong)sVar5 * 0x70,L"PropertyTransaction.cpp",0x14f)
        ;
        iVar12 = (int)sVar5;
        *(int *)(lVar2 + 0x20) = iVar12;
        iVar9 = 0;
        *(undefined8 *)(lVar2 + 0x18) = uVar7;
        if (0 < iVar12) {
          do {
            cVar4 = FUN_7ff67410ce70((longlong)iVar9 * 0x70 + *(longlong *)(lVar2 + 0x18),iVar9 + 1,
                                     lVar3);
            if (cVar4 == '\0') goto LAB_7ff674110733;
            iVar9 = iVar9 + 1;
            *(int *)(lVar3 + 0x3c) =
                 *(int *)(lVar3 + 0x50 + (longlong)*(int *)(lVar3 + 0x5c) * 4) + 1;
            psVar1 = (short *)(lVar3 + 0x48 + (longlong)*(int *)(lVar3 + 0x5c) * 2);
            *psVar1 = *psVar1 + -1;
          } while (iVar9 < iVar12);
        }
      }
      FUN_7ff67413a910(lVar3 + 0x28);
      *(undefined1 *)(lVar2 + 0x24) = 1;
      lVar2 = *param_3;
      sVar5 = FUN_7ff67413a9a0(lVar2 + 0x28,
                               (ulonglong)*(uint *)(lVar2 + 0x40) + *(longlong *)(lVar2 + 8),
                               *(int *)(lVar2 + 0x10) - *(uint *)(lVar2 + 0x40));
      *(int *)(param_1 + 0xb4) = (int)sVar5;
      if (0 < sVar5) {
        do {
          lVar2 = param_1 + ((longlong)iVar10 * 3 + 0xf) * 4;
          if ((*param_3 == 0) ||
             (cVar4 = FUN_7ff67413acb0(*param_3,3,lVar2,lVar2 + 4,lVar2 + 8), cVar4 == '\0')) {
            pwVar11 = L"[%s], %s; failed to decompose packet; material params";
            uVar7 = 0x32c;
            goto LAB_7ff674110740;
          }
          lVar2 = *param_3;
          iVar10 = iVar10 + 1;
          *(int *)(lVar2 + 0x3c) = *(int *)(lVar2 + 0x50 + (longlong)*(int *)(lVar2 + 0x5c) * 4) + 1
          ;
          psVar1 = (short *)(lVar2 + 0x48 + (longlong)*(int *)(lVar2 + 0x5c) * 2);
          *psVar1 = *psVar1 + -1;
        } while (iVar10 < *(int *)(param_1 + 0xb4));
      }
      FUN_7ff67413a910(*param_3 + 0x28);
      lVar2 = *param_2;
      *(longlong *)(param_1 + 0xb8) = lVar2;
      FUN_7ff674081130(lVar2,L"PropertyTransactionJobContext.cpp",0x334);
      uVar6 = 1;
    }
  }
  return uVar6;
}



// ===== sub_907F0  DonateGuildUniformMaterialJob__ReplyFailure  size=774 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void DonateGuildUniformMaterialJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_198 [32];
  wchar_t *local_178;
  wchar_t *local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined4 local_148;
  undefined4 local_140;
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
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_198;
  if (*param_2 == 0) {
    local_168 = 0;
    local_170 = L"DonateGuildUniformMaterialJob::ReplyFailure";
    local_178 = L"prop tran job";
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x33c,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p");
    local_170 = (wchar_t *)*param_2;
    local_178 = L"DonateGuildUniformMaterialJob::ReplyFailure";
    FUN_7ff674131110(L"PropertyTransactionJobContext.cpp",0x33c,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"prop tran job");
  }
  else {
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
    local_f8 = 0xb2;
    FUN_7ff674096fd0(&local_e0,"hiqqqqECQqqcbQ;",2);
    local_120 = &local_100;
    FUN_7ff674132240(&local_120,&local_e0);
    local_168 = CONCAT44(local_168._4_4_,(int)*param_3);
    local_170 = *(wchar_t **)(param_1 + 0x30);
    local_178 = *(wchar_t **)(param_1 + 0x28);
    sVar2 = FUN_7ff674097190(local_128,5,*(undefined8 *)(param_1 + 0x18),
                             *(undefined8 *)(param_1 + 0x20));
    if (sVar2 == 0) {
      local_140 = *(undefined4 *)(param_1 + 0xb4);
      local_148 = *(undefined4 *)(param_1 + 0x38);
      local_150 = *(undefined8 *)(param_1 + 0x30);
      local_158 = *(undefined8 *)(param_1 + 0x28);
      local_160 = *(undefined8 *)(param_1 + 0x20);
      local_168 = *(undefined8 *)(param_1 + 0x18);
      local_170 = L"DonateGuildUniformMaterialJob::ReplyFailure";
      local_178 = L"prop tran job";
      FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x348,
                       L"[%s], %s; failed to compose donate guild uniform material failure packet, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X, itemAmountLimit:%d, materialCount:%d"
                      );
    }
    else if ((*(longlong *)(param_1 + 0x10) == 0) ||
            (cVar1 = FUN_7ff67410d340(*(longlong *)(param_1 + 0x10),local_128), cVar1 == '\0')) {
      local_140 = *(undefined4 *)(param_1 + 0xb4);
      local_148 = *(undefined4 *)(param_1 + 0x38);
      local_150 = *(undefined8 *)(param_1 + 0x30);
      local_158 = *(undefined8 *)(param_1 + 0x28);
      local_160 = *(undefined8 *)(param_1 + 0x20);
      local_168 = *(undefined8 *)(param_1 + 0x18);
      local_170 = L"DonateGuildUniformMaterialJob::ReplyFailure";
      local_178 = L"prop tran job";
      FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x34d,
                       L"[%s], %s; failed to compose donate guild uniform material failure packet, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X, itemAmountLimit:%d, materialCount:%d"
                      );
    }
    else {
      if (local_120 != (undefined **)0x0) {
        (**(code **)(*local_120 + 8))(local_120,local_118);
      }
      FUN_7ff674134550(*param_2,&local_120);
      local_140 = *(undefined4 *)(param_1 + 0xb4);
      local_148 = *(undefined4 *)(param_1 + 0x38);
      local_150 = *(undefined8 *)(param_1 + 0x30);
      local_158 = *(undefined8 *)(param_1 + 0x28);
      local_160 = *(undefined8 *)(param_1 + 0x20);
      local_168 = *(undefined8 *)(param_1 + 0x18);
      local_170 = L"DonateGuildUniformMaterialJob::ReplyFailure";
      local_178 = L"prop tran job";
      FUN_7ff674131d20(3,L"PropertyTransactionJobContext.cpp",0x353,
                       L"[%s], %s; sent donate guild uniform material failure ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X, itemAmountLimit:%d, materialCount:%d"
                      );
    }
    FUN_7ff674132010(&local_120);
  }
  return;
}



// ===== sub_90B00  DonateGuildUniformMaterialJob__verifyParameter  size=551 =====

undefined1 DonateGuildUniformMaterialJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int *piVar4;
  longlong lVar5;
  undefined8 uVar6;
  int iVar7;
  wchar_t *pwVar8;
  int iVar9;
  longlong lVar10;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar11;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar12;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar14;
  longlong lVar13;
  undefined8 in_stack_ffffffffffffffc0;
  undefined4 uVar16;
  longlong lVar15;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar18;
  undefined8 uVar17;
  undefined8 in_stack_ffffffffffffffd0;
  undefined4 uVar20;
  undefined8 uVar19;
  
  uVar18 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar20 = (undefined4)((ulonglong)in_stack_ffffffffffffffd0 >> 0x20);
  uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar12 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar14 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar16 = (undefined4)((ulonglong)in_stack_ffffffffffffffc0 >> 0x20);
  cVar2 = PropertyTransactionJobContext__verifyParameter();
  if (cVar2 == '\0') {
    return 0;
  }
  lVar10 = *(longlong *)(param_1 + 0x20);
  if ((((0 < lVar10) && (lVar13 = *(longlong *)(param_1 + 0x28), 0 < lVar13)) &&
      (lVar15 = *(longlong *)(param_1 + 0x30), 0 < lVar15)) &&
     ((iVar1 = *(int *)(param_1 + 0x38), 0 < iVar1 && (iVar9 = *(int *)(param_1 + 0xb4), 0 < iVar9))
     )) {
    iVar7 = 0;
    if (*(longlong *)(param_1 + 0x10) == 0) {
      iVar3 = 0;
    }
    else {
      iVar3 = *(int *)(*(longlong *)(param_1 + 0x10) + 0x20);
    }
    if (iVar3 == iVar9) {
      if (0 < iVar9) {
        piVar4 = (int *)(param_1 + 0x44);
        do {
          if (((piVar4[-2] == 0) || ((short)piVar4[-1] < 1)) || (*piVar4 < 1)) {
            lVar5 = (longlong)iVar7;
            FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x368,
                             L"[%s], %s; invalid material, index:%d, itemDataId:%u, itemLevel:%d, itemAmount:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X, itemAmountLimit:%d, materialCount:%d"
                             ,L"prop tran job",L"DonateGuildUniformMaterialJob::verifyParameter",
                             CONCAT44(uVar11,iVar7),
                             CONCAT44(uVar12,*(undefined4 *)(param_1 + (lVar5 * 3 + 0xf) * 4)),
                             CONCAT44(uVar14,(int)*(short *)(param_1 + 0x40 + lVar5 * 0xc)),
                             CONCAT44(uVar16,*(undefined4 *)(param_1 + 0x44 + lVar5 * 0xc)),
                             *(undefined8 *)(param_1 + 0x18),lVar10,lVar13,lVar15,iVar1,iVar9);
            goto LAB_7ff674110cf2;
          }
          iVar7 = iVar7 + 1;
          piVar4 = piVar4 + 3;
        } while (iVar7 < iVar9);
      }
      cVar2 = FUN_7ff67410e350(param_1 + 0x3c,iVar9);
      if (cVar2 != '\0') {
        return 1;
      }
      uVar19 = CONCAT44(uVar20,iVar9);
      uVar17 = CONCAT44(uVar18,iVar1);
      pwVar8 = 
      L"[%s], %s; not same item, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X, itemAmountLimit:%d, materialCount:%d"
      ;
      uVar6 = 0x36f;
      goto LAB_7ff674110cbe;
    }
  }
  pwVar8 = 
  L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X, itemAmountLimit:%d, materialCount:%d"
  ;
  uVar6 = 0x361;
  uVar19 = CONCAT44(uVar20,*(undefined4 *)(param_1 + 0xb4));
  uVar17 = CONCAT44(uVar18,*(undefined4 *)(param_1 + 0x38));
  lVar15 = *(longlong *)(param_1 + 0x30);
  lVar13 = *(longlong *)(param_1 + 0x28);
LAB_7ff674110cbe:
  FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",uVar6,pwVar8,L"prop tran job",
                   L"DonateGuildUniformMaterialJob::verifyParameter",*(undefined8 *)(param_1 + 0x18)
                   ,lVar10,lVar13,lVar15,uVar17,uVar19);
LAB_7ff674110cf2:
  *param_2 = 0x85;
  return 0;
}



// ===== sub_90D30  DonateGuildUniformMaterialJob__handleJob  size=469 =====

undefined8 DonateGuildUniformMaterialJob__handleJob(longlong param_1,undefined2 *param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  char cVar3;
  undefined2 uVar4;
  undefined8 uVar5;
  undefined8 *puVar6;
  int local_res18 [2];
  undefined8 *local_res20;
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar8;
  
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  local_res18[0] = 0;
  cVar3 = CacheDB__TryToDonateGuildUniformMaterial(local_res18,param_1);
  if (cVar3 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x37b,
                     L"[%s], %s; failed to try to donate guild uniform material, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X, itemAmountLimit:%d, materialCount:%d"
                     ,L"prop tran job",L"DonateGuildUniformMaterialJob::handleJob",
                     CONCAT44(uVar7,local_res18[0]),*(undefined8 *)(param_1 + 0x18),
                     *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),*(undefined4 *)(param_1 + 0x38),
                     *(undefined4 *)(param_1 + 0xb4));
    uVar4 = 0x5d;
    if (local_res18[0] == 2) {
      uVar4 = 0x86;
    }
    *param_2 = uVar4;
    uVar5 = 0;
  }
  else {
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x386,
                     L"[%s], %s; succeeded to try to donate guild uniform material, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X, itemAmountLimit:%d, materialCount:%d"
                     ,L"prop tran job",L"DonateGuildUniformMaterialJob::handleJob",
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                     *(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x30),
                     CONCAT44(uVar8,*(undefined4 *)(param_1 + 0x38)),*(undefined4 *)(param_1 + 0xb4)
                    );
    puVar6 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x60,L"PropertyTransactionJobContext.cpp",0x388);
    local_res20 = puVar6;
    if (puVar6 == (undefined8 *)0x0) {
      puVar6 = (undefined8 *)0x0;
    }
    else {
      uVar5 = *(undefined8 *)(param_1 + 0x28);
      uVar1 = *(undefined8 *)(param_1 + 0x20);
      uVar2 = *(undefined8 *)(param_1 + 0x18);
      FUN_7ff67410d430(puVar6,*(undefined8 *)(param_1 + 0xb8),*(undefined8 *)(param_1 + 0x30),
                       *(undefined4 *)(param_1 + 8),uVar5,*(undefined8 *)(param_1 + 0x10));
      *puVar6 = &DAT_7ff6741de740;
      puVar6[9] = uVar2;
      puVar6[10] = uVar1;
      puVar6[0xb] = uVar5;
    }
    if (puVar6 != (undefined8 *)0x0) {
      PropertyTransactionSync__Sync(puVar6);
    }
    uVar5 = 1;
  }
  return uVar5;
}



// ===== sub_90FB0  IncreaseGuildUniformRegistrationQuotaJob__Initialize  size=696 =====

undefined8
IncreaseGuildUniformRegistrationQuotaJob__Initialize
          (longlong param_1,longlong *param_2,longlong *param_3)

{
  short *psVar1;
  short *psVar2;
  longlong lVar3;
  longlong lVar4;
  char cVar5;
  short sVar6;
  longlong *plVar7;
  int iVar8;
  int iVar9;
  undefined8 uVar10;
  wchar_t *pwVar11;
  short *psVar12;
  short *psVar13;
  
  if ((*param_2 == 0) || (*param_3 == 0)) {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x3b5,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p, fpc:0x%p",
                     L"prop tran job",L"IncreaseGuildUniformRegistrationQuotaJob::Initialize",
                     *param_2,*param_3);
    FUN_7ff674131110(L"PropertyTransactionJobContext.cpp",0x3b5,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p, fpc:0x%p",
                     L"prop tran job",L"IncreaseGuildUniformRegistrationQuotaJob::Initialize",
                     *param_2,*param_3);
    return 0;
  }
  plVar7 = (longlong *)(*param_3 + 0x28);
  (**(code **)(*plVar7 + 8))(plVar7,"hiqqqhhhCQqqcbhbhss;",2);
  psVar1 = (short *)(param_1 + 0x34);
  psVar2 = (short *)(param_1 + 0x32);
  psVar12 = psVar2;
  psVar13 = psVar1;
  cVar5 = FUN_7ff67413acb0(*param_3,6,param_1 + 0x18,param_1 + 0x20,(undefined8 *)(param_1 + 0x28),
                           (short *)(param_1 + 0x30),psVar2,psVar1);
  if (cVar5 == '\0') {
    pwVar11 = L"[%s], %s; failed to decompose packet";
    uVar10 = 0x3c0;
  }
  else {
    psVar13 = *(short **)(param_1 + 0x20);
    psVar12 = *(short **)(param_1 + 0x18);
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x3c3,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, increasedRegistrationQuota:%d, defaultRegistrationQuota:%d, maxRegistrationQuota:%d"
                     ,L"prop tran job",L"IncreaseGuildUniformRegistrationQuotaJob::Initialize",
                     psVar12,psVar13,*(undefined8 *)(param_1 + 0x28),(int)*(short *)(param_1 + 0x30)
                     ,(int)*psVar2,(int)*psVar1);
    lVar3 = *(longlong *)(param_1 + 0x10);
    lVar4 = *param_3;
    if (((lVar3 != 0) && (lVar4 != 0)) && (*(longlong *)(lVar3 + 0x18) == 0)) {
      sVar6 = FUN_7ff67413a9a0(lVar4 + 0x28,
                               (ulonglong)*(uint *)(lVar4 + 0x40) + *(longlong *)(lVar4 + 8),
                               *(int *)(lVar4 + 0x10) - *(uint *)(lVar4 + 0x40));
      if (0 < sVar6) {
        uVar10 = (**(code **)(*DAT_7ff67421fd50 + 0x20))
                           (DAT_7ff67421fd50,(longlong)sVar6 * 0x70,L"PropertyTransaction.cpp",0x14f
                           );
        iVar9 = 0;
        iVar8 = (int)sVar6;
        *(int *)(lVar3 + 0x20) = iVar8;
        *(undefined8 *)(lVar3 + 0x18) = uVar10;
        if (0 < iVar8) {
          do {
            cVar5 = FUN_7ff67410ce70((longlong)iVar9 * 0x70 + *(longlong *)(lVar3 + 0x18),iVar9 + 1,
                                     lVar4);
            if (cVar5 == '\0') goto LAB_7ff6741111c0;
            iVar9 = iVar9 + 1;
            *(int *)(lVar4 + 0x3c) =
                 *(int *)(lVar4 + 0x50 + (longlong)*(int *)(lVar4 + 0x5c) * 4) + 1;
            psVar1 = (short *)(lVar4 + 0x48 + (longlong)*(int *)(lVar4 + 0x5c) * 2);
            *psVar1 = *psVar1 + -1;
          } while (iVar9 < iVar8);
        }
      }
      FUN_7ff67413a910(lVar4 + 0x28);
      *(undefined1 *)(lVar3 + 0x24) = 1;
      lVar3 = *param_2;
      *(longlong *)(param_1 + 0x38) = lVar3;
      FUN_7ff674081130(lVar3,L"PropertyTransactionJobContext.cpp",0x3cb);
      return 1;
    }
LAB_7ff6741111c0:
    pwVar11 = L"[%s], %s; failed to decompose packet; sync params";
    uVar10 = 0x3c6;
  }
  FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",uVar10,pwVar11,L"prop tran job",
                   L"IncreaseGuildUniformRegistrationQuotaJob::Initialize",psVar12,psVar13);
  return 0;
}



// ===== sub_91270  IncreaseGuildUniformRegistrationQuotaJob__ReplyFailure  size=759 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void IncreaseGuildUniformRegistrationQuotaJob__ReplyFailure
               (longlong param_1,longlong *param_2,short *param_3)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_198 [32];
  wchar_t *local_178;
  wchar_t *local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 local_158;
  int local_150;
  int local_148;
  int local_140;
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
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_198;
  if (*param_2 == 0) {
    local_168 = 0;
    local_170 = L"IncreaseGuildUniformRegistrationQuotaJob::ReplyFailure";
    local_178 = L"prop tran job";
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x3d3,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p");
    local_170 = (wchar_t *)*param_2;
    local_178 = L"IncreaseGuildUniformRegistrationQuotaJob::ReplyFailure";
    FUN_7ff674131110(L"PropertyTransactionJobContext.cpp",0x3d3,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"prop tran job");
  }
  else {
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
    local_f8 = 199;
    FUN_7ff674096fd0(&local_e0,"hiqqqECQqqcbQ;",2);
    local_120 = &local_100;
    FUN_7ff674132240(&local_120,&local_e0);
    local_170 = (wchar_t *)CONCAT44(local_170._4_4_,(int)*param_3);
    local_178 = *(wchar_t **)(param_1 + 0x28);
    sVar2 = FUN_7ff674097190(local_128,4,*(undefined8 *)(param_1 + 0x18),
                             *(undefined8 *)(param_1 + 0x20));
    if (sVar2 == 0) {
      local_140 = (int)*(short *)(param_1 + 0x34);
      local_148 = (int)*(short *)(param_1 + 0x32);
      local_150 = (int)*(short *)(param_1 + 0x30);
      local_158 = *(undefined8 *)(param_1 + 0x28);
      local_160 = *(undefined8 *)(param_1 + 0x20);
      local_168 = *(undefined8 *)(param_1 + 0x18);
      local_170 = L"IncreaseGuildUniformRegistrationQuotaJob::ReplyFailure";
      local_178 = L"prop tran job";
      FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x3de,
                       L"[%s], %s; failed to compose increase guild uniform registration quota failure packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, increasedRegistrationQuota:%d, defaultRegistrationQuota:%d, maxRegistrationQuota:%d"
                      );
    }
    else if ((*(longlong *)(param_1 + 0x10) == 0) ||
            (cVar1 = FUN_7ff67410d340(*(longlong *)(param_1 + 0x10),local_128), cVar1 == '\0')) {
      local_140 = (int)*(short *)(param_1 + 0x34);
      local_148 = (int)*(short *)(param_1 + 0x32);
      local_150 = (int)*(short *)(param_1 + 0x30);
      local_158 = *(undefined8 *)(param_1 + 0x28);
      local_160 = *(undefined8 *)(param_1 + 0x20);
      local_168 = *(undefined8 *)(param_1 + 0x18);
      local_170 = L"IncreaseGuildUniformRegistrationQuotaJob::ReplyFailure";
      local_178 = L"prop tran job";
      FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x3e3,
                       L"[%s], %s; failed to compose increase guild uniform registration quota failure packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, increasedRegistrationQuota:%d, defaultRegistrationQuota:%d, maxRegistrationQuota:%d"
                      );
    }
    else {
      if (local_120 != (undefined **)0x0) {
        (**(code **)(*local_120 + 8))(local_120,local_118);
      }
      FUN_7ff674134550(*param_2,&local_120);
      local_140 = (int)*(short *)(param_1 + 0x34);
      local_148 = (int)*(short *)(param_1 + 0x32);
      local_150 = (int)*(short *)(param_1 + 0x30);
      local_158 = *(undefined8 *)(param_1 + 0x28);
      local_160 = *(undefined8 *)(param_1 + 0x20);
      local_168 = *(undefined8 *)(param_1 + 0x18);
      local_170 = L"IncreaseGuildUniformRegistrationQuotaJob::ReplyFailure";
      local_178 = L"prop tran job";
      FUN_7ff674131d20(3,L"PropertyTransactionJobContext.cpp",0x3e9,
                       L"[%s], %s; sent increase guild uniform registration quota failure ack, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, increasedRegistrationQuota:%d, defaultRegistrationQuota:%d, maxRegistrationQuota:%d"
                      );
    }
    FUN_7ff674132010(&local_120);
  }
  return;
}



// ===== sub_91570  IncreaseGuildUniformRegistrationQuotaJob__verifyParameter  size=200 =====

undefined8
IncreaseGuildUniformRegistrationQuotaJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  
  cVar1 = PropertyTransactionJobContext__verifyParameter();
  if (cVar1 != '\0') {
    if ((((0 < *(longlong *)(param_1 + 0x20)) && (0 < *(longlong *)(param_1 + 0x28))) &&
        (-1 < *(short *)(param_1 + 0x30))) &&
       ((0 < *(short *)(param_1 + 0x32) && (0 < *(short *)(param_1 + 0x34))))) {
      return 1;
    }
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x3f6,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, increasedRegistrationQuota:%d, defaultRegistrationQuota:%d, maxRegistrationQuota:%d"
                     ,L"prop tran job",L"IncreaseGuildUniformRegistrationQuotaJob::verifyParameter",
                     *(undefined8 *)(param_1 + 0x18),*(longlong *)(param_1 + 0x20),
                     *(undefined8 *)(param_1 + 0x28),(int)*(short *)(param_1 + 0x30),
                     (int)*(short *)(param_1 + 0x32),(int)*(short *)(param_1 + 0x34));
    *param_2 = 0x91;
  }
  return 0;
}



// ===== sub_91640  IncreaseGuildUniformRegistrationQuotaJob__handleJob  size=471 =====

undefined8 IncreaseGuildUniformRegistrationQuotaJob__handleJob(longlong param_1,undefined2 *param_2)

{
  undefined8 uVar1;
  char cVar2;
  undefined2 uVar3;
  undefined8 uVar4;
  undefined8 *puVar5;
  int local_res18 [2];
  undefined8 *local_res20;
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar7;
  
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  local_res18[0] = 0;
  cVar2 = CacheDB__TryToIncreaseGuildUniformRegistrationQuota(local_res18,param_1);
  if (cVar2 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x402,
                     L"[%s], %s; failed to try to increase guild uniform registration quota, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, increasedRegistrationQuota:%d, defaultRegistrationQuota:%d, maxRegistrationQuota:%d"
                     ,L"prop tran job",L"IncreaseGuildUniformRegistrationQuotaJob::handleJob",
                     CONCAT44(uVar6,local_res18[0]),*(undefined8 *)(param_1 + 0x18),
                     *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                     (int)*(short *)(param_1 + 0x30),(int)*(short *)(param_1 + 0x32),
                     (int)*(short *)(param_1 + 0x34));
    if (local_res18[0] == 2) {
      uVar3 = 0x92;
    }
    else if (local_res18[0] == 3) {
      uVar3 = 0x93;
    }
    else {
      uVar3 = 0x5d;
    }
    *param_2 = uVar3;
    uVar4 = 0;
  }
  else {
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x410,
                     L"[%s], %s; succeeded to try to increase guild uniform registration quota, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, increasedRegistrationQuota:%d, defaultRegistrationQuota:%d, maxRegistrationQuota:%d"
                     ,L"prop tran job",L"IncreaseGuildUniformRegistrationQuotaJob::handleJob",
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                     *(undefined8 *)(param_1 + 0x28),CONCAT44(uVar7,(int)*(short *)(param_1 + 0x30))
                     ,(int)*(short *)(param_1 + 0x32),(int)*(short *)(param_1 + 0x34));
    puVar5 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x58,L"PropertyTransactionJobContext.cpp",0x412);
    local_res20 = puVar5;
    if (puVar5 == (undefined8 *)0x0) {
      puVar5 = (undefined8 *)0x0;
    }
    else {
      uVar4 = *(undefined8 *)(param_1 + 0x20);
      uVar1 = *(undefined8 *)(param_1 + 0x18);
      FUN_7ff67410d430(puVar5,*(undefined8 *)(param_1 + 0x38),*(undefined8 *)(param_1 + 0x28),
                       *(undefined4 *)(param_1 + 8),uVar4,*(undefined8 *)(param_1 + 0x10));
      *puVar5 = &DAT_7ff6741de790;
      puVar5[9] = uVar1;
      puVar5[10] = uVar4;
    }
    if (puVar5 != (undefined8 *)0x0) {
      PropertyTransactionSync__Sync(puVar5);
    }
    uVar4 = 1;
  }
  return uVar4;
}



// ===== sub_918C0  PutCostumeIntoClosetJob__Initialize  size=792 =====

undefined8 PutCostumeIntoClosetJob__Initialize(longlong param_1,longlong *param_2,longlong *param_3)

{
  longlong *plVar1;
  short *psVar2;
  char *pcVar3;
  char *pcVar4;
  uint *puVar5;
  longlong lVar6;
  longlong lVar7;
  char cVar8;
  short sVar9;
  int iVar10;
  int iVar11;
  undefined8 uVar12;
  wchar_t *pwVar13;
  longlong *plVar14;
  uint *puVar15;
  char *pcVar16;
  char *pcVar17;
  longlong lVar18;
  short *psVar19;
  ulonglong uVar20;
  
  if ((*param_2 == 0) || (*param_3 == 0)) {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x443,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p, fpc:0x%p",
                     L"prop tran job",L"PutCostumeIntoClosetJob::Initialize",*param_2,*param_3);
    FUN_7ff674131110(L"PropertyTransactionJobContext.cpp",0x443,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p, fpc:0x%p",
                     L"prop tran job",L"PutCostumeIntoClosetJob::Initialize",*param_2,*param_3);
    return 0;
  }
  plVar1 = (longlong *)(*param_3 + 0x28);
  (**(code **)(*plVar1 + 8))(plVar1,"hiqqhhqiQQqhqCQqqcbhbhss;",2);
  uVar20 = param_1 + 0x50;
  lVar18 = param_1 + 0x40;
  psVar2 = (short *)(param_1 + 0x48);
  pcVar3 = (char *)(param_1 + 0x3d);
  pcVar4 = (char *)(param_1 + 0x3c);
  puVar5 = (uint *)(param_1 + 0x38);
  plVar1 = (longlong *)(param_1 + 0x30);
  plVar14 = plVar1;
  puVar15 = puVar5;
  pcVar16 = pcVar4;
  pcVar17 = pcVar3;
  psVar19 = psVar2;
  cVar8 = FUN_7ff67413acb0(*param_3,0xb,param_1 + 0x18,param_1 + 0x20,param_1 + 0x28,
                           (short *)(param_1 + 0x2a),plVar1,puVar5,pcVar4,pcVar3,lVar18,psVar2,
                           uVar20);
  if (cVar8 == '\0') {
    pwVar13 = L"[%s], %s; failed to decompose packet";
    uVar12 = 0x453;
  }
  else {
    uVar20 = (ulonglong)(uint)(int)*pcVar4;
    psVar19 = (short *)(ulonglong)*puVar5;
    lVar18 = *plVar1;
    puVar15 = *(uint **)(param_1 + 0x20);
    pcVar17 = (char *)(ulonglong)(uint)(int)*(short *)(param_1 + 0x2a);
    pcVar16 = (char *)(ulonglong)(uint)(int)*(short *)(param_1 + 0x28);
    plVar14 = *(longlong **)(param_1 + 0x18);
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x456,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X, closetQuota:%d, closetGroupId:%d, itemInstanceId:0x%I64X, itemDataId:%d, used:%d, locked:%d, timeLimitType:%d"
                     ,L"prop tran job",L"PutCostumeIntoClosetJob::Initialize",plVar14,puVar15,
                     pcVar16,pcVar17,lVar18,psVar19,uVar20,(int)*pcVar3,(int)*psVar2);
    lVar6 = *(longlong *)(param_1 + 0x10);
    lVar7 = *param_3;
    if (((lVar6 != 0) && (lVar7 != 0)) && (*(longlong *)(lVar6 + 0x18) == 0)) {
      sVar9 = FUN_7ff67413a9a0(lVar7 + 0x28,
                               (ulonglong)*(uint *)(lVar7 + 0x40) + *(longlong *)(lVar7 + 8),
                               *(int *)(lVar7 + 0x10) - *(uint *)(lVar7 + 0x40));
      if (0 < sVar9) {
        uVar12 = (**(code **)(*DAT_7ff67421fd50 + 0x20))
                           (DAT_7ff67421fd50,(longlong)sVar9 * 0x70,L"PropertyTransaction.cpp",0x14f
                           );
        iVar11 = 0;
        iVar10 = (int)sVar9;
        *(int *)(lVar6 + 0x20) = iVar10;
        *(undefined8 *)(lVar6 + 0x18) = uVar12;
        if (0 < iVar10) {
          do {
            cVar8 = FUN_7ff67410ce70((longlong)iVar11 * 0x70 + *(longlong *)(lVar6 + 0x18),
                                     iVar11 + 1,lVar7);
            if (cVar8 == '\0') goto LAB_7ff674111b2d;
            iVar11 = iVar11 + 1;
            *(int *)(lVar7 + 0x3c) =
                 *(int *)(lVar7 + 0x50 + (longlong)*(int *)(lVar7 + 0x5c) * 4) + 1;
            psVar2 = (short *)(lVar7 + 0x48 + (longlong)*(int *)(lVar7 + 0x5c) * 2);
            *psVar2 = *psVar2 + -1;
          } while (iVar11 < iVar10);
        }
      }
      FUN_7ff67413a910(lVar7 + 0x28);
      *(undefined1 *)(lVar6 + 0x24) = 1;
      lVar18 = *param_2;
      *(longlong *)(param_1 + 0x58) = lVar18;
      FUN_7ff674081130(lVar18,L"PropertyTransactionJobContext.cpp",0x45e);
      return 1;
    }
LAB_7ff674111b2d:
    pwVar13 = L"[%s], %s; failed to decompose packet; sync params";
    uVar12 = 0x459;
  }
  FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",uVar12,pwVar13,L"prop tran job",
                   L"PutCostumeIntoClosetJob::Initialize",plVar14,puVar15,pcVar16,pcVar17,lVar18,
                   psVar19,uVar20);
  return 0;
}



// ===== sub_91BE0  PutCostumeIntoClosetJob__ReplyFailure  size=827 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void PutCostumeIntoClosetJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_1b8 [32];
  wchar_t *local_198;
  wchar_t *local_190;
  undefined8 local_188;
  undefined8 local_180;
  int local_178;
  int local_170;
  undefined8 local_168;
  undefined4 local_160;
  int local_158;
  int local_150;
  int local_148;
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
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_1b8;
  if (*param_2 == 0) {
    local_188 = 0;
    local_190 = L"PutCostumeIntoClosetJob::ReplyFailure";
    local_198 = L"prop tran job";
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x466,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p");
    local_190 = (wchar_t *)*param_2;
    local_198 = L"PutCostumeIntoClosetJob::ReplyFailure";
    FUN_7ff674131110(L"PropertyTransactionJobContext.cpp",0x466,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"prop tran job");
  }
  else {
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
    local_f8 = 0xec;
    FUN_7ff674096fd0(&local_e0,"hiqECQqqcbQ;",2);
    local_120 = &local_100;
    FUN_7ff674132240(&local_120,&local_e0);
    sVar2 = FUN_7ff674097190(local_128,2,*(undefined8 *)(param_1 + 0x18),(int)*param_3);
    if (sVar2 == 0) {
      local_148 = (int)*(short *)(param_1 + 0x48);
      local_150 = (int)*(char *)(param_1 + 0x3d);
      local_158 = (int)*(char *)(param_1 + 0x3c);
      local_170 = (int)*(short *)(param_1 + 0x2a);
      local_178 = (int)*(short *)(param_1 + 0x28);
      local_160 = *(undefined4 *)(param_1 + 0x38);
      local_168 = *(undefined8 *)(param_1 + 0x30);
      local_180 = *(undefined8 *)(param_1 + 0x20);
      local_188 = *(undefined8 *)(param_1 + 0x18);
      local_190 = L"PutCostumeIntoClosetJob::ReplyFailure";
      local_198 = L"prop tran job";
      FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x46e,
                       L"[%s], %s; failed to compose put costume into closet failure packet, gameTid:0x%I64X, pcId:0x%I64X, closetQuota:%d, closetGroupId:%d, itemInstanceId:0x%I64X, itemDataId:%d, used:%d, locked:%d, timeLimitType:%d"
                      );
    }
    else if ((*(longlong *)(param_1 + 0x10) == 0) ||
            (cVar1 = FUN_7ff67410d340(*(longlong *)(param_1 + 0x10),local_128), cVar1 == '\0')) {
      local_148 = (int)*(short *)(param_1 + 0x48);
      local_150 = (int)*(char *)(param_1 + 0x3d);
      local_158 = (int)*(char *)(param_1 + 0x3c);
      local_170 = (int)*(short *)(param_1 + 0x2a);
      local_178 = (int)*(short *)(param_1 + 0x28);
      local_160 = *(undefined4 *)(param_1 + 0x38);
      local_168 = *(undefined8 *)(param_1 + 0x30);
      local_180 = *(undefined8 *)(param_1 + 0x20);
      local_188 = *(undefined8 *)(param_1 + 0x18);
      local_190 = L"PutCostumeIntoClosetJob::ReplyFailure";
      local_198 = L"prop tran job";
      FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x473,
                       L"[%s], %s; failed to compose put costume into closet failure packet, gameTid:0x%I64X, pcId:0x%I64X, closetQuota:%d, closetGroupId:%d, itemInstanceId:0x%I64X, itemDataId:%d, used:%d, locked:%d, timeLimitType:%d"
                      );
    }
    else {
      if (local_120 != (undefined **)0x0) {
        (**(code **)(*local_120 + 8))(local_120,local_118);
      }
      FUN_7ff674134550(*param_2,&local_120);
      local_148 = (int)*(short *)(param_1 + 0x48);
      local_150 = (int)*(char *)(param_1 + 0x3d);
      local_158 = (int)*(char *)(param_1 + 0x3c);
      local_170 = (int)*(short *)(param_1 + 0x2a);
      local_178 = (int)*(short *)(param_1 + 0x28);
      local_160 = *(undefined4 *)(param_1 + 0x38);
      local_168 = *(undefined8 *)(param_1 + 0x30);
      local_180 = *(undefined8 *)(param_1 + 0x20);
      local_188 = *(undefined8 *)(param_1 + 0x18);
      local_190 = L"PutCostumeIntoClosetJob::ReplyFailure";
      local_198 = L"prop tran job";
      FUN_7ff674131d20(3,L"PropertyTransactionJobContext.cpp",0x479,
                       L"[%s], %s; sent put costume into closet failure ack, gameTid:0x%I64X, pcId:0x%I64X, closetQuota:%d, closetGroupId:%d, itemInstanceId:0x%I64X, itemDataId:%d, used:%d, locked:%d, timeLimitType:%d"
                      );
    }
    FUN_7ff674132010(&local_120);
  }
  return;
}



// ===== sub_91F20  PutCostumeIntoClosetJob__verifyParameter  size=256 =====

ulonglong PutCostumeIntoClosetJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  uVar2 = PropertyTransactionJobContext__verifyParameter();
  if ((char)uVar2 != '\0') {
    if ((((0 < *(longlong *)(param_1 + 0x20)) && (0 < *(short *)(param_1 + 0x28))) &&
        (0 < *(short *)(param_1 + 0x2a))) &&
       (((0 < *(longlong *)(param_1 + 0x30) && (0 < *(int *)(param_1 + 0x38))) &&
        ((lVar1 = *(longlong *)(param_1 + 0x10), lVar1 != 0 && (*(int *)(lVar1 + 0x20) == 1)))))) {
      return CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
    }
    uVar2 = FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x48a,
                             L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, closetQuota:%d, closetGroupId:%d, itemInstanceId:0x%I64X, itemDataId:%d, used:%d, locked:%d, timeLimitType:%d"
                             ,L"prop tran job",L"PutCostumeIntoClosetJob::verifyParameter",
                             *(undefined8 *)(param_1 + 0x18),*(longlong *)(param_1 + 0x20),
                             (int)*(short *)(param_1 + 0x28),(int)*(short *)(param_1 + 0x2a),
                             *(undefined8 *)(param_1 + 0x30),*(undefined4 *)(param_1 + 0x38),
                             (int)*(char *)(param_1 + 0x3c),(int)*(char *)(param_1 + 0x3d),
                             (int)*(short *)(param_1 + 0x48));
    *param_2 = 0x94;
  }
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_92020  PutCostumeIntoClosetJob__handleJob  size=561 =====

undefined8 PutCostumeIntoClosetJob__handleJob(longlong param_1,undefined2 *param_2)

{
  short sVar1;
  char cVar2;
  undefined2 uVar3;
  undefined8 *puVar4;
  int local_res18 [2];
  undefined8 *local_res20;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar8;
  undefined8 uVar9;
  
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar9 = 0xfffffffffffffffe;
  local_res18[0] = 0;
  cVar2 = CacheDB__TryToPutCostumeIntoCloset(local_res18,param_1);
  if (cVar2 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x496,
                     L"[%s], %s; failed to try to put costume into closet, dbRetValue:%d, gameTid:0x%I64X, pcId:0x%I64X, closetQuota:%d, closetGroupId:%d, itemInstanceId:0x%I64X, itemDataId:%d, used:%d, locked:%d, timeLimitType:%d"
                     ,L"prop tran job",L"PutCostumeIntoClosetJob::handleJob",
                     CONCAT44(uVar5,local_res18[0]),*(undefined8 *)(param_1 + 0x18),
                     *(undefined8 *)(param_1 + 0x20),(int)*(short *)(param_1 + 0x28),
                     CONCAT44(uVar7,(int)*(short *)(param_1 + 0x2a)),*(undefined8 *)(param_1 + 0x30)
                     ,*(undefined4 *)(param_1 + 0x38),(int)*(char *)(param_1 + 0x3c),
                     (int)*(char *)(param_1 + 0x3d),(int)*(short *)(param_1 + 0x48),uVar9);
    if (local_res18[0] == 2) {
      uVar3 = 0x95;
    }
    else if (local_res18[0] == 3) {
      uVar3 = 0x96;
    }
    else if (local_res18[0] == 4) {
      uVar3 = 0x97;
    }
    else {
      uVar3 = 0x5d;
    }
    *param_2 = uVar3;
    uVar9 = 0;
  }
  else {
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x4a7,
                     L"[%s], %s; succeeded to try to put costume into closet, gameTid:0x%I64X, pcId:0x%I64X, closetQuota:%d, closetGroupId:%d, itemInstanceId:0x%I64X, itemDataId:%d, used:%d, locked:%d, timeLimitType:%d"
                     ,L"prop tran job",L"PutCostumeIntoClosetJob::handleJob",
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar6,(int)*(short *)(param_1 + 0x28)),(int)*(short *)(param_1 + 0x2a)
                     ,*(undefined8 *)(param_1 + 0x30),
                     CONCAT44(uVar8,*(undefined4 *)(param_1 + 0x38)),(int)*(char *)(param_1 + 0x3c),
                     (int)*(char *)(param_1 + 0x3d),(int)*(short *)(param_1 + 0x48));
    puVar4 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x58,L"PropertyTransactionJobContext.cpp",0x4a9);
    local_res20 = puVar4;
    if (puVar4 == (undefined8 *)0x0) {
      puVar4 = (undefined8 *)0x0;
    }
    else {
      uVar3 = *(undefined2 *)(param_1 + 0x28);
      sVar1 = *(short *)(param_1 + 0x2a);
      uVar9 = *(undefined8 *)(param_1 + 0x18);
      FUN_7ff67410d430(puVar4,*(undefined8 *)(param_1 + 0x58),*(undefined8 *)(param_1 + 0x20),
                       *(undefined4 *)(param_1 + 8),(longlong)sVar1,*(undefined8 *)(param_1 + 0x10))
      ;
      *puVar4 = &DAT_7ff6741de7e0;
      puVar4[9] = uVar9;
      *(short *)(puVar4 + 10) = sVar1;
      *(undefined2 *)((longlong)puVar4 + 0x52) = uVar3;
    }
    if (puVar4 != (undefined8 *)0x0) {
      PropertyTransactionSync__Sync(puVar4);
    }
    uVar9 = 1;
  }
  return uVar9;
}



// ===== sub_92300  TakeCostumeFromClosetJob__Initialize  size=677 =====

undefined8
TakeCostumeFromClosetJob__Initialize(longlong param_1,longlong *param_2,longlong *param_3)

{
  short *psVar1;
  longlong lVar2;
  longlong lVar3;
  char cVar4;
  short sVar5;
  int iVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  longlong *plVar9;
  int iVar10;
  int iVar11;
  undefined8 uVar12;
  
  if ((*param_2 == 0) || (*param_3 == 0)) {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x4d3,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p, fpc:0x%p",
                     L"prop tran job",L"TakeCostumeFromClosetJob::Initialize",*param_2,*param_3);
    FUN_7ff674131110(L"PropertyTransactionJobContext.cpp",0x4d3,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p, fpc:0x%p",
                     L"prop tran job",L"TakeCostumeFromClosetJob::Initialize",*param_2,*param_3);
    return 0;
  }
  plVar9 = (longlong *)(*param_3 + 0x28);
  (**(code **)(*plVar9 + 8))(plVar9,"hiqqhCQqqcbhbhss;",2);
  cVar4 = FUN_7ff67413acb0(*param_3,3,param_1 + 0x18,param_1 + 0x20,(short *)(param_1 + 0x28));
  if (cVar4 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x4db,
                     L"[%s], %s; failed to decompose packet",L"prop tran job",
                     L"TakeCostumeFromClosetJob::Initialize");
    uVar7 = 0;
  }
  else {
    iVar6 = (int)*(short *)(param_1 + 0x28);
    uVar7 = *(undefined8 *)(param_1 + 0x20);
    uVar12 = *(undefined8 *)(param_1 + 0x18);
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x4de,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X, closetGroupId:%d"
                     ,L"prop tran job",L"TakeCostumeFromClosetJob::Initialize",uVar12,uVar7,iVar6);
    lVar2 = *(longlong *)(param_1 + 0x10);
    lVar3 = *param_3;
    if (((lVar2 == 0) || (lVar3 == 0)) || (*(longlong *)(lVar2 + 0x18) != 0)) {
LAB_7ff6741124fd:
      FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x4e1,
                       L"[%s], %s; failed to decompose packet; sync params",L"prop tran job",
                       L"TakeCostumeFromClosetJob::Initialize",uVar12,uVar7,iVar6);
      uVar7 = 0;
    }
    else {
      sVar5 = FUN_7ff67413a9a0(lVar3 + 0x28,
                               (ulonglong)*(uint *)(lVar3 + 0x40) + *(longlong *)(lVar3 + 8),
                               *(int *)(lVar3 + 0x10) - *(uint *)(lVar3 + 0x40));
      if (0 < sVar5) {
        uVar8 = (**(code **)(*DAT_7ff67421fd50 + 0x20))
                          (DAT_7ff67421fd50,(longlong)sVar5 * 0x70,L"PropertyTransaction.cpp",0x14f)
        ;
        iVar11 = 0;
        iVar10 = (int)sVar5;
        *(int *)(lVar2 + 0x20) = iVar10;
        *(undefined8 *)(lVar2 + 0x18) = uVar8;
        if (0 < iVar10) {
          do {
            cVar4 = FUN_7ff67410ce70((longlong)iVar11 * 0x70 + *(longlong *)(lVar2 + 0x18),
                                     iVar11 + 1,lVar3);
            if (cVar4 == '\0') goto LAB_7ff6741124fd;
            iVar11 = iVar11 + 1;
            *(int *)(lVar3 + 0x3c) =
                 *(int *)(lVar3 + 0x50 + (longlong)*(int *)(lVar3 + 0x5c) * 4) + 1;
            psVar1 = (short *)(lVar3 + 0x48 + (longlong)*(int *)(lVar3 + 0x5c) * 2);
            *psVar1 = *psVar1 + -1;
          } while (iVar11 < iVar10);
        }
      }
      FUN_7ff67413a910(lVar3 + 0x28);
      *(undefined1 *)(lVar2 + 0x24) = 1;
      lVar2 = *param_2;
      *(longlong *)(param_1 + 0x30) = lVar2;
      FUN_7ff674081130(lVar2,L"PropertyTransactionJobContext.cpp",0x4e6);
      uVar7 = 1;
    }
  }
  return uVar7;
}



// ===== sub_925B0  TakeCostumeFromClosetJob__ReplyFailure  size=666 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void TakeCostumeFromClosetJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_188 [32];
  wchar_t *local_168;
  wchar_t *local_160;
  undefined8 local_158;
  undefined8 local_150;
  int local_148;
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
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_188;
  if (*param_2 == 0) {
    local_158 = 0;
    local_160 = L"TakeCostumeFromClosetJob::ReplyFailure";
    local_168 = L"prop tran job";
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x4ee,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p");
    local_160 = (wchar_t *)*param_2;
    local_168 = L"TakeCostumeFromClosetJob::ReplyFailure";
    FUN_7ff674131110(L"PropertyTransactionJobContext.cpp",0x4ee,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"prop tran job");
  }
  else {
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
    local_f8 = 0xef;
    FUN_7ff674096fd0(&local_e0,"hiqECQqqcbQ;",2);
    local_120 = &local_100;
    FUN_7ff674132240(&local_120,&local_e0);
    sVar2 = FUN_7ff674097190(local_128,2,*(undefined8 *)(param_1 + 0x18),(int)*param_3);
    if (sVar2 == 0) {
      local_148 = (int)*(short *)(param_1 + 0x28);
      local_150 = *(undefined8 *)(param_1 + 0x20);
      local_158 = *(undefined8 *)(param_1 + 0x18);
      local_160 = L"TakeCostumeFromClosetJob::ReplyFailure";
      local_168 = L"prop tran job";
      FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x4f6,
                       L"[%s], %s; failed to compose take costume from closet failure packet, gameTid:0x%I64X, pcId:0x%I64X, closetGroupId:%d"
                      );
    }
    else if ((*(longlong *)(param_1 + 0x10) == 0) ||
            (cVar1 = FUN_7ff67410d340(*(longlong *)(param_1 + 0x10),local_128), cVar1 == '\0')) {
      local_148 = (int)*(short *)(param_1 + 0x28);
      local_150 = *(undefined8 *)(param_1 + 0x20);
      local_158 = *(undefined8 *)(param_1 + 0x18);
      local_160 = L"TakeCostumeFromClosetJob::ReplyFailure";
      local_168 = L"prop tran job";
      FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x4fb,
                       L"[%s], %s; failed to compose take costume from closet failure packet, gameTid:0x%I64X, pcId:0x%I64X, closetGroupId:%d"
                      );
    }
    else {
      if (local_120 != (undefined **)0x0) {
        (**(code **)(*local_120 + 8))(local_120,local_118);
      }
      FUN_7ff674134550(*param_2,&local_120);
      local_148 = (int)*(short *)(param_1 + 0x28);
      local_150 = *(undefined8 *)(param_1 + 0x20);
      local_158 = *(undefined8 *)(param_1 + 0x18);
      local_160 = L"TakeCostumeFromClosetJob::ReplyFailure";
      local_168 = L"prop tran job";
      FUN_7ff674131d20(3,L"PropertyTransactionJobContext.cpp",0x501,
                       L"[%s], %s; sent take costume from closet failure ack, gameTid:0x%I64X, pcId:0x%I64X, closetGroupId:%d"
                      );
    }
    FUN_7ff674132010(&local_120);
  }
  return;
}



// ===== sub_92850  TakeCostumeFromClosetJob__verifyParameter  size=165 =====

ulonglong TakeCostumeFromClosetJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  uVar2 = PropertyTransactionJobContext__verifyParameter();
  if ((char)uVar2 != '\0') {
    if ((((0 < *(longlong *)(param_1 + 0x20)) && (0 < *(short *)(param_1 + 0x28))) &&
        (lVar1 = *(longlong *)(param_1 + 0x10), lVar1 != 0)) && (*(int *)(lVar1 + 0x20) == 1)) {
      return CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
    }
    uVar2 = FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x50f,
                             L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, closetGroupId:%d"
                             ,L"prop tran job",L"TakeCostumeFromClosetJob::verifyParameter",
                             *(undefined8 *)(param_1 + 0x18),*(longlong *)(param_1 + 0x20),
                             (int)*(short *)(param_1 + 0x28));
    *param_2 = 0x98;
  }
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_92900  TakeCostumeFromClosetJob__handleJob  size=401 =====

undefined8 TakeCostumeFromClosetJob__handleJob(longlong param_1,undefined2 *param_2)

{
  short sVar1;
  char cVar2;
  undefined2 uVar3;
  undefined8 *puVar4;
  int local_res18 [2];
  undefined8 *local_res20;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar6;
  undefined8 uVar7;
  
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar7 = 0xfffffffffffffffe;
  local_res18[0] = 0;
  cVar2 = CacheDB__TryToTakeCostumeFromCloset(local_res18,param_1);
  if (cVar2 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x51b,
                     L"[%s], %s; failed to try to take costume from closet, dbRetValue:%d, gameTid:0x%I64X, pcId:0x%I64X, closetGroupId:%d"
                     ,L"prop tran job",L"TakeCostumeFromClosetJob::handleJob",
                     CONCAT44(uVar5,local_res18[0]),*(undefined8 *)(param_1 + 0x18),
                     *(undefined8 *)(param_1 + 0x20),(int)*(short *)(param_1 + 0x28),uVar7);
    if (local_res18[0] == 2) {
      uVar3 = 0x99;
    }
    else if (local_res18[0] == 3) {
      uVar3 = 0x9a;
    }
    else {
      uVar3 = 0x5d;
    }
    *param_2 = uVar3;
    uVar7 = 0;
  }
  else {
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x529,
                     L"[%s], %s; succeeded to try to take costume from closet, gameTid:0x%I64X, pcId:0x%I64X, closetGroupId:%d"
                     ,L"prop tran job",L"TakeCostumeFromClosetJob::handleJob",
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar6,(int)*(short *)(param_1 + 0x28)));
    puVar4 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x58,L"PropertyTransactionJobContext.cpp",0x52b);
    local_res20 = puVar4;
    if (puVar4 == (undefined8 *)0x0) {
      puVar4 = (undefined8 *)0x0;
    }
    else {
      sVar1 = *(short *)(param_1 + 0x28);
      uVar7 = *(undefined8 *)(param_1 + 0x18);
      FUN_7ff67410d430(puVar4,*(undefined8 *)(param_1 + 0x30),*(undefined8 *)(param_1 + 0x20),
                       *(undefined4 *)(param_1 + 8),(longlong)sVar1,*(undefined8 *)(param_1 + 0x10))
      ;
      *puVar4 = &DAT_7ff6741de830;
      puVar4[9] = uVar7;
      *(short *)(puVar4 + 10) = sVar1;
    }
    if (puVar4 != (undefined8 *)0x0) {
      PropertyTransactionSync__Sync(puVar4);
    }
    uVar7 = 1;
  }
  return uVar7;
}



// ===== sub_92AA0  MakeMileageDepositJob__verifyParameter  size=483 =====

ulonglong MakeMileageDepositJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  
  uVar1 = PropertyTransactionJobContext__verifyParameter();
  if ((char)uVar1 != '\0') {
    if ((((((*(longlong *)(param_1 + 0x18) != 0) && (*(longlong *)(param_1 + 0x28) != 0)) &&
          (0 < *(short *)(param_1 + 0x30))) &&
         ((*(longlong *)(param_1 + 0x38) != 0 || (*(longlong *)(param_1 + 0x40) != 0)))) &&
        ((0 < *(short *)(param_1 + 0x48) &&
         ((0 < *(longlong *)(param_1 + 0x50) && (0 < *(longlong *)(param_1 + 0x58))))))) &&
       (-1 < *(longlong *)(param_1 + 0x60))) {
      return 1;
    }
    uVar1 = FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x563,
                             L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, worldId:%d, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, planId:%d, expirationTime:%I64d, base:%I64d, bonus:%I64d"
                             ,L"prop tran job",L"MakeMileageDepositJob::verifyParameter",
                             *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                             (int)*(short *)(param_1 + 0x30),*(undefined4 *)(param_1 + 0x38),
                             *(undefined2 *)(param_1 + 0x3c),*(undefined2 *)(param_1 + 0x3e),
                             *(undefined1 *)(param_1 + 0x40),*(undefined1 *)(param_1 + 0x41),
                             *(undefined1 *)(param_1 + 0x42),*(undefined1 *)(param_1 + 0x43),
                             *(undefined1 *)(param_1 + 0x44),*(undefined1 *)(param_1 + 0x45),
                             *(undefined1 *)(param_1 + 0x46),*(undefined1 *)(param_1 + 0x47),
                             (int)*(short *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50),
                             *(undefined8 *)(param_1 + 0x58),*(undefined8 *)(param_1 + 0x60));
    *param_2 = 0xb1;
  }
  return uVar1 & 0xffffffffffffff00;
}



// ===== sub_92C90  MakeMileageDepositJob__handleJob  size=714 =====

undefined8 MakeMileageDepositJob__handleJob(longlong param_1,undefined2 *param_2)

{
  undefined8 uVar1;
  char cVar2;
  undefined2 uVar3;
  undefined8 uVar4;
  undefined8 *puVar5;
  int local_res10 [2];
  undefined8 *local_res18;
  undefined8 in_stack_ffffffffffffff18;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffff28;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffff90;
  undefined4 uVar8;
  
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffff28 >> 0x20);
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffff18 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  *param_2 = 1;
  local_res10[0] = 0;
  cVar2 = CacheDB__TryToMakeMileageDeposit(local_res10,param_1);
  if (cVar2 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x573,
                     L"[%s], %s; failed to try to make mileage deposit, dbRetValue:%d, gameTid:0x%I64X, pcId:0x%I64X, worldId:%d, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, planId:%d, expirationTime:%I64d, base:%I64d, bonus:%I64d"
                     ,L"prop tran job",L"MakeMileageDepositJob::handleJob",
                     CONCAT44(uVar6,local_res10[0]),*(undefined8 *)(param_1 + 0x20),
                     *(undefined8 *)(param_1 + 0x28),(int)*(short *)(param_1 + 0x30),
                     *(undefined4 *)(param_1 + 0x38),*(undefined2 *)(param_1 + 0x3c),
                     *(undefined2 *)(param_1 + 0x3e),*(undefined1 *)(param_1 + 0x40),
                     *(undefined1 *)(param_1 + 0x41),*(undefined1 *)(param_1 + 0x42),
                     *(undefined1 *)(param_1 + 0x43),*(undefined1 *)(param_1 + 0x44),
                     *(undefined1 *)(param_1 + 0x45),*(undefined1 *)(param_1 + 0x46),
                     *(undefined1 *)(param_1 + 0x47),CONCAT44(uVar8,(int)*(short *)(param_1 + 0x48))
                     ,*(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),
                     *(undefined8 *)(param_1 + 0x60));
    uVar3 = 0x5d;
    if (local_res10[0] == 2) {
      uVar3 = 0xb2;
    }
    *param_2 = uVar3;
    uVar4 = 0;
  }
  else {
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x581,
                     L"[%s], %s; succeeded to make mileage depost, gameTid:0x%I64X, pcId:0x%I64X, worldId:%d, gameAccountId:%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X, planId:%d, expirationTime:%I64d, base:%I64d, bonus:%I64d"
                     ,L"prop tran job",L"MakeMileageDepositJob::handleJob",
                     *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                     CONCAT44(uVar7,(int)*(short *)(param_1 + 0x30)),*(undefined4 *)(param_1 + 0x38)
                     ,*(undefined2 *)(param_1 + 0x3c),*(undefined2 *)(param_1 + 0x3e),
                     *(undefined1 *)(param_1 + 0x40),*(undefined1 *)(param_1 + 0x41),
                     *(undefined1 *)(param_1 + 0x42),*(undefined1 *)(param_1 + 0x43),
                     *(undefined1 *)(param_1 + 0x44),*(undefined1 *)(param_1 + 0x45),
                     *(undefined1 *)(param_1 + 0x46),*(undefined1 *)(param_1 + 0x47),
                     (int)*(short *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50),
                     *(undefined8 *)(param_1 + 0x58),*(undefined8 *)(param_1 + 0x60));
    puVar5 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x58,L"PropertyTransactionJobContext.cpp",0x583);
    local_res18 = puVar5;
    if (puVar5 == (undefined8 *)0x0) {
      puVar5 = (undefined8 *)0x0;
    }
    else {
      uVar4 = *(undefined8 *)(param_1 + 0x70);
      uVar1 = *(undefined8 *)(param_1 + 0x20);
      FUN_7ff67410d430(puVar5,*(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x28),
                       *(undefined4 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x68),
                       *(undefined8 *)(param_1 + 0x10));
      *puVar5 = &DAT_7ff6741de880;
      puVar5[9] = uVar1;
      puVar5[10] = uVar4;
    }
    if (puVar5 != (undefined8 *)0x0) {
      PropertyTransactionSync__Sync(puVar5);
    }
    uVar4 = 1;
  }
  return uVar4;
}



// ===== sub_92FC0  ChangeWeaponAppearanceJob__verifyParameter  size=146 =====

undefined8 ChangeWeaponAppearanceJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  
  cVar1 = BeginPropertyTransactionJob__verifyParameter();
  if (cVar1 != '\0') {
    if (*(longlong *)(param_1 + 0x28) != 0) {
      return 1;
    }
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x5a9,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, transactionId:0x%I64X"
                     ,L"prop tran job",L"ChangeWeaponAppearanceJob::verifyParameter",
                     *(undefined8 *)(param_1 + 0x30),*(undefined8 *)(param_1 + 0x18),
                     *(undefined8 *)(param_1 + 0x20));
    *param_2 = 0xb8;
  }
  return 0;
}



// ===== sub_93060  ChangeWeaponAppearanceJob__handleJob  size=373 =====

undefined8 ChangeWeaponAppearanceJob__handleJob(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  undefined8 *puVar2;
  undefined4 local_res10 [2];
  undefined8 *local_res18;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar3;
  undefined8 uVar4;
  
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar4 = 0xfffffffffffffffe;
  *param_2 = 1;
  local_res10[0] = 0;
  cVar1 = CacheDB__BeginPropertyTransaction(local_res10,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x5b7,
                     L"[%s], %s; failed to begin property transaction, dbRetValue:%d, gameTid:0x%I64X, pcId:0x%I64X, transactionId:0x%I64X"
                     ,L"prop tran job",L"ChangeWeaponAppearanceJob::handleJob",
                     CONCAT44(uVar3,local_res10[0]),*(undefined8 *)(param_1 + 0x30),
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),uVar4);
    *param_2 = 0x5d;
    uVar4 = 0;
  }
  else {
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x5bc,
                     L"[%s], %s; succeeded to begin change weapon appearance, gameTid:0x%I64X, pcId:0x%I64X, transactionId:0x%I64X"
                     ,L"prop tran job",L"ChangeWeaponAppearanceJob::handleJob",
                     *(undefined8 *)(param_1 + 0x30),*(undefined8 *)(param_1 + 0x18),
                     *(undefined8 *)(param_1 + 0x20));
    puVar2 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x50,L"PropertyTransactionJobContext.cpp",0x5be);
    local_res18 = puVar2;
    if (puVar2 == (undefined8 *)0x0) {
      puVar2 = (undefined8 *)0x0;
    }
    else {
      uVar4 = *(undefined8 *)(param_1 + 0x30);
      FUN_7ff67410d430(puVar2,*(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x18),
                       *(undefined4 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x20),
                       *(undefined8 *)(param_1 + 0x10));
      *puVar2 = &DAT_7ff6741de8d0;
      puVar2[9] = uVar4;
    }
    if (puVar2 != (undefined8 *)0x0) {
      PropertyTransactionSync__Sync(puVar2);
    }
    uVar4 = 1;
  }
  return uVar4;
}



// ===== sub_931E0  TakeRankingRewardJob__verifyParameter  size=272 =====

undefined8 TakeRankingRewardJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  
  cVar1 = PropertyTransactionJobContext__verifyParameter();
  if (cVar1 != '\0') {
    if ((((*(longlong *)(param_1 + 0x18) != 0) && (*(longlong *)(param_1 + 0x20) != 0)) &&
        (*(longlong *)(param_1 + 0x28) != 0)) &&
       ((('\0' < *(char *)(param_1 + 0x30) && (0 < *(short *)(param_1 + 0x32))) &&
        ((0 < *(short *)(param_1 + 0x34) && (0 < *(int *)(param_1 + 0x3c))))))) {
      return 1;
    }
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x5f6,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardType:%d, rankingPerJob:%d, rewardDataId:%d, seasonContentsRankingRewardId:0x%I64X, rewardMoney:%d, rewardExp:%d"
                     ,L"prop tran job",L"TakeRankingRewardJob::verifyParameter",
                     *(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x20),
                     (int)*(char *)(param_1 + 0x30),(int)*(short *)(param_1 + 0x32),
                     (int)*(short *)(param_1 + 0x34),(int)*(char *)(param_1 + 0x36),
                     *(undefined4 *)(param_1 + 0x38),*(undefined4 *)(param_1 + 0x3c),
                     *(undefined8 *)(param_1 + 0x48),*(undefined4 *)(param_1 + 0x40),
                     *(undefined4 *)(param_1 + 0x44));
    *param_2 = 0xbb;
  }
  return 0;
}



// ===== sub_932F0  TakeRankingRewardJob__handleJob  size=652 =====

undefined8 TakeRankingRewardJob__handleJob(longlong param_1,undefined2 *param_2)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  char cVar4;
  undefined2 uVar5;
  undefined8 *puVar6;
  int local_res10 [2];
  undefined4 local_res18;
  undefined8 *local_res20;
  undefined8 in_stack_ffffffffffffff48;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffff58;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar9;
  undefined8 in_stack_ffffffffffffff90;
  undefined4 uVar10;
  undefined8 uVar11;
  
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffff58 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffff48 >> 0x20);
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar11 = 0xfffffffffffffffe;
  *param_2 = 1;
  local_res10[0] = 0;
  cVar4 = CacheDB__TryToTakeSeasonContentsRankingReward(local_res10,param_1);
  if (cVar4 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x605,
                     L"[%s], %s; failed to try to take season contents ranking reward, dbRetValue:%d, gameTid:0x%I64X, pcId:0x%I64X, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardType:%d, rankingPerJob:%d, rewardDataId:%d, seasonContentsRankingRewardId:0x%I64X, rewardMoney:%d, rewardExp:%d"
                     ,L"prop tran job",L"TakeRankingRewardJob::handleJob",
                     CONCAT44(uVar7,local_res10[0]),*(undefined8 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x20),(int)*(char *)(param_1 + 0x30),
                     (int)*(short *)(param_1 + 0x32),(int)*(short *)(param_1 + 0x34),
                     (int)*(char *)(param_1 + 0x36),*(undefined4 *)(param_1 + 0x38),
                     CONCAT44(uVar9,*(undefined4 *)(param_1 + 0x3c)),*(undefined8 *)(param_1 + 0x48)
                     ,*(undefined4 *)(param_1 + 0x40),*(undefined4 *)(param_1 + 0x44),uVar11);
    if (local_res10[0] == 2) {
      uVar5 = 0xbc;
    }
    else if (local_res10[0] == 3) {
      uVar5 = 0xbd;
    }
    else {
      uVar5 = 0x5d;
    }
    *param_2 = uVar5;
    uVar11 = 0;
  }
  else {
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x616,
                     L"[%s], %s; succeeded to try to take season contents ranking reward, gameTid:0x%I64X, pcId:0x%I64X, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardType:%d, rankingPerJob:%d, rewardDataId:%d, seasonContentsRankingRewardId:0x%I64X, rewardMoney:%d, rewardExp:%d"
                     ,L"prop tran job",L"TakeRankingRewardJob::handleJob",
                     *(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar8,(int)*(char *)(param_1 + 0x30)),(int)*(short *)(param_1 + 0x32),
                     (int)*(short *)(param_1 + 0x34),(int)*(char *)(param_1 + 0x36),
                     *(undefined4 *)(param_1 + 0x38),*(undefined4 *)(param_1 + 0x3c),
                     *(undefined8 *)(param_1 + 0x48),
                     CONCAT44(uVar10,*(undefined4 *)(param_1 + 0x40)),
                     *(undefined4 *)(param_1 + 0x44));
    local_res20 = (undefined8 *)
                  (**(code **)(*DAT_7ff67421fd50 + 0x18))
                            (DAT_7ff67421fd50,0x68,L"PropertyTransactionJobContext.cpp",0x618);
    if (local_res20 == (undefined8 *)0x0) {
      puVar6 = (undefined8 *)0x0;
    }
    else {
      local_res18 = *(undefined4 *)(param_1 + 0x44);
      uVar7 = *(undefined4 *)(param_1 + 0x40);
      uVar8 = *(undefined4 *)(param_1 + 0x3c);
      uVar9 = *(undefined4 *)(param_1 + 0x38);
      uVar1 = *(undefined1 *)(param_1 + 0x36);
      uVar5 = *(undefined2 *)(param_1 + 0x34);
      uVar3 = *(undefined2 *)(param_1 + 0x32);
      uVar2 = *(undefined1 *)(param_1 + 0x30);
      uVar11 = *(undefined8 *)(param_1 + 0x28);
      FUN_7ff67410d430(local_res20,*(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                       *(undefined4 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x48),
                       *(undefined8 *)(param_1 + 0x10));
      *local_res20 = &DAT_7ff6741de920;
      local_res20[9] = uVar11;
      *(undefined1 *)(local_res20 + 10) = uVar2;
      *(undefined2 *)((longlong)local_res20 + 0x52) = uVar3;
      *(undefined2 *)((longlong)local_res20 + 0x54) = uVar5;
      *(undefined1 *)((longlong)local_res20 + 0x56) = uVar1;
      *(undefined4 *)(local_res20 + 0xb) = uVar9;
      *(undefined4 *)((longlong)local_res20 + 0x5c) = uVar8;
      *(undefined4 *)(local_res20 + 0xc) = uVar7;
      *(undefined4 *)((longlong)local_res20 + 100) = local_res18;
      puVar6 = local_res20;
    }
    if (puVar6 != (undefined8 *)0x0) {
      PropertyTransactionSync__Sync();
    }
    uVar11 = 1;
  }
  return uVar11;
}



// ===== sub_93580  TakeDuelBotTrainingRoomRewardJob__verifyParameter  size=212 =====

undefined8 TakeDuelBotTrainingRoomRewardJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  
  cVar1 = PropertyTransactionJobContext__verifyParameter();
  if (cVar1 != '\0') {
    if (((((*(longlong *)(param_1 + 0x18) != 0) && (*(longlong *)(param_1 + 0x20) != 0)) &&
         (*(longlong *)(param_1 + 0x28) != 0)) &&
        ((-1 < *(short *)(param_1 + 0x30) && (-1 < *(short *)(param_1 + 0x32))))) &&
       ((-1 < *(short *)(param_1 + 0x34) &&
        ((-1 < *(char *)(param_1 + 0x36) && (-1 < *(int *)(param_1 + 0x38))))))) {
      return 1;
    }
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x655,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, duelBotJob:%d, duelBotGrade:%d, duelBotReward:%d "
                     ,L"prop tran job",L"TakeDuelBotTrainingRoomRewardJob::verifyParameter",
                     *(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x20),
                     (int)*(short *)(param_1 + 0x32),(int)*(short *)(param_1 + 0x34),
                     (int)*(char *)(param_1 + 0x36));
    *param_2 = 0xc4;
  }
  return 0;
}



// ===== sub_93660  TakeDuelBotTrainingRoomRewardJob__handleJob  size=496 =====

undefined8 TakeDuelBotTrainingRoomRewardJob__handleJob(longlong param_1,undefined2 *param_2)

{
  undefined1 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  char cVar4;
  undefined2 uVar5;
  undefined8 *puVar6;
  int local_res10 [2];
  undefined8 *local_res18;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar8;
  undefined8 uVar9;
  
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar9 = 0xfffffffffffffffe;
  *param_2 = 1;
  local_res10[0] = 0;
  cVar4 = CacheDB__TryToTakeDuelBotTrainingRoomReward(local_res10,param_1);
  if (cVar4 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x664,
                     L"[%s], %s; failed to try to take duelbot training room reward, dbRetValue:%d, gameTid:0x%I64X, pcId:0x%I64X, duelBotJob:%d, duelBotGrade:%d, duelBotReward:%d "
                     ,L"prop tran job",L"TakeDuelBotTrainingRoomRewardJob::handleJob",
                     CONCAT44(uVar7,local_res10[0]),*(undefined8 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x20),(int)*(short *)(param_1 + 0x32),
                     (int)*(short *)(param_1 + 0x34),(int)*(char *)(param_1 + 0x36),uVar9);
    if (local_res10[0] == 2) {
      uVar5 = 0xc5;
    }
    else if (local_res10[0] == 3) {
      uVar5 = 0xc6;
    }
    else {
      uVar5 = 0x5d;
    }
    *param_2 = uVar5;
    uVar9 = 0;
  }
  else {
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x675,
                     L"[%s], %s; succeeded to try to take season contents ranking reward, gameTid:0x%I64X, pcId:0x%I64X, duelBotJob:%d, duelBotGrade:%d, duelBotReward:%d "
                     ,L"prop tran job",L"TakeDuelBotTrainingRoomRewardJob::handleJob",
                     *(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar8,(int)*(short *)(param_1 + 0x32)),(int)*(short *)(param_1 + 0x34)
                     ,(int)*(char *)(param_1 + 0x36));
    puVar6 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x68,L"PropertyTransactionJobContext.cpp",0x677);
    local_res18 = puVar6;
    if (puVar6 == (undefined8 *)0x0) {
      puVar6 = (undefined8 *)0x0;
    }
    else {
      uVar7 = *(undefined4 *)(param_1 + 0x38);
      uVar1 = *(undefined1 *)(param_1 + 0x36);
      uVar5 = *(undefined2 *)(param_1 + 0x34);
      uVar2 = *(undefined2 *)(param_1 + 0x32);
      uVar3 = *(undefined2 *)(param_1 + 0x30);
      uVar9 = *(undefined8 *)(param_1 + 0x28);
      FUN_7ff67410d430(puVar6,*(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                       *(undefined4 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x20),
                       *(undefined8 *)(param_1 + 0x10));
      *puVar6 = &DAT_7ff6741de970;
      puVar6[9] = uVar9;
      *(undefined2 *)(puVar6 + 0xb) = uVar3;
      *(undefined2 *)((longlong)puVar6 + 0x5a) = uVar2;
      *(undefined2 *)((longlong)puVar6 + 0x5c) = uVar5;
      *(undefined1 *)((longlong)puVar6 + 0x5e) = uVar1;
      *(undefined4 *)(puVar6 + 0xc) = uVar7;
    }
    if (puVar6 != (undefined8 *)0x0) {
      PropertyTransactionSync__Sync(puVar6);
    }
    uVar9 = 1;
  }
  return uVar9;
}



// ===== sub_93850  TakeAchievementRewardJob__verifyParameter  size=185 =====

undefined8 TakeAchievementRewardJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  
  cVar1 = PropertyTransactionJobContext__verifyParameter();
  if (cVar1 != '\0') {
    if ((((*(longlong *)(param_1 + 0x18) != 0) && (*(longlong *)(param_1 + 0x20) != 0)) &&
        (*(longlong *)(param_1 + 0x28) != 0)) &&
       ((0 < *(short *)(param_1 + 0x30) && (0 < *(short *)(param_1 + 0x32))))) {
      return 1;
    }
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x6ac,
                     L"[%s], %s; invalid parameter, pcId:0x%I64X, achievementId:%d, rewardId:%d, achievementRewardId:0X%I64X"
                     ,L"prop tran job",L"TakeAchievementRewardJob::verifyParameter",
                     *(undefined8 *)(param_1 + 0x20),(int)*(short *)(param_1 + 0x30),
                     (int)*(short *)(param_1 + 0x32),*(undefined8 *)(param_1 + 0x38));
    *param_2 = 0xd2;
  }
  return 0;
}



// ===== sub_93910  TakeAchievementRewardJob__handleJob  size=434 =====

undefined8 TakeAchievementRewardJob__handleJob(longlong param_1,undefined2 *param_2)

{
  undefined2 uVar1;
  char cVar2;
  undefined2 uVar3;
  undefined8 uVar4;
  undefined8 *puVar5;
  int local_res10 [2];
  undefined8 *local_res18;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffc0;
  undefined4 uVar8;
  
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffc0 >> 0x20);
  *param_2 = 1;
  local_res10[0] = 0;
  cVar2 = CacheDB__TryToTakeAchievementReward(local_res10,param_1);
  if (cVar2 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x6bb,
                     L"[%s], %s; failed to try to take achievement reward, dbRetValue:%d, pcId:0x%I64X, achievementId:%d, rewardId:%d, achievementRewardId:0X%I64X"
                     ,L"prop tran job",L"TakeAchievementRewardJob::handleJob",
                     CONCAT44(uVar6,local_res10[0]),*(undefined8 *)(param_1 + 0x20),
                     (int)*(short *)(param_1 + 0x30),CONCAT44(uVar8,(int)*(short *)(param_1 + 0x32))
                     ,*(undefined8 *)(param_1 + 0x38));
    uVar3 = 0x5d;
    if (local_res10[0] == 2) {
      uVar3 = 0xbd;
    }
    *param_2 = uVar3;
    uVar4 = 0;
  }
  else {
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x6c9,
                     L"[%s], %s; succeeded to try to take achievement reward, pcId:0x%I64X, achievementId:%d, rewardId:%d, achievementRewardId:0X%I64X"
                     ,L"prop tran job",L"TakeAchievementRewardJob::handleJob",
                     *(undefined8 *)(param_1 + 0x20),CONCAT44(uVar7,(int)*(short *)(param_1 + 0x30))
                     ,(int)*(short *)(param_1 + 0x32),*(undefined8 *)(param_1 + 0x38));
    puVar5 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x58,L"PropertyTransactionJobContext.cpp",0x6cb);
    local_res18 = puVar5;
    if (puVar5 == (undefined8 *)0x0) {
      puVar5 = (undefined8 *)0x0;
    }
    else {
      uVar3 = *(undefined2 *)(param_1 + 0x32);
      uVar1 = *(undefined2 *)(param_1 + 0x30);
      uVar4 = *(undefined8 *)(param_1 + 0x28);
      FUN_7ff67410d430(puVar5,*(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                       *(undefined4 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x38),
                       *(undefined8 *)(param_1 + 0x10));
      *puVar5 = &DAT_7ff6741de9c0;
      puVar5[9] = uVar4;
      *(undefined2 *)(puVar5 + 10) = uVar1;
      *(undefined2 *)((longlong)puVar5 + 0x52) = uVar3;
    }
    if (puVar5 != (undefined8 *)0x0) {
      PropertyTransactionSync__Sync(puVar5);
    }
    uVar4 = 1;
  }
  return uVar4;
}



// ===== sub_93B80  RegisterCraftJob__Initialize  size=929 =====

undefined8 RegisterCraftJob__Initialize(longlong param_1,longlong *param_2,longlong *param_3)

{
  short *psVar1;
  longlong lVar2;
  longlong lVar3;
  char cVar4;
  short sVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  int iVar8;
  longlong *plVar9;
  int iVar10;
  int iVar11;
  wchar_t *pwVar12;
  int iVar13;
  undefined8 uVar14;
  ulonglong uVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  undefined4 uVar18;
  undefined4 uVar19;
  
  if ((*param_2 == 0) || (*param_3 == 0)) {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x6fc,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p, fpc:0x%p",
                     L"prop tran job",L"RegisterCraftJob::Initialize",*param_2,*param_3);
    FUN_7ff674131110(L"PropertyTransactionJobContext.cpp",0x6fc,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p, fpc:0x%p",
                     L"prop tran job",L"RegisterCraftJob::Initialize",*param_2,*param_3);
    return 0;
  }
  plVar9 = (longlong *)(*param_3 + 0x28);
  (**(code **)(*plVar9 + 8))(plVar9,"hiqqiciiiCQqqcbhbhss;Cihi;",2);
  cVar4 = FUN_7ff67413acb0(*param_3,7,param_1 + 0x18,param_1 + 0x20,(uint *)(param_1 + 0x28),
                           (char *)(param_1 + 0x2c),(undefined4 *)(param_1 + 0x30),
                           (undefined4 *)(param_1 + 0x34),(undefined4 *)(param_1 + 0x38));
  if (cVar4 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x708,
                     L"[%s], %s; failed to decompose packet",L"prop tran job",
                     L"RegisterCraftJob::Initialize");
    uVar6 = 0;
  }
  else {
    uVar19 = *(undefined4 *)(param_1 + 0x78);
    iVar8 = (int)*(char *)(param_1 + 0x2c);
    uVar18 = *(undefined4 *)(param_1 + 0x38);
    uVar17 = *(undefined4 *)(param_1 + 0x34);
    uVar16 = *(undefined4 *)(param_1 + 0x30);
    uVar15 = (ulonglong)*(uint *)(param_1 + 0x28);
    uVar6 = *(undefined8 *)(param_1 + 0x20);
    uVar14 = *(undefined8 *)(param_1 + 0x18);
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x70b,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X, recipeId:%d, unionType:%d costMoney:%d, craftDuration:%d, registrationQuota:%d, outputCount:%d"
                     ,L"prop tran job",L"RegisterCraftJob::Initialize",uVar14,uVar6,uVar15,iVar8,
                     uVar16,uVar17,uVar18,uVar19);
    lVar2 = *(longlong *)(param_1 + 0x10);
    lVar3 = *param_3;
    if (((lVar2 == 0) || (lVar3 == 0)) || (*(longlong *)(lVar2 + 0x18) != 0)) {
LAB_7ff674113e72:
      pwVar12 = L"[%s], %s; failed to decompose packet; sync params";
      uVar7 = 0x70e;
LAB_7ff674113e7f:
      FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",uVar7,pwVar12,L"prop tran job",
                       L"RegisterCraftJob::Initialize",uVar14,uVar6,uVar15,iVar8,uVar16,uVar17,
                       uVar18,uVar19);
      uVar6 = 0;
    }
    else {
      sVar5 = FUN_7ff67413a9a0(lVar3 + 0x28,
                               (ulonglong)*(uint *)(lVar3 + 0x40) + *(longlong *)(lVar3 + 8),
                               *(int *)(lVar3 + 0x10) - *(uint *)(lVar3 + 0x40));
      iVar11 = 0;
      if (0 < sVar5) {
        uVar7 = (**(code **)(*DAT_7ff67421fd50 + 0x20))
                          (DAT_7ff67421fd50,(longlong)sVar5 * 0x70,L"PropertyTransaction.cpp",0x14f)
        ;
        iVar13 = (int)sVar5;
        *(int *)(lVar2 + 0x20) = iVar13;
        iVar10 = 0;
        *(undefined8 *)(lVar2 + 0x18) = uVar7;
        if (0 < iVar13) {
          do {
            cVar4 = FUN_7ff67410ce70((longlong)iVar10 * 0x70 + *(longlong *)(lVar2 + 0x18),
                                     iVar10 + 1,lVar3);
            if (cVar4 == '\0') goto LAB_7ff674113e72;
            iVar10 = iVar10 + 1;
            *(int *)(lVar3 + 0x3c) =
                 *(int *)(lVar3 + 0x50 + (longlong)*(int *)(lVar3 + 0x5c) * 4) + 1;
            psVar1 = (short *)(lVar3 + 0x48 + (longlong)*(int *)(lVar3 + 0x5c) * 2);
            *psVar1 = *psVar1 + -1;
          } while (iVar10 < iVar13);
        }
      }
      FUN_7ff67413a910(lVar3 + 0x28);
      *(undefined1 *)(lVar2 + 0x24) = 1;
      lVar2 = *param_3;
      sVar5 = FUN_7ff67413a9a0(lVar2 + 0x28,
                               (ulonglong)*(uint *)(lVar2 + 0x40) + *(longlong *)(lVar2 + 8),
                               *(int *)(lVar2 + 0x10) - *(uint *)(lVar2 + 0x40));
      *(int *)(param_1 + 0x78) = (int)sVar5;
      if (0 < sVar5) {
        do {
          lVar2 = param_1 + ((longlong)iVar11 * 3 + 0xf) * 4;
          if ((*param_3 == 0) ||
             (cVar4 = FUN_7ff67413acb0(*param_3,3,lVar2,lVar2 + 4,lVar2 + 8), cVar4 == '\0')) {
            pwVar12 = L"[%s], %s; failed to decompose packet; output params";
            uVar7 = 0x715;
            goto LAB_7ff674113e7f;
          }
          lVar2 = *param_3;
          iVar11 = iVar11 + 1;
          *(int *)(lVar2 + 0x3c) = *(int *)(lVar2 + 0x50 + (longlong)*(int *)(lVar2 + 0x5c) * 4) + 1
          ;
          psVar1 = (short *)(lVar2 + 0x48 + (longlong)*(int *)(lVar2 + 0x5c) * 2);
          *psVar1 = *psVar1 + -1;
        } while (iVar11 < *(int *)(param_1 + 0x78));
      }
      FUN_7ff67413a910(*param_3 + 0x28);
      lVar2 = *param_2;
      *(longlong *)(param_1 + 0x98) = lVar2;
      FUN_7ff674081130(lVar2,L"PropertyTransactionJobContext.cpp",0x71d);
      uVar6 = 1;
    }
  }
  return uVar6;
}



// ===== sub_93F30  RegisterCraftJob__ReplyFailure  size=793 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void RegisterCraftJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_1a8 [32];
  wchar_t *local_188;
  wchar_t *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined4 local_168;
  int local_160;
  undefined4 local_158;
  undefined4 local_150;
  undefined4 local_148;
  undefined4 local_140;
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
  if (*param_2 == 0) {
    local_178 = 0;
    local_180 = L"RegisterCraftJob::ReplyFailure";
    local_188 = L"prop tran job";
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x725,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p");
    local_180 = (wchar_t *)*param_2;
    local_188 = L"RegisterCraftJob::ReplyFailure";
    FUN_7ff674131110(L"PropertyTransactionJobContext.cpp",0x725,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"prop tran job");
  }
  else {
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
    local_f8 = 0x128;
    FUN_7ff674096fd0(&local_e0,"hiqqiciECQqqcbQ;",2);
    local_120 = &local_100;
    FUN_7ff674132240(&local_120,&local_e0);
    local_170 = CONCAT44(local_170._4_4_,(int)*param_3);
    local_178 = CONCAT44(local_178._4_4_,*(undefined4 *)(param_1 + 0x30));
    local_180 = (wchar_t *)CONCAT44(local_180._4_4_,(int)*(char *)(param_1 + 0x2c));
    local_188 = (wchar_t *)CONCAT44(local_188._4_4_,*(undefined4 *)(param_1 + 0x28));
    sVar2 = FUN_7ff674097190(local_128,6,*(undefined8 *)(param_1 + 0x18),
                             *(undefined8 *)(param_1 + 0x20));
    if (sVar2 == 0) {
      local_160 = (int)*(char *)(param_1 + 0x2c);
      local_140 = *(undefined4 *)(param_1 + 0x78);
      local_148 = *(undefined4 *)(param_1 + 0x38);
      local_150 = *(undefined4 *)(param_1 + 0x34);
      local_158 = *(undefined4 *)(param_1 + 0x30);
      local_168 = *(undefined4 *)(param_1 + 0x28);
      local_170 = *(undefined8 *)(param_1 + 0x20);
      local_178 = *(undefined8 *)(param_1 + 0x18);
      local_180 = L"RegisterCraftJob::ReplyFailure";
      local_188 = L"prop tran job";
      FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x732,
                       L"[%s], %s; failed to compose register craft failure packet, gameTid:0x%I64X, pcId:0x%I64X, recipeId:%d, unionType:%d costMoney:%d, craftDuration:%d, registrationQuota:%d, outputCount:%d"
                      );
    }
    else if ((*(longlong *)(param_1 + 0x10) == 0) ||
            (cVar1 = FUN_7ff67410d340(*(longlong *)(param_1 + 0x10),local_128), cVar1 == '\0')) {
      local_160 = (int)*(char *)(param_1 + 0x2c);
      local_140 = *(undefined4 *)(param_1 + 0x78);
      local_148 = *(undefined4 *)(param_1 + 0x38);
      local_150 = *(undefined4 *)(param_1 + 0x34);
      local_158 = *(undefined4 *)(param_1 + 0x30);
      local_168 = *(undefined4 *)(param_1 + 0x28);
      local_170 = *(undefined8 *)(param_1 + 0x20);
      local_178 = *(undefined8 *)(param_1 + 0x18);
      local_180 = L"RegisterCraftJob::ReplyFailure";
      local_188 = L"prop tran job";
      FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x737,
                       L"[%s], %s; failed to compose register craft failure packet, gameTid:0x%I64X, pcId:0x%I64X, recipeId:%d, unionType:%d costMoney:%d, craftDuration:%d, registrationQuota:%d, outputCount:%d"
                      );
    }
    else {
      if (local_120 != (undefined **)0x0) {
        (**(code **)(*local_120 + 8))(local_120,local_118);
      }
      FUN_7ff674134550(*param_2,&local_120);
      local_160 = (int)*(char *)(param_1 + 0x2c);
      local_140 = *(undefined4 *)(param_1 + 0x78);
      local_148 = *(undefined4 *)(param_1 + 0x38);
      local_150 = *(undefined4 *)(param_1 + 0x34);
      local_158 = *(undefined4 *)(param_1 + 0x30);
      local_168 = *(undefined4 *)(param_1 + 0x28);
      local_170 = *(undefined8 *)(param_1 + 0x20);
      local_178 = *(undefined8 *)(param_1 + 0x18);
      local_180 = L"RegisterCraftJob::ReplyFailure";
      local_188 = L"prop tran job";
      FUN_7ff674131d20(3,L"PropertyTransactionJobContext.cpp",0x73d,
                       L"[%s], %s; sent register craft failure ack, gameTid:0x%I64X, pcId:0x%I64X, recipeId:%d, unionType:%d costMoney:%d, craftDuration:%d, registrationQuota:%d, outputCount:%d"
                      );
    }
    FUN_7ff674132010(&local_120);
  }
  return;
}



// ===== sub_94250  RegisterCraftJob__verifyParameter  size=591 =====

undefined1 RegisterCraftJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  int *piVar2;
  longlong lVar3;
  undefined8 uVar4;
  wchar_t *pwVar5;
  int iVar6;
  int iVar7;
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffa0;
  undefined4 uVar10;
  longlong lVar9;
  int iVar11;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar13;
  undefined8 uVar12;
  undefined8 in_stack_ffffffffffffffc0;
  undefined4 uVar15;
  undefined8 uVar14;
  int iVar16;
  
  uVar13 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar15 = (undefined4)((ulonglong)in_stack_ffffffffffffffc0 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffffa0 >> 0x20);
  cVar1 = PropertyTransactionJobContext__verifyParameter();
  if (cVar1 == '\0') {
    return 0;
  }
  if (((((*(longlong *)(param_1 + 0x98) == 0) || (lVar9 = *(longlong *)(param_1 + 0x20), lVar9 == 0)
        ) || (iVar11 = *(int *)(param_1 + 0x28), iVar11 == 0)) ||
      ((*(char *)(param_1 + 0x2c) == '\0' || (iVar16 = *(int *)(param_1 + 0x38), iVar16 < 1)))) ||
     (iVar7 = *(int *)(param_1 + 0x78), iVar7 < 1)) {
    iVar7 = *(int *)(param_1 + 0x78);
    cVar1 = *(char *)(param_1 + 0x2c);
    pwVar5 = 
    L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, recipeId:%d, unionType:%d costMoney:%d, craftDuration:%d, registrationQuota:%d, outputCount:%d"
    ;
    iVar16 = *(int *)(param_1 + 0x38);
    uVar4 = 0x74e;
    uVar14 = CONCAT44(uVar15,*(undefined4 *)(param_1 + 0x34));
    uVar12 = CONCAT44(uVar13,*(undefined4 *)(param_1 + 0x30));
    iVar11 = *(int *)(param_1 + 0x28);
    lVar9 = *(longlong *)(param_1 + 0x20);
  }
  else {
    iVar6 = 0;
    if (0 < iVar7) {
      piVar2 = (int *)(param_1 + 0x44);
      do {
        if (((piVar2[-2] == 0) || ((short)piVar2[-1] < 1)) || (*piVar2 < 1)) {
          lVar3 = (longlong)iVar6;
          FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x756,
                           L"[%s], %s; invalid output, index:%d, itemDataId:%u, itemLevel:%d, itemAmount:%d, gameTid:0x%I64X, pcId:0x%I64X, recipeId:%d, unionType:%d costMoney:%d, craftDuration:%d, registrationQuota:%d, outputCount:%d"
                           ,L"prop tran job",L"RegisterCraftJob::verifyParameter",
                           CONCAT44(uVar8,iVar6),
                           CONCAT44(uVar10,*(undefined4 *)(param_1 + (lVar3 * 3 + 0xf) * 4)),
                           (int)*(short *)(param_1 + 0x40 + lVar3 * 0xc),
                           *(undefined4 *)(param_1 + 0x44 + lVar3 * 0xc),
                           *(undefined8 *)(param_1 + 0x18),lVar9,iVar11,
                           (int)*(char *)(param_1 + 0x2c),*(undefined4 *)(param_1 + 0x30),
                           *(undefined4 *)(param_1 + 0x34),iVar16,iVar7);
          goto LAB_7ff67411446a;
        }
        iVar6 = iVar6 + 1;
        piVar2 = piVar2 + 3;
      } while (iVar6 < iVar7);
    }
    cVar1 = FUN_7ff67410e350(param_1 + 0x3c,iVar7);
    if (cVar1 != '\0') {
      return 1;
    }
    cVar1 = *(char *)(param_1 + 0x2c);
    uVar14 = CONCAT44(uVar15,*(undefined4 *)(param_1 + 0x34));
    uVar12 = CONCAT44(uVar13,*(undefined4 *)(param_1 + 0x30));
    pwVar5 = 
    L"[%s], %s; not same item, gameTid:0x%I64X, pcId:0x%I64X, recipeId:%d, unionType:%d costMoney:%d, craftDuration:%d, registrationQuota:%d, outputCount:%d"
    ;
    uVar4 = 0x75d;
  }
  FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",uVar4,pwVar5,L"prop tran job",
                   L"RegisterCraftJob::verifyParameter",*(undefined8 *)(param_1 + 0x18),lVar9,iVar11
                   ,(int)cVar1,uVar12,uVar14,iVar16,iVar7);
LAB_7ff67411446a:
  *param_2 = 4;
  return 0;
}



// ===== sub_944A0  RegisterCraftJob__handleJob  size=495 =====

undefined8 RegisterCraftJob__handleJob(longlong param_1)

{
  char cVar1;
  undefined8 uVar2;
  longlong lVar3;
  undefined4 local_res18 [2];
  longlong local_res20;
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar4;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffc0;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar9;
  
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffc0 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  lVar3 = 0;
  local_res18[0] = 0;
  cVar1 = CacheDB__TryToRegisterCraft(local_res18,param_1);
  if (cVar1 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x769,
                     L"[%s], %s; failed to try to register craft, dbRetValue:%d, gameTid:0x%I64X, pcId:0x%I64X, recipeId:%d, unionType:%d costMoney:%d, craftDuration:%d, registrationQuota:%d, outputCount:%d"
                     ,L"prop tran job",L"RegisterCraftJob::handleJob",CONCAT44(uVar4,local_res18[0])
                     ,*(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                     *(undefined4 *)(param_1 + 0x28),CONCAT44(uVar6,(int)*(char *)(param_1 + 0x2c)),
                     CONCAT44(uVar7,*(undefined4 *)(param_1 + 0x30)),
                     CONCAT44(uVar8,*(undefined4 *)(param_1 + 0x34)),*(undefined4 *)(param_1 + 0x38)
                     ,CONCAT44(uVar9,*(undefined4 *)(param_1 + 0x78)));
    uVar2 = 0;
  }
  else {
    uVar2 = CONCAT44(uVar5,*(undefined4 *)(param_1 + 0x28));
    uVar4 = 0x7ff6;
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x776,
                     L"[%s], %s; succeeded to try to register craft, gameTid:0x%I64X, pcId:0x%I64X, recipeId:%d, unionType:%d costMoney:%d, craftDuration:%d, registrationQuota:%d, outputCount:%d"
                     ,L"prop tran job",L"RegisterCraftJob::handleJob",
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),uVar2,
                     (int)*(char *)(param_1 + 0x2c),CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x30)),
                     CONCAT44(uVar7,*(undefined4 *)(param_1 + 0x34)),
                     CONCAT44(uVar8,*(undefined4 *)(param_1 + 0x38)),*(undefined4 *)(param_1 + 0x78)
                    );
    uVar5 = (undefined4)((ulonglong)uVar2 >> 0x20);
    local_res20 = (**(code **)(*DAT_7ff67421fd50 + 0x18))
                            (DAT_7ff67421fd50,0x108,L"PropertyTransactionJobContext.cpp",0x778);
    if (local_res20 != 0) {
      lVar3 = FUN_7ff67411dc40(local_res20,*(undefined8 *)(param_1 + 0x98),
                               *(undefined8 *)(param_1 + 0x20),*(undefined1 *)(param_1 + 0x2c),
                               CONCAT44(uVar4,*(undefined4 *)(param_1 + 8)),
                               *(undefined8 *)(param_1 + 0x80),*(undefined8 *)(param_1 + 0x10),
                               *(undefined8 *)(param_1 + 0x18),
                               CONCAT44(uVar5,*(undefined4 *)(param_1 + 0x28)),
                               *(undefined4 *)(param_1 + 0x30),*(undefined8 *)(param_1 + 0x80),
                               *(undefined8 *)(param_1 + 0x88),*(undefined8 *)(param_1 + 0x90),
                               *(undefined4 *)(param_1 + 0x78),param_1 + 0x3c);
    }
    if (lVar3 != 0) {
      PropertyTransactionSync__Sync(lVar3);
    }
    uVar2 = 1;
  }
  return uVar2;
}



// ===== sub_94730  TakeCraftJob__Initialize  size=703 =====

undefined8 TakeCraftJob__Initialize(longlong param_1,longlong *param_2,longlong *param_3)

{
  short *psVar1;
  longlong lVar2;
  longlong lVar3;
  char cVar4;
  short sVar5;
  longlong *plVar6;
  int iVar7;
  int iVar8;
  undefined8 uVar9;
  wchar_t *pwVar10;
  short *psVar11;
  
  if ((*param_2 == 0) || (*param_3 == 0)) {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x7aa,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p, fpc:0x%p",
                     L"prop tran job",L"TakeCraftJob::Initialize",*param_2,*param_3);
    FUN_7ff674131110(L"PropertyTransactionJobContext.cpp",0x7aa,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p, fpc:0x%p",
                     L"prop tran job",L"TakeCraftJob::Initialize",*param_2,*param_3);
    return 0;
  }
  plVar6 = (longlong *)(*param_3 + 0x28);
  (**(code **)(*plVar6 + 8))(plVar6,"hiqqqhhCQqqcbhbhss;",2);
  psVar1 = (short *)(param_1 + 0x32);
  psVar11 = psVar1;
  cVar4 = FUN_7ff67413acb0(*param_3,5,param_1 + 0x18,param_1 + 0x20,(undefined8 *)(param_1 + 0x28),
                           (short *)(param_1 + 0x30),psVar1);
  if (cVar4 == '\0') {
    pwVar10 = L"[%s], %s; failed to decompose packet";
    uVar9 = 0x7b4;
  }
  else {
    psVar11 = *(short **)(param_1 + 0x18);
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x7b7,
                     L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                     ,L"prop tran job",L"TakeCraftJob::Initialize",psVar11,
                     *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                     (int)*(short *)(param_1 + 0x30),(int)*psVar1);
    lVar2 = *(longlong *)(param_1 + 0x10);
    lVar3 = *param_3;
    if (((lVar2 != 0) && (lVar3 != 0)) && (*(longlong *)(lVar2 + 0x18) == 0)) {
      sVar5 = FUN_7ff67413a9a0(lVar3 + 0x28,
                               (ulonglong)*(uint *)(lVar3 + 0x40) + *(longlong *)(lVar3 + 8),
                               *(int *)(lVar3 + 0x10) - *(uint *)(lVar3 + 0x40));
      if (0 < sVar5) {
        uVar9 = (**(code **)(*DAT_7ff67421fd50 + 0x20))
                          (DAT_7ff67421fd50,(longlong)sVar5 * 0x70,L"PropertyTransaction.cpp",0x14f)
        ;
        iVar8 = 0;
        iVar7 = (int)sVar5;
        *(int *)(lVar2 + 0x20) = iVar7;
        *(undefined8 *)(lVar2 + 0x18) = uVar9;
        if (0 < iVar7) {
          do {
            cVar4 = FUN_7ff67410ce70((longlong)iVar8 * 0x70 + *(longlong *)(lVar2 + 0x18),iVar8 + 1,
                                     lVar3);
            if (cVar4 == '\0') goto LAB_7ff67411494d;
            iVar8 = iVar8 + 1;
            *(int *)(lVar3 + 0x3c) =
                 *(int *)(lVar3 + 0x50 + (longlong)*(int *)(lVar3 + 0x5c) * 4) + 1;
            psVar1 = (short *)(lVar3 + 0x48 + (longlong)*(int *)(lVar3 + 0x5c) * 2);
            *psVar1 = *psVar1 + -1;
          } while (iVar8 < iVar7);
        }
      }
      FUN_7ff67413a910(lVar3 + 0x28);
      *(undefined1 *)(lVar2 + 0x24) = 1;
      lVar2 = *param_2;
      *(longlong *)(param_1 + 0x38) = lVar2;
      FUN_7ff674081130(lVar2,L"PropertyTransactionJobContext.cpp",0x7bf);
      return 1;
    }
LAB_7ff67411494d:
    pwVar10 = L"[%s], %s; failed to decompose packet; sync params";
    uVar9 = 0x7ba;
  }
  FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",uVar9,pwVar10,L"prop tran job",
                   L"TakeCraftJob::Initialize",psVar11);
  return 0;
}



// ===== sub_949F0  TakeCraftJob__ReplyFailure  size=743 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void TakeCraftJob__ReplyFailure(longlong param_1,longlong *param_2,short *param_3)

{
  char cVar1;
  short sVar2;
  undefined1 auStack_198 [32];
  wchar_t *local_178;
  wchar_t *local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 local_158;
  int local_150;
  int local_148;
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
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_198;
  if (*param_2 == 0) {
    local_168 = 0;
    local_170 = L"TakeCraftJob::ReplyFailure";
    local_178 = L"prop tran job";
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x7c7,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p");
    local_170 = (wchar_t *)*param_2;
    local_178 = L"TakeCraftJob::ReplyFailure";
    FUN_7ff674131110(L"PropertyTransactionJobContext.cpp",0x7c7,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"prop tran job");
  }
  else {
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
    local_f8 = 299;
    FUN_7ff674096fd0(&local_e0,"hiqqqhECQqqcbQ;",2);
    local_120 = &local_100;
    FUN_7ff674132240(&local_120,&local_e0);
    local_168 = CONCAT44(local_168._4_4_,(int)*param_3);
    local_170 = (wchar_t *)CONCAT44(local_170._4_4_,(int)*(short *)(param_1 + 0x30));
    local_178 = *(wchar_t **)(param_1 + 0x28);
    sVar2 = FUN_7ff674097190(local_128,5,*(undefined8 *)(param_1 + 0x18),
                             *(undefined8 *)(param_1 + 0x20));
    if (sVar2 == 0) {
      local_148 = (int)*(short *)(param_1 + 0x32);
      local_150 = (int)*(short *)(param_1 + 0x30);
      local_158 = *(undefined8 *)(param_1 + 0x28);
      local_160 = *(undefined8 *)(param_1 + 0x20);
      local_168 = *(undefined8 *)(param_1 + 0x18);
      local_170 = L"TakeCraftJob::ReplyFailure";
      local_178 = L"prop tran job";
      FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x7d3,
                       L"[%s], %s; failed to compose take craft failure packet, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                      );
    }
    else if ((*(longlong *)(param_1 + 0x10) == 0) ||
            (cVar1 = FUN_7ff67410d340(*(longlong *)(param_1 + 0x10),local_128), cVar1 == '\0')) {
      local_148 = (int)*(short *)(param_1 + 0x32);
      local_150 = (int)*(short *)(param_1 + 0x30);
      local_158 = *(undefined8 *)(param_1 + 0x28);
      local_160 = *(undefined8 *)(param_1 + 0x20);
      local_168 = *(undefined8 *)(param_1 + 0x18);
      local_170 = L"TakeCraftJob::ReplyFailure";
      local_178 = L"prop tran job";
      FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x7d8,
                       L"[%s], %s; failed to compose take craft failure packet, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                      );
    }
    else {
      if (local_120 != (undefined **)0x0) {
        (**(code **)(*local_120 + 8))(local_120,local_118);
      }
      FUN_7ff674134550(*param_2,&local_120);
      local_148 = (int)*(short *)(param_1 + 0x32);
      local_150 = (int)*(short *)(param_1 + 0x30);
      local_158 = *(undefined8 *)(param_1 + 0x28);
      local_160 = *(undefined8 *)(param_1 + 0x20);
      local_168 = *(undefined8 *)(param_1 + 0x18);
      local_170 = L"TakeCraftJob::ReplyFailure";
      local_178 = L"prop tran job";
      FUN_7ff674131d20(3,L"PropertyTransactionJobContext.cpp",0x7de,
                       L"[%s], %s; sent take craft failure ack, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                      );
    }
    FUN_7ff674132010(&local_120);
  }
  return;
}



// ===== sub_94CE0  TakeCraftJob__verifyParameter  size=180 =====

undefined8 TakeCraftJob__verifyParameter(longlong param_1,undefined2 *param_2)

{
  char cVar1;
  
  cVar1 = PropertyTransactionJobContext__verifyParameter();
  if (cVar1 != '\0') {
    if (((*(longlong *)(param_1 + 0x38) != 0) && (*(longlong *)(param_1 + 0x20) != 0)) &&
       (*(longlong *)(param_1 + 0x28) != 0)) {
      return 1;
    }
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x7ec,
                     L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                     ,L"prop tran job",L"TakeCraftJob::verifyParameter",
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                     *(undefined8 *)(param_1 + 0x28),(int)*(short *)(param_1 + 0x30),
                     (int)*(short *)(param_1 + 0x32));
    *param_2 = 4;
  }
  return 0;
}



// ===== sub_94DA0  TakeCraftJob__handleJob  size=452 =====

undefined8 TakeCraftJob__handleJob(longlong param_1,undefined2 *param_2)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  char cVar5;
  undefined8 *puVar6;
  undefined4 local_res18 [2];
  undefined8 *local_res20;
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar8;
  undefined8 uVar9;
  
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  uVar9 = 0xfffffffffffffffe;
  local_res18[0] = 0;
  cVar5 = CacheDB__TryToTakeCraft(local_res18,param_1);
  if (cVar5 == '\0') {
    FUN_7ff674131d20(0,L"PropertyTransactionJobContext.cpp",0x7f8,
                     L"[%s], %s; failed to try to take craft, dbRetValue:%d, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                     ,L"prop tran job",L"TakeCraftJob::handleJob",CONCAT44(uVar7,local_res18[0]),
                     *(undefined8 *)(param_1 + 0x18),*(undefined8 *)(param_1 + 0x20),
                     *(undefined8 *)(param_1 + 0x28),(int)*(short *)(param_1 + 0x30),
                     (int)*(short *)(param_1 + 0x32),uVar9);
    *param_2 = 0x5d;
    uVar9 = 0;
  }
  else {
    FUN_7ff674131d20(1,L"PropertyTransactionJobContext.cpp",0x7fd,
                     L"[%s], %s; succeeded to try to take craft, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                     ,L"prop tran job",L"TakeCraftJob::handleJob",*(undefined8 *)(param_1 + 0x18),
                     *(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                     CONCAT44(uVar8,(int)*(short *)(param_1 + 0x30)),(int)*(short *)(param_1 + 0x32)
                    );
    puVar6 = (undefined8 *)
             (**(code **)(*DAT_7ff67421fd50 + 0x18))
                       (DAT_7ff67421fd50,0x68,L"PropertyTransactionJobContext.cpp",0x7ff);
    local_res20 = puVar6;
    if (puVar6 == (undefined8 *)0x0) {
      puVar6 = (undefined8 *)0x0;
    }
    else {
      uVar1 = *(undefined2 *)(param_1 + 0x32);
      uVar2 = *(undefined2 *)(param_1 + 0x30);
      uVar9 = *(undefined8 *)(param_1 + 0x18);
      uVar3 = *(undefined8 *)(param_1 + 0x28);
      uVar4 = *(undefined8 *)(param_1 + 0x20);
      FUN_7ff67410d430(puVar6,*(undefined8 *)(param_1 + 0x38),uVar4,*(undefined4 *)(param_1 + 8),
                       uVar3,*(undefined8 *)(param_1 + 0x10));
      *puVar6 = &DAT_7ff6741dea60;
      puVar6[9] = uVar9;
      puVar6[10] = uVar4;
      puVar6[0xb] = uVar3;
      *(undefined2 *)(puVar6 + 0xc) = uVar2;
      *(undefined2 *)((longlong)puVar6 + 0x62) = uVar1;
    }
    if (puVar6 != (undefined8 *)0x0) {
      PropertyTransactionSync__Sync(puVar6);
    }
    uVar9 = 1;
  }
  return uVar9;
}



// ===== sub_951C0  TryWarehouseItemAcquisitionSync__HandlePropertyTransactionSyncFailure  size=683 =====

void TryWarehouseItemAcquisitionSync__HandlePropertyTransactionSyncFailure
               (longlong param_1,char param_2)

{
  longlong lVar1;
  char cVar2;
  short sVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 local_res10 [2];
  undefined8 in_stack_ffffffffffffff68;
  undefined8 uVar8;
  undefined8 in_stack_ffffffffffffff78;
  undefined8 uVar9;
  undefined4 uVar10;
  undefined8 in_stack_ffffffffffffff90;
  undefined8 uVar11;
  undefined4 uVar12;
  undefined *local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined2 *local_30;
  longlong local_28;
  longlong local_20;
  
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffff78 >> 0x20);
  uVar12 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffff68 >> 0x20);
  uVar7 = 0;
  if (param_2 != '\0') {
    local_res10[0] = 0;
    cVar2 = CacheDB__EndPropertyTransaction
                      (local_res10,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                       *(undefined8 *)(param_1 + 0x30),1);
    if (cVar2 != '\0') {
      sVar3 = 0x60;
      goto LAB_7ff674115294;
    }
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (lVar1 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(lVar1 + 0x20);
    }
    uVar11 = CONCAT44(uVar12,uVar4);
    uVar9 = CONCAT44(uVar10,*(undefined4 *)(param_1 + 0x28));
    uVar8 = CONCAT44(uVar5,local_res10[0]);
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x41,
                     L"[%s], %s; failed to end property transaction, dbRetValue:%d, rollback:yes, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X"
                     ,L"cache callback",
                     L"TryWarehouseItemAcquisitionSync::HandlePropertyTransactionSyncFailure",uVar8,
                     *(undefined8 *)(param_1 + 0x20),uVar9,*(undefined8 *)(param_1 + 0x30),lVar1,
                     uVar11,*(undefined8 *)(param_1 + 0x48));
    uVar10 = (undefined4)((ulonglong)uVar9 >> 0x20);
    uVar12 = (undefined4)((ulonglong)uVar11 >> 0x20);
    uVar5 = (undefined4)((ulonglong)uVar8 >> 0x20);
  }
  sVar3 = 0x5f;
LAB_7ff674115294:
  local_30 = (undefined2 *)0x0;
  local_38 = 0;
  local_28 = 0;
  local_20 = 0;
  local_50 = &DAT_7ff67417a430;
  local_48 = 0;
  local_40 = 0;
  FUN_7ff674096fd0(&local_50,&DAT_7ff674179cd8,0);
  local_50 = &DAT_7ff67417a430;
  local_28 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
  local_30 = (undefined2 *)(local_28 + 0x20);
  *local_30 = 2;
  iVar6 = (int)sVar3;
  local_20 = local_28;
  sVar3 = FUN_7ff6741323c0(&local_38,&local_50,4,0xca,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x20),CONCAT44(uVar5,iVar6));
  if (sVar3 == 0) {
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (lVar1 == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = *(undefined4 *)(lVar1 + 0x20);
    }
    uVar4 = 0x7ff6;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x51,
                     L"== CRASH == [%s], %s; failed to compose reply fail packet, failReason:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X"
                     ,L"cache callback",
                     L"TryWarehouseItemAcquisitionSync::HandlePropertyTransactionSyncFailure",iVar6,
                     *(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar10,*(undefined4 *)(param_1 + 0x28)),
                     *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar12,uVar5),
                     *(undefined8 *)(param_1 + 0x48));
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (lVar1 != 0) {
      uVar7 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x51,
                     L"== CRASH == [%s], %s; failed to compose reply fail packet, failReason:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X"
                     ,L"cache callback",
                     L"TryWarehouseItemAcquisitionSync::HandlePropertyTransactionSyncFailure",
                     CONCAT44(uVar4,iVar6),*(undefined8 *)(param_1 + 0x20),
                     *(undefined4 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x30),lVar1,uVar7,
                     *(undefined8 *)(param_1 + 0x48));
  }
  else if (*(longlong *)(param_1 + 0x18) != 0) {
    FUN_7ff674134550(*(longlong *)(param_1 + 0x18),&local_38);
  }
  FUN_7ff674132010(&local_38);
  return;
}



// ===== sub_95610  DepositInGuildBankSync__HandlePropertyTransactionSyncSuccess  size=252 =====

void DepositInGuildBankSync__HandlePropertyTransactionSyncSuccess(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 local_res8 [2];
  
  uVar3 = 0;
  local_res8[0] = 0;
  cVar2 = CacheDB__FinishToDepositInGuildBank
                    (local_res8,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30));
  if (cVar2 != '\0') {
    DepositInGuildBankSync__sendOk(param_1);
    return;
  }
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (lVar1 != 0) {
    uVar3 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x85,
                   L"[%s], %s; failed to finish to deposit in guild bank, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, itemCount:%d"
                   ,L"cache callback",
                   L"DepositInGuildBankSync::HandlePropertyTransactionSyncSuccess",local_res8[0],
                   *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                   *(undefined8 *)(param_1 + 0x50),param_1 + 0x58,*(undefined4 *)(param_1 + 0xa8));
  DepositInGuildBankSync__sendFail(param_1,0x5e);
  return;
}



// ===== sub_95710  DepositInGuildBankSync__HandlePropertyTransactionSyncFailure  size=383 =====

void DepositInGuildBankSync__HandlePropertyTransactionSyncFailure(longlong param_1,char param_2)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined4 local_res10 [6];
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffd0;
  undefined4 uVar9;
  undefined8 in_stack_ffffffffffffffe8;
  undefined4 uVar10;
  
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffffe8 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffd0 >> 0x20);
  if (param_2 != '\0') {
    uVar3 = 0;
    local_res10[0] = 0;
    cVar2 = CacheDB__CancelToDepositInGuildBank
                      (local_res10,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                       *(undefined8 *)(param_1 + 0x50));
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (cVar2 != '\0') {
      if (lVar1 != 0) {
        uVar3 = *(undefined4 *)(lVar1 + 0x20);
      }
      FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x98,
                       L"[%s], %s; succeeded to cancel to deposit in guild bank, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, itemCount:%d"
                       ,L"cache callback",
                       L"DepositInGuildBankSync::HandlePropertyTransactionSyncFailure",
                       *(undefined8 *)(param_1 + 0x20),
                       CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x28)),
                       *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar8,uVar3),
                       *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50),
                       param_1 + 0x58,CONCAT44(uVar10,*(undefined4 *)(param_1 + 0xa8)));
      uVar4 = 0x60;
      goto LAB_7ff6741157e3;
    }
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x94,
                     L"[%s], %s; failed to cancel to deposit in guild bank, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, itemCount:%d"
                     ,L"cache callback",
                     L"DepositInGuildBankSync::HandlePropertyTransactionSyncFailure",
                     CONCAT44(uVar5,local_res10[0]),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar7,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30)
                     ,lVar1,CONCAT44(uVar9,uVar3),*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x50),param_1 + 0x58,*(undefined4 *)(param_1 + 0xa8))
    ;
  }
  uVar4 = 0x5f;
LAB_7ff6741157e3:
  DepositInGuildBankSync__sendFail(param_1,uVar4);
  return;
}



// ===== sub_95890  DepositInGuildBankSync__sendOk  size=1161 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void DepositInGuildBankSync__sendOk(longlong param_1)

{
  longlong lVar1;
  short sVar2;
  longlong lVar3;
  undefined4 uVar4;
  int iVar5;
  longlong lVar6;
  undefined4 uVar7;
  undefined1 auStack_1b8 [32];
  wchar_t *local_198;
  wchar_t *local_190;
  undefined8 local_188;
  longlong local_180;
  longlong local_178;
  longlong local_170;
  undefined8 local_168;
  undefined8 local_160;
  longlong local_158;
  longlong local_150;
  undefined8 local_148;
  undefined8 local_140;
  longlong local_138;
  longlong local_130;
  undefined4 local_128;
  undefined8 local_118;
  undefined2 *local_110;
  longlong local_108;
  longlong local_100;
  longlong local_f8 [2];
  undefined *local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined8 auStack_d0 [3];
  int aiStack_b8 [10];
  int aiStack_90 [18];
  int local_48;
  ulonglong local_38;
  
  local_f8[1] = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_1b8;
  uVar7 = 0;
  local_110 = (undefined2 *)0x0;
  local_118 = 0;
  local_108 = 0;
  local_100 = 0;
  local_e8 = &DAT_7ff67417a430;
  local_e0 = 0;
  local_d8 = 0;
  FUN_7ff674096fd0(local_f8 + 2,"hqqqsCihi;",0);
  local_e8 = &DAT_7ff67419e9b0;
  aiStack_b8[3] = -1;
  local_48 = -1;
  lVar3 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
  local_110 = (undefined2 *)(lVar3 + 0x20);
  *local_110 = 2;
  lVar6 = param_1 + 0x58;
  local_188 = *(undefined8 *)(param_1 + 0x20);
  local_190 = *(wchar_t **)(param_1 + 0x50);
  local_198 = *(wchar_t **)(param_1 + 0x48);
  local_180 = lVar6;
  local_108 = lVar3;
  local_100 = lVar3;
  sVar2 = FUN_7ff6741323c0(&local_118,local_f8 + 2,5,0x8d);
  if (sVar2 == 0) {
    local_170 = *(longlong *)(param_1 + 0x38);
    if (local_170 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(local_170 + 0x20);
    }
    local_148 = CONCAT44(local_148._4_4_,*(undefined4 *)(param_1 + 0xa8));
    local_158 = *(undefined8 *)(param_1 + 0x50);
    local_160 = *(undefined8 *)(param_1 + 0x48);
    local_168 = CONCAT44(local_168._4_4_,uVar4);
    local_178 = *(undefined8 *)(param_1 + 0x30);
    local_180 = CONCAT44(local_180._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_188 = *(undefined8 *)(param_1 + 0x20);
    local_190 = L"DepositInGuildBankSync::sendOk";
    local_198 = L"cache callback";
    local_150 = lVar6;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0xab,
                     L"== CRASH == [%s], %s; failed to compose deposit in guild bank ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, itemCount:%d"
                    );
    local_178 = *(longlong *)(param_1 + 0x38);
    if (local_178 != 0) {
      uVar7 = *(undefined4 *)(local_178 + 0x20);
    }
    local_150 = CONCAT44(local_150._4_4_,*(undefined4 *)(param_1 + 0xa8));
    local_160 = *(undefined8 *)(param_1 + 0x50);
    local_168 = *(undefined8 *)(param_1 + 0x48);
    local_170 = CONCAT44(local_170._4_4_,uVar7);
    local_180 = *(longlong *)(param_1 + 0x30);
    local_188 = CONCAT44(local_188._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_190 = *(wchar_t **)(param_1 + 0x20);
    local_198 = L"DepositInGuildBankSync::sendOk";
    local_158 = lVar6;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0xab,
                     L"== CRASH == [%s], %s; failed to compose deposit in guild bank ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, itemCount:%d"
                     ,L"cache callback");
  }
  else {
    FUN_7ff67413a200(local_f8 + 2,&local_118);
    iVar5 = 0;
    if (0 < *(int *)(param_1 + 0xa8)) {
      lVar6 = 0;
      do {
        lVar1 = *(longlong *)(param_1 + 0xa0);
        local_190 = (wchar_t *)CONCAT44(local_190._4_4_,*(undefined4 *)(lVar6 + 8 + lVar1));
        local_198 = (wchar_t *)CONCAT44(local_198._4_4_,(int)*(short *)(lVar6 + 4 + lVar1));
        sVar2 = FUN_7ff6741323c0(&local_118,local_f8 + 2,3,*(undefined4 *)(lVar6 + lVar1));
        if (sVar2 == 0) {
          local_150 = *(longlong *)(param_1 + 0x38);
          if (local_150 == 0) {
            uVar4 = 0;
          }
          else {
            uVar4 = *(undefined4 *)(local_150 + 0x20);
          }
          local_128 = *(undefined4 *)(param_1 + 0xa8);
          local_130 = param_1 + 0x58;
          local_138 = *(undefined8 *)(param_1 + 0x50);
          local_140 = *(undefined8 *)(param_1 + 0x48);
          local_148 = CONCAT44(local_148._4_4_,uVar4);
          local_158 = *(undefined8 *)(param_1 + 0x30);
          local_160 = CONCAT44(local_160._4_4_,*(undefined4 *)(param_1 + 0x28));
          local_168 = *(undefined8 *)(param_1 + 0x20);
          local_170 = CONCAT44(local_170._4_4_,*(undefined4 *)(lVar6 + 8 + lVar1));
          local_190 = L"DepositInGuildBankSync::sendOk";
          local_198 = L"cache callback";
          local_178._0_4_ = (int)*(short *)(lVar6 + 4 + lVar1);
          local_180._0_4_ = *(undefined4 *)(lVar6 + lVar1);
          local_188._0_4_ = iVar5;
          FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0xb5,
                           L"== CRASH == [%s], %s; failed to compose item list for deposit in guild bank ok packet, index:%d, itemDataId:%u, itemLevel:%d, itemAmount:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, itemCount:%d"
                          );
          local_158 = *(longlong *)(param_1 + 0x38);
          if (local_158 != 0) {
            uVar7 = *(undefined4 *)(local_158 + 0x20);
          }
          local_130 = CONCAT44(local_130._4_4_,*(undefined4 *)(param_1 + 0xa8));
          local_138 = param_1 + 0x58;
          local_140 = *(undefined8 *)(param_1 + 0x50);
          local_148 = *(undefined8 *)(param_1 + 0x48);
          local_150 = CONCAT44(local_150._4_4_,uVar7);
          local_160 = *(undefined8 *)(param_1 + 0x30);
          local_168 = CONCAT44(local_168._4_4_,*(undefined4 *)(param_1 + 0x28));
          local_170 = *(undefined8 *)(param_1 + 0x20);
          local_178 = CONCAT44(local_178._4_4_,*(undefined4 *)(lVar6 + 8 + lVar1));
          local_180 = CONCAT44(local_180._4_4_,(int)*(short *)(lVar6 + 4 + lVar1));
          local_188 = CONCAT44(local_188._4_4_,*(undefined4 *)(lVar6 + lVar1));
          local_190 = (wchar_t *)CONCAT44(local_190._4_4_,iVar5);
          local_198 = L"DepositInGuildBankSync::sendOk";
          FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0xb5,
                           L"== CRASH == [%s], %s; failed to compose item list for deposit in guild bank ok packet, index:%d, itemDataId:%u, itemLevel:%d, itemAmount:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, itemCount:%d"
                           ,L"cache callback");
          goto LAB_7ff674115ce3;
        }
        if (local_48 < 0) {
          local_d8 = CONCAT44(aiStack_b8[aiStack_b8[3]] + 1,(undefined4)local_d8);
        }
        else {
          aiStack_90[(longlong)local_48 * 8] = aiStack_b8[aiStack_b8[3]] + 1;
        }
        *(short *)auStack_d0[aiStack_b8[3]] = *(short *)auStack_d0[aiStack_b8[3]] + 1;
        iVar5 = iVar5 + 1;
        lVar6 = lVar6 + 0xc;
      } while (iVar5 < *(int *)(param_1 + 0xa8));
    }
    FUN_7ff67413a4d0(local_f8 + 2);
    lVar6 = *(longlong *)(param_1 + 0x18);
    if (lVar6 != 0) {
      FUN_7ff674143c80(lVar3,*(undefined8 *)(lVar6 + 0x108),*(undefined8 *)(lVar6 + 0x120));
      local_f8[0] = lVar3;
      (*(code *)0x7ffddd12d780)(lVar6 + 0x18);
      FUN_7ff6741349a0(lVar6,local_f8);
      (*(code *)0x7ffddd12d880)(lVar6 + 0x18);
    }
  }
LAB_7ff674115ce3:
  FUN_7ff674132010(&local_118);
  return;
}



// ===== sub_95D20  DepositInGuildBankSync__sendFail  size=848 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void DepositInGuildBankSync__sendFail(longlong param_1,short param_2)

{
  longlong lVar1;
  longlong lVar2;
  char cVar3;
  short sVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined1 auStack_1b8 [32];
  wchar_t *local_198;
  wchar_t *local_190;
  undefined8 local_188;
  undefined8 local_180;
  longlong local_178;
  longlong local_170;
  undefined8 local_168;
  undefined8 local_160;
  longlong local_158;
  longlong local_150;
  undefined4 local_148;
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
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_1b8;
  uVar6 = 0;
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
  local_f8 = 0x8e;
  FUN_7ff674096fd0(&local_e0,"hiqqqsECQqqcbQ;",2);
  local_120 = &local_100;
  FUN_7ff674132240(&local_120,&local_e0);
  lVar1 = param_1 + 0x58;
  local_188 = CONCAT44(local_188._4_4_,(int)param_2);
  local_198 = *(wchar_t **)(param_1 + 0x20);
  local_190 = (wchar_t *)lVar1;
  sVar4 = FUN_7ff674097190(local_128,5,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x50));
  lVar2 = *(longlong *)(param_1 + 0x38);
  if (sVar4 == 0) {
    if (lVar2 == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = *(undefined4 *)(lVar2 + 0x20);
    }
    local_148 = *(undefined4 *)(param_1 + 0xa8);
    local_158 = *(undefined8 *)(param_1 + 0x50);
    local_160 = *(undefined8 *)(param_1 + 0x48);
    local_168 = CONCAT44(local_168._4_4_,uVar5);
    local_178 = *(undefined8 *)(param_1 + 0x30);
    local_180 = CONCAT44(local_180._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_188 = *(undefined8 *)(param_1 + 0x20);
    local_190 = L"DepositInGuildBankSync::sendFail";
    local_198 = L"cache callback";
    local_170 = lVar2;
    local_150 = lVar1;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0xc5,
                     L"== CRASH == [%s], %s; failed to compose deposit in guild bank fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, itemCount:%d"
                    );
    local_178 = *(longlong *)(param_1 + 0x38);
    if (local_178 != 0) {
      uVar6 = *(undefined4 *)(local_178 + 0x20);
    }
    local_150 = CONCAT44(local_150._4_4_,*(undefined4 *)(param_1 + 0xa8));
    local_160 = *(undefined8 *)(param_1 + 0x50);
    local_168 = *(undefined8 *)(param_1 + 0x48);
    local_170 = CONCAT44(local_170._4_4_,uVar6);
    local_180 = *(undefined8 *)(param_1 + 0x30);
    local_188 = CONCAT44(local_188._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_190 = *(wchar_t **)(param_1 + 0x20);
    local_198 = L"DepositInGuildBankSync::sendFail";
    local_158 = lVar1;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0xc5,
                     L"== CRASH == [%s], %s; failed to compose deposit in guild bank fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, itemCount:%d"
                     ,L"cache callback");
  }
  else if ((lVar2 == 0) || (cVar3 = FUN_7ff67410d340(lVar2,local_128), cVar3 == '\0')) {
    local_170 = *(longlong *)(param_1 + 0x38);
    if (local_170 == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = *(undefined4 *)(local_170 + 0x20);
    }
    local_148 = *(undefined4 *)(param_1 + 0xa8);
    local_158 = *(undefined8 *)(param_1 + 0x50);
    local_160 = *(undefined8 *)(param_1 + 0x48);
    local_168 = CONCAT44(local_168._4_4_,uVar5);
    local_178 = *(undefined8 *)(param_1 + 0x30);
    local_180 = CONCAT44(local_180._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_188 = *(undefined8 *)(param_1 + 0x20);
    local_190 = L"DepositInGuildBankSync::sendFail";
    local_198 = L"cache callback";
    local_150 = lVar1;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0xcb,
                     L"== CRASH == [%s], %s; failed to compose sync result list for deposit in guild bank fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, itemCount:%d"
                    );
    local_178 = *(longlong *)(param_1 + 0x38);
    if (local_178 != 0) {
      uVar6 = *(undefined4 *)(local_178 + 0x20);
    }
    local_150 = CONCAT44(local_150._4_4_,*(undefined4 *)(param_1 + 0xa8));
    local_160 = *(undefined8 *)(param_1 + 0x50);
    local_168 = *(undefined8 *)(param_1 + 0x48);
    local_170 = CONCAT44(local_170._4_4_,uVar6);
    local_180 = *(undefined8 *)(param_1 + 0x30);
    local_188 = CONCAT44(local_188._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_190 = *(wchar_t **)(param_1 + 0x20);
    local_198 = L"DepositInGuildBankSync::sendFail";
    local_158 = lVar1;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0xcb,
                     L"== CRASH == [%s], %s; failed to compose sync result list for deposit in guild bank fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, itemCount:%d"
                     ,L"cache callback");
  }
  else {
    if (local_120 != (undefined **)0x0) {
      (**(code **)(*local_120 + 8))(local_120,local_118);
    }
    FUN_7ff67410e2e0(param_1,&local_120);
  }
  FUN_7ff674132010(&local_120);
  return;
}



// ===== sub_96220  ContractGuildCraftSync__HandlePropertyTransactionSyncSuccess  size=323 =====

void ContractGuildCraftSync__HandlePropertyTransactionSyncSuccess(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 local_res8 [2];
  
  uVar3 = 0;
  local_res8[0] = 0;
  cVar2 = CacheDB__FinishToContractGuildCraft
                    (local_res8,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0xa0),*(undefined8 *)(param_1 + 0x50),
                     0 < *(int *)(param_1 + 0xb0));
  if (cVar2 != '\0') {
    ContractGuildCraftSync__sendOk(param_1);
    return;
  }
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (lVar1 != 0) {
    uVar3 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x10a,
                   L"[%s], %s; failed to finish to contract guild craft, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, craftId:0x%I64X, bankPaymentCount:%d"
                   ,L"cache callback",
                   L"ContractGuildCraftSync::HandlePropertyTransactionSyncSuccess",local_res8[0],
                   *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                   *(undefined8 *)(param_1 + 0x50),param_1 + 0x58,(int)*(char *)(param_1 + 0x9a),
                   (int)*(char *)(param_1 + 0x9b),*(undefined8 *)(param_1 + 0xa0),
                   *(undefined4 *)(param_1 + 0xb0));
  ContractGuildCraftSync__sendFail(param_1,0x5e);
  return;
}



// ===== sub_96370  ContractGuildCraftSync__HandlePropertyTransactionSyncFailure  size=517 =====

void ContractGuildCraftSync__HandlePropertyTransactionSyncFailure(longlong param_1,char param_2)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined4 local_res10 [6];
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar9;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar10;
  
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  if (param_2 != '\0') {
    uVar3 = 0;
    local_res10[0] = 0;
    cVar2 = CacheDB__CancelToContractGuildCraft
                      (local_res10,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                       *(undefined8 *)(param_1 + 0xa0),*(undefined8 *)(param_1 + 0x50),
                       *(undefined1 *)(param_1 + 0x9a),*(undefined1 *)(param_1 + 0x9b),
                       0 < *(int *)(param_1 + 0xb0));
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (cVar2 != '\0') {
      if (lVar1 != 0) {
        uVar3 = *(undefined4 *)(lVar1 + 0x20);
      }
      FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x11f,
                       L"[%s], %s; succeeded to cancel to contract guild craft, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, craftId:0x%I64X, bankPaymentCount:%d"
                       ,L"cache callback",
                       L"ContractGuildCraftSync::HandlePropertyTransactionSyncFailure",
                       *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                       *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar6,uVar3),
                       *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50),
                       param_1 + 0x58,CONCAT44(uVar8,(int)*(char *)(param_1 + 0x9a)),
                       (int)*(char *)(param_1 + 0x9b),*(undefined8 *)(param_1 + 0xa0),
                       CONCAT44(uVar10,*(undefined4 *)(param_1 + 0xb0)));
      uVar4 = 0x60;
      goto LAB_7ff6741164a0;
    }
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x11b,
                     L"[%s], %s; failed to cancel to contract guild craft, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, craftId:0x%I64X, bankPaymentCount:%d"
                     ,L"cache callback",
                     L"ContractGuildCraftSync::HandlePropertyTransactionSyncFailure",local_res10[0],
                     *(undefined8 *)(param_1 + 0x20),CONCAT44(uVar5,*(undefined4 *)(param_1 + 0x28))
                     ,*(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar7,uVar3),
                     *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50),param_1 + 0x58,
                     (int)*(char *)(param_1 + 0x9a),CONCAT44(uVar9,(int)*(char *)(param_1 + 0x9b)),
                     *(undefined8 *)(param_1 + 0xa0),*(undefined4 *)(param_1 + 0xb0));
  }
  uVar4 = 0x5f;
LAB_7ff6741164a0:
  ContractGuildCraftSync__sendFail(param_1,uVar4);
  return;
}



// ===== sub_96580  ContractGuildCraftSync__sendOk  size=1343 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void ContractGuildCraftSync__sendOk(longlong param_1)

{
  longlong lVar1;
  short sVar2;
  longlong lVar3;
  longlong lVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  undefined1 auStack_1c8 [32];
  wchar_t *local_1a8;
  wchar_t *local_1a0;
  longlong local_198;
  undefined8 local_190;
  longlong local_188;
  longlong local_180;
  undefined8 local_178;
  undefined8 local_170;
  longlong local_168;
  longlong local_160;
  undefined8 local_158;
  undefined8 local_150;
  longlong local_148;
  longlong local_140;
  int local_138;
  undefined8 local_130;
  undefined8 local_128;
  undefined4 local_120;
  undefined8 local_118;
  undefined2 *local_110;
  longlong local_108;
  longlong local_100;
  longlong local_f8 [2];
  undefined *local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined8 auStack_d0 [3];
  int aiStack_b8 [10];
  int aiStack_90 [18];
  int local_48;
  ulonglong local_38;
  
  local_f8[1] = 0xfffffffffffffffe;
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_1c8;
  local_e8 = &DAT_7ff67417a430;
  uVar7 = 0;
  local_e0 = 0;
  local_d8 = 0;
  FUN_7ff674096fd0(local_f8 + 2,"hqqsqqCihi;",0);
  local_e8 = &DAT_7ff67419e9b0;
  aiStack_b8[3] = -1;
  local_48 = -1;
  local_110 = (undefined2 *)0x0;
  local_118 = 0;
  local_108 = 0;
  local_100 = 0;
  lVar3 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
  local_110 = (undefined2 *)(lVar3 + 0x20);
  *local_110 = 2;
  lVar4 = param_1 + 0x58;
  local_188 = *(longlong *)(param_1 + 0xb8);
  local_190 = *(undefined8 *)(param_1 + 0xa0);
  local_1a0 = *(wchar_t **)(param_1 + 0x50);
  local_1a8 = *(wchar_t **)(param_1 + 0x48);
  local_198 = lVar4;
  local_108 = lVar3;
  local_100 = lVar3;
  sVar2 = FUN_7ff6741323c0(&local_118,local_f8 + 2,6,0x96);
  if (sVar2 == 0) {
    local_180 = *(longlong *)(param_1 + 0x38);
    if (local_180 == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = *(undefined4 *)(local_180 + 0x20);
    }
    local_140 = CONCAT44(local_140._4_4_,*(undefined4 *)(param_1 + 0xb0));
    local_148 = *(undefined8 *)(param_1 + 0xa0);
    local_150 = CONCAT44(local_150._4_4_,(int)*(char *)(param_1 + 0x9b));
    local_168 = *(undefined8 *)(param_1 + 0x50);
    local_170 = *(undefined8 *)(param_1 + 0x48);
    local_178 = CONCAT44(local_178._4_4_,uVar5);
    local_188 = *(undefined8 *)(param_1 + 0x30);
    local_190 = CONCAT44(local_190._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_198 = *(undefined8 *)(param_1 + 0x20);
    local_1a0 = L"ContractGuildCraftSync::sendOk";
    local_1a8 = L"cache callback";
    local_160 = lVar4;
    local_158._0_4_ = (int)*(char *)(param_1 + 0x9a);
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x131,
                     L"== CRASH == [%s], %s; failed to compose contract guild craft ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, craftId:0x%I64X, bankPaymentCount:%d"
                    );
    local_188 = *(longlong *)(param_1 + 0x38);
    if (local_188 != 0) {
      uVar7 = *(undefined4 *)(local_188 + 0x20);
    }
    local_148 = CONCAT44(local_148._4_4_,*(undefined4 *)(param_1 + 0xb0));
    local_150 = *(undefined8 *)(param_1 + 0xa0);
    local_158 = CONCAT44(local_158._4_4_,(int)*(char *)(param_1 + 0x9b));
    local_160 = CONCAT44(local_160._4_4_,(int)*(char *)(param_1 + 0x9a));
    local_170 = *(undefined8 *)(param_1 + 0x50);
    local_178 = *(undefined8 *)(param_1 + 0x48);
    local_180 = CONCAT44(local_180._4_4_,uVar7);
    local_190 = *(undefined8 *)(param_1 + 0x30);
    local_198 = CONCAT44(local_198._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_1a0 = *(wchar_t **)(param_1 + 0x20);
    local_1a8 = L"ContractGuildCraftSync::sendOk";
    local_168 = lVar4;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x131,
                     L"== CRASH == [%s], %s; failed to compose contract guild craft ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, craftId:0x%I64X, bankPaymentCount:%d"
                     ,L"cache callback");
  }
  else {
    FUN_7ff67413a200(local_f8 + 2,&local_118);
    iVar6 = 0;
    if (0 < *(int *)(param_1 + 0xb0)) {
      lVar4 = 0;
      do {
        lVar1 = *(longlong *)(param_1 + 0xa8);
        local_1a0 = (wchar_t *)CONCAT44(local_1a0._4_4_,*(undefined4 *)(lVar4 + 8 + lVar1));
        local_1a8 = (wchar_t *)CONCAT44(local_1a8._4_4_,(int)*(short *)(lVar4 + 4 + lVar1));
        sVar2 = FUN_7ff6741323c0(&local_118,local_f8 + 2,3,*(undefined4 *)(lVar4 + lVar1));
        if (sVar2 == 0) {
          local_160 = *(longlong *)(param_1 + 0x38);
          if (local_160 == 0) {
            uVar5 = 0;
          }
          else {
            uVar5 = *(undefined4 *)(local_160 + 0x20);
          }
          local_138 = (int)*(char *)(param_1 + 0x9a);
          local_120 = *(undefined4 *)(param_1 + 0xb0);
          local_128 = *(undefined8 *)(param_1 + 0xa0);
          local_130 = CONCAT44(local_130._4_4_,(int)*(char *)(param_1 + 0x9b));
          local_140 = param_1 + 0x58;
          local_148 = *(undefined8 *)(param_1 + 0x50);
          local_150 = *(undefined8 *)(param_1 + 0x48);
          local_158 = CONCAT44(local_158._4_4_,uVar5);
          local_168 = *(undefined8 *)(param_1 + 0x30);
          local_170 = CONCAT44(local_170._4_4_,*(undefined4 *)(param_1 + 0x28));
          local_178 = *(undefined8 *)(param_1 + 0x20);
          local_180 = CONCAT44(local_180._4_4_,*(undefined4 *)(lVar4 + 8 + lVar1));
          local_1a0 = L"ContractGuildCraftSync::sendOk";
          local_1a8 = L"cache callback";
          local_188._0_4_ = (int)*(short *)(lVar4 + 4 + lVar1);
          local_190._0_4_ = *(undefined4 *)(lVar4 + lVar1);
          local_198._0_4_ = iVar6;
          FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x13a,
                           L"== CRASH == [%s], %s; failed to compose contract guild craft ok payment list packet, index:%d, itemDataId:%u, itemLevel:%d, itemAmount:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, craftId:0x%I64X, bankPaymentCount:%d"
                          );
          local_168 = *(longlong *)(param_1 + 0x38);
          if (local_168 != 0) {
            uVar7 = *(undefined4 *)(local_168 + 0x20);
          }
          local_138 = (int)*(char *)(param_1 + 0x9b);
          local_128 = CONCAT44(local_128._4_4_,*(undefined4 *)(param_1 + 0xb0));
          local_130 = *(undefined8 *)(param_1 + 0xa0);
          local_140 = CONCAT44(local_140._4_4_,(int)*(char *)(param_1 + 0x9a));
          local_148 = param_1 + 0x58;
          local_150 = *(undefined8 *)(param_1 + 0x50);
          local_158 = *(undefined8 *)(param_1 + 0x48);
          local_160 = CONCAT44(local_160._4_4_,uVar7);
          local_170 = *(undefined8 *)(param_1 + 0x30);
          local_178 = CONCAT44(local_178._4_4_,*(undefined4 *)(param_1 + 0x28));
          local_180 = *(undefined8 *)(param_1 + 0x20);
          local_188 = CONCAT44(local_188._4_4_,*(undefined4 *)(lVar4 + 8 + lVar1));
          local_190 = CONCAT44(local_190._4_4_,(int)*(short *)(lVar4 + 4 + lVar1));
          local_198 = CONCAT44(local_198._4_4_,*(undefined4 *)(lVar4 + lVar1));
          local_1a0 = (wchar_t *)CONCAT44(local_1a0._4_4_,iVar6);
          local_1a8 = L"ContractGuildCraftSync::sendOk";
          FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x13a,
                           L"== CRASH == [%s], %s; failed to compose contract guild craft ok payment list packet, index:%d, itemDataId:%u, itemLevel:%d, itemAmount:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, craftId:0x%I64X, bankPaymentCount:%d"
                           ,L"cache callback");
          goto LAB_7ff674116a89;
        }
        if (local_48 < 0) {
          local_d8 = CONCAT44(aiStack_b8[aiStack_b8[3]] + 1,(undefined4)local_d8);
        }
        else {
          aiStack_90[(longlong)local_48 * 8] = aiStack_b8[aiStack_b8[3]] + 1;
        }
        *(short *)auStack_d0[aiStack_b8[3]] = *(short *)auStack_d0[aiStack_b8[3]] + 1;
        iVar6 = iVar6 + 1;
        lVar4 = lVar4 + 0xc;
      } while (iVar6 < *(int *)(param_1 + 0xb0));
    }
    FUN_7ff67413a4d0(local_f8 + 2);
    lVar4 = *(longlong *)(param_1 + 0x18);
    if (lVar4 != 0) {
      FUN_7ff674143c80(lVar3,*(undefined8 *)(lVar4 + 0x108),*(undefined8 *)(lVar4 + 0x120));
      local_f8[0] = lVar3;
      (*(code *)0x7ffddd12d780)(lVar4 + 0x18);
      FUN_7ff6741349a0(lVar4,local_f8);
      (*(code *)0x7ffddd12d880)(lVar4 + 0x18);
    }
  }
LAB_7ff674116a89:
  FUN_7ff674132010(&local_118);
  return;
}



// ===== sub_96AC0  ContractGuildCraftSync__sendFail  size=1003 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void ContractGuildCraftSync__sendFail(longlong param_1,short param_2)

{
  wchar_t *pwVar1;
  char cVar2;
  short sVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined1 auStack_1c8 [32];
  wchar_t *local_1a8;
  wchar_t *local_1a0;
  undefined8 local_198;
  undefined8 local_190;
  longlong local_188;
  longlong local_180;
  undefined8 local_178;
  undefined8 local_170;
  wchar_t *local_168;
  wchar_t *local_160;
  int local_158;
  undefined8 local_150;
  undefined8 local_148;
  undefined4 local_140;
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
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_1c8;
  uVar4 = 0;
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
  local_f8 = 0x97;
  FUN_7ff674096fd0(&local_e0,"hiqqsECQqqcbQ;",2);
  local_120 = &local_100;
  FUN_7ff674132240(&local_120,&local_e0);
  pwVar1 = (wchar_t *)(param_1 + 0x58);
  local_1a0 = (wchar_t *)CONCAT44(local_1a0._4_4_,(int)param_2);
  local_1a8 = pwVar1;
  sVar3 = FUN_7ff674097190(local_128,4,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x50));
  if (sVar3 == 0) {
    local_180 = *(longlong *)(param_1 + 0x38);
    if (local_180 == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = *(undefined4 *)(local_180 + 0x20);
    }
    local_158 = (int)*(char *)(param_1 + 0x9a);
    local_140 = *(undefined4 *)(param_1 + 0xb0);
    local_148 = *(undefined8 *)(param_1 + 0xa0);
    local_150 = CONCAT44(local_150._4_4_,(int)*(char *)(param_1 + 0x9b));
    local_168 = *(wchar_t **)(param_1 + 0x50);
    local_170 = *(undefined8 *)(param_1 + 0x48);
    local_178 = CONCAT44(local_178._4_4_,uVar5);
    local_188 = *(undefined8 *)(param_1 + 0x30);
    local_190 = CONCAT44(local_190._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_198 = *(undefined8 *)(param_1 + 0x20);
    local_1a0 = L"ContractGuildCraftSync::sendFail";
    local_1a8 = L"cache callback";
    local_160 = pwVar1;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x14a,
                     L"== CRASH == [%s], %s; failed to compose contract guild craft fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, craftId:0x%I64X, bankPaymentCount:%d"
                    );
    local_188 = *(longlong *)(param_1 + 0x38);
    if (local_188 != 0) {
      uVar4 = *(undefined4 *)(local_188 + 0x20);
    }
    local_158 = (int)*(char *)(param_1 + 0x9b);
    local_148 = CONCAT44(local_148._4_4_,*(undefined4 *)(param_1 + 0xb0));
    local_150 = *(undefined8 *)(param_1 + 0xa0);
    local_160 = (wchar_t *)CONCAT44(local_160._4_4_,(int)*(char *)(param_1 + 0x9a));
    local_170 = *(undefined8 *)(param_1 + 0x50);
    local_178 = *(undefined8 *)(param_1 + 0x48);
    local_180 = CONCAT44(local_180._4_4_,uVar4);
    local_190 = *(undefined8 *)(param_1 + 0x30);
    local_198 = CONCAT44(local_198._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_1a0 = *(wchar_t **)(param_1 + 0x20);
    local_1a8 = L"ContractGuildCraftSync::sendFail";
    local_168 = pwVar1;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x14a,
                     L"== CRASH == [%s], %s; failed to compose contract guild craft fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, craftId:0x%I64X, bankPaymentCount:%d"
                     ,L"cache callback");
  }
  else if ((*(longlong *)(param_1 + 0x38) == 0) ||
          (cVar2 = FUN_7ff67410d340(*(longlong *)(param_1 + 0x38),local_128), cVar2 == '\0')) {
    local_180 = *(longlong *)(param_1 + 0x38);
    if (local_180 == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = *(undefined4 *)(local_180 + 0x20);
    }
    local_158 = (int)*(char *)(param_1 + 0x9a);
    local_140 = *(undefined4 *)(param_1 + 0xb0);
    local_148 = *(undefined8 *)(param_1 + 0xa0);
    local_150 = CONCAT44(local_150._4_4_,(int)*(char *)(param_1 + 0x9b));
    local_168 = *(wchar_t **)(param_1 + 0x50);
    local_170 = *(undefined8 *)(param_1 + 0x48);
    local_178 = CONCAT44(local_178._4_4_,uVar5);
    local_188 = *(undefined8 *)(param_1 + 0x30);
    local_190 = CONCAT44(local_190._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_198 = *(undefined8 *)(param_1 + 0x20);
    local_1a0 = L"ContractGuildCraftSync::sendFail";
    local_1a8 = L"cache callback";
    local_160 = pwVar1;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x14e,
                     L"== CRASH == [%s], %s; failed to compose contract guild craft fail sycn result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, craftId:0x%I64X, bankPaymentCount:%d"
                    );
    local_188 = *(longlong *)(param_1 + 0x38);
    if (local_188 != 0) {
      uVar4 = *(undefined4 *)(local_188 + 0x20);
    }
    local_158 = (int)*(char *)(param_1 + 0x9b);
    local_148 = CONCAT44(local_148._4_4_,*(undefined4 *)(param_1 + 0xb0));
    local_150 = *(undefined8 *)(param_1 + 0xa0);
    local_160 = (wchar_t *)CONCAT44(local_160._4_4_,(int)*(char *)(param_1 + 0x9a));
    local_170 = *(undefined8 *)(param_1 + 0x50);
    local_178 = *(undefined8 *)(param_1 + 0x48);
    local_180 = CONCAT44(local_180._4_4_,uVar4);
    local_190 = *(undefined8 *)(param_1 + 0x30);
    local_198 = CONCAT44(local_198._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_1a0 = *(wchar_t **)(param_1 + 0x20);
    local_1a8 = L"ContractGuildCraftSync::sendFail";
    local_168 = pwVar1;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x14e,
                     L"== CRASH == [%s], %s; failed to compose contract guild craft fail sycn result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, pcName:%s, craftScale:%d, contractType:%d, craftId:0x%I64X, bankPaymentCount:%d"
                     ,L"cache callback");
  }
  else {
    if (local_120 != (undefined **)0x0) {
      (**(code **)(*local_120 + 8))(local_120,local_118);
    }
    FUN_7ff67410e2e0(param_1,&local_120);
  }
  FUN_7ff674132010(&local_120);
  return;
}



// ===== sub_96EE0  DonateGuildCraftNormalMaterialSync__HandlePropertyTransactionSyncSuccess  size=251 =====

void DonateGuildCraftNormalMaterialSync__HandlePropertyTransactionSyncSuccess(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 local_res8 [2];
  
  uVar3 = 0;
  local_res8[0] = 0;
  cVar2 = CacheDB__FinishToDonateGuildCraftNormalMaterial
                    (local_res8,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x58));
  if (cVar2 != '\0') {
    DonateGuildCraftNormalMaterialSync__sendOk(param_1);
    return;
  }
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (lVar1 != 0) {
    uVar3 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x179,
                   L"[%s], %s; failed to finish to donate guild craft normal material, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                   ,L"cache callback",
                   L"DonateGuildCraftNormalMaterialSync::HandlePropertyTransactionSyncSuccess",
                   local_res8[0],*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                   *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),param_1 + 0x60);
  DonateGuildCraftNormalMaterialSync__sendFail(param_1,0x5e);
  return;
}



// ===== sub_96FE0  DonateGuildCraftNormalMaterialSync__HandlePropertyTransactionSyncFailure  size=381 =====

void DonateGuildCraftNormalMaterialSync__HandlePropertyTransactionSyncFailure
               (longlong param_1,char param_2)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined4 local_res10 [6];
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffd0;
  undefined4 uVar9;
  
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffd0 >> 0x20);
  if (param_2 != '\0') {
    uVar3 = 0;
    local_res10[0] = 0;
    cVar2 = CacheDB__CancelToDonateGuildCraftNormalMaterial
                      (local_res10,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                       *(undefined8 *)(param_1 + 0x58));
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (cVar2 != '\0') {
      if (lVar1 != 0) {
        uVar3 = *(undefined4 *)(lVar1 + 0x20);
      }
      FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x18c,
                       L"[%s], %s; succeeded to cancel to donate guild craft normal material, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                       ,L"cache callback",
                       L"DonateGuildCraftNormalMaterialSync::HandlePropertyTransactionSyncFailure",
                       *(undefined8 *)(param_1 + 0x20),
                       CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x28)),
                       *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar8,uVar3),
                       *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50),
                       *(undefined8 *)(param_1 + 0x58),param_1 + 0x60);
      uVar4 = 0x60;
      goto LAB_7ff6741170b2;
    }
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x188,
                     L"[%s], %s; failed to cancel to donate guild craft normal material, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                     ,L"cache callback",
                     L"DonateGuildCraftNormalMaterialSync::HandlePropertyTransactionSyncFailure",
                     CONCAT44(uVar5,local_res10[0]),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar7,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30)
                     ,lVar1,CONCAT44(uVar9,uVar3),*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),param_1 + 0x60)
    ;
  }
  uVar4 = 0x5f;
LAB_7ff6741170b2:
  DonateGuildCraftNormalMaterialSync__sendFail(param_1,uVar4);
  return;
}



// ===== sub_97160  DonateGuildCraftNormalMaterialSync__sendOk  size=574 =====

void DonateGuildCraftNormalMaterialSync__sendOk(longlong param_1)

{
  longlong lVar1;
  longlong lVar2;
  short sVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar6;
  undefined *local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  undefined2 *local_20;
  longlong local_18;
  longlong local_10;
  
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar5 = 0;
  local_20 = (undefined2 *)0x0;
  local_28 = 0;
  local_18 = 0;
  local_10 = 0;
  local_40 = &DAT_7ff67417a430;
  local_38 = 0;
  local_30 = 0;
  FUN_7ff674096fd0(&local_40,"hqqqqs",0);
  local_40 = &DAT_7ff67417a430;
  local_18 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
  local_20 = (undefined2 *)(local_18 + 0x20);
  *local_20 = 2;
  lVar1 = param_1 + 0x60;
  local_10 = local_18;
  sVar3 = FUN_7ff6741323c0(&local_28,&local_40,6,0x9c,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),
                           *(undefined8 *)(param_1 + 0x20),lVar1);
  if (sVar3 == 0) {
    lVar2 = *(longlong *)(param_1 + 0x38);
    if (lVar2 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(lVar2 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x19e,
                     L"== CRASH == [%s], %s; failed to compose donate guild craft normal material ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                     ,L"cache callback",L"DonateGuildCraftNormalMaterialSync::sendOk",
                     *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),lVar2,CONCAT44(uVar6,uVar4),
                     *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50),
                     *(undefined8 *)(param_1 + 0x58),lVar1);
    lVar2 = *(longlong *)(param_1 + 0x38);
    if (lVar2 != 0) {
      uVar5 = *(undefined4 *)(lVar2 + 0x20);
    }
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x19e,
                     L"== CRASH == [%s], %s; failed to compose donate guild craft normal material ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                     ,L"cache callback",L"DonateGuildCraftNormalMaterialSync::sendOk",
                     *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),lVar2,uVar5,*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),lVar1);
  }
  else if (*(longlong *)(param_1 + 0x18) != 0) {
    FUN_7ff674134550(*(longlong *)(param_1 + 0x18),&local_28);
  }
  FUN_7ff674132010(&local_28);
  return;
}



// ===== sub_973A0  DonateGuildCraftNormalMaterialSync__sendFail  size=853 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void DonateGuildCraftNormalMaterialSync__sendFail(longlong param_1,short param_2)

{
  longlong lVar1;
  longlong lVar2;
  char cVar3;
  short sVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined1 auStack_1b8 [32];
  wchar_t *local_198;
  wchar_t *local_190;
  longlong local_188;
  undefined8 local_180;
  longlong local_178;
  longlong local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 local_158;
  longlong local_150;
  longlong local_148;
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
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_1b8;
  uVar6 = 0;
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
  local_f8 = 0x9d;
  FUN_7ff674096fd0(&local_e0,"hiqqqqsECQqqcbQ;",2);
  local_120 = &local_100;
  FUN_7ff674132240(&local_120,&local_e0);
  lVar1 = param_1 + 0x60;
  local_180 = CONCAT44(local_180._4_4_,(int)param_2);
  local_190 = *(wchar_t **)(param_1 + 0x20);
  local_198 = *(wchar_t **)(param_1 + 0x58);
  local_188 = lVar1;
  sVar4 = FUN_7ff674097190(local_128,6,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x50));
  lVar2 = *(longlong *)(param_1 + 0x38);
  if (sVar4 == 0) {
    if (lVar2 == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = *(undefined4 *)(lVar2 + 0x20);
    }
    local_150 = *(undefined8 *)(param_1 + 0x58);
    local_158 = *(undefined8 *)(param_1 + 0x50);
    local_160 = *(undefined8 *)(param_1 + 0x48);
    local_168 = CONCAT44(local_168._4_4_,uVar5);
    local_178 = *(undefined8 *)(param_1 + 0x30);
    local_180 = CONCAT44(local_180._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_188 = *(undefined8 *)(param_1 + 0x20);
    local_190 = L"DonateGuildCraftNormalMaterialSync::sendFail";
    local_198 = L"cache callback";
    local_170 = lVar2;
    local_148 = lVar1;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x1ad,
                     L"== CRASH == [%s], %s; failed to compose donate guild craft normal material fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                    );
    local_178 = *(longlong *)(param_1 + 0x38);
    if (local_178 != 0) {
      uVar6 = *(undefined4 *)(local_178 + 0x20);
    }
    local_158 = *(undefined8 *)(param_1 + 0x58);
    local_160 = *(undefined8 *)(param_1 + 0x50);
    local_168 = *(undefined8 *)(param_1 + 0x48);
    local_170 = CONCAT44(local_170._4_4_,uVar6);
    local_180 = *(undefined8 *)(param_1 + 0x30);
    local_188 = CONCAT44(local_188._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_190 = *(wchar_t **)(param_1 + 0x20);
    local_198 = L"DonateGuildCraftNormalMaterialSync::sendFail";
    local_150 = lVar1;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x1ad,
                     L"== CRASH == [%s], %s; failed to compose donate guild craft normal material fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                     ,L"cache callback");
  }
  else if ((lVar2 == 0) || (cVar3 = FUN_7ff67410d340(lVar2,local_128), cVar3 == '\0')) {
    local_170 = *(longlong *)(param_1 + 0x38);
    if (local_170 == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = *(undefined4 *)(local_170 + 0x20);
    }
    local_150 = *(undefined8 *)(param_1 + 0x58);
    local_158 = *(undefined8 *)(param_1 + 0x50);
    local_160 = *(undefined8 *)(param_1 + 0x48);
    local_168 = CONCAT44(local_168._4_4_,uVar5);
    local_178 = *(undefined8 *)(param_1 + 0x30);
    local_180 = CONCAT44(local_180._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_188 = *(undefined8 *)(param_1 + 0x20);
    local_190 = L"DonateGuildCraftNormalMaterialSync::sendFail";
    local_198 = L"cache callback";
    local_148 = lVar1;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x1b1,
                     L"== CRASH == [%s], %s; failed to compose donate guild craft normal material fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                    );
    local_178 = *(longlong *)(param_1 + 0x38);
    if (local_178 != 0) {
      uVar6 = *(undefined4 *)(local_178 + 0x20);
    }
    local_158 = *(undefined8 *)(param_1 + 0x58);
    local_160 = *(undefined8 *)(param_1 + 0x50);
    local_168 = *(undefined8 *)(param_1 + 0x48);
    local_170 = CONCAT44(local_170._4_4_,uVar6);
    local_180 = *(undefined8 *)(param_1 + 0x30);
    local_188 = CONCAT44(local_188._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_190 = *(wchar_t **)(param_1 + 0x20);
    local_198 = L"DonateGuildCraftNormalMaterialSync::sendFail";
    local_150 = lVar1;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x1b1,
                     L"== CRASH == [%s], %s; failed to compose donate guild craft normal material fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                     ,L"cache callback");
  }
  else {
    if (local_120 != (undefined **)0x0) {
      (**(code **)(*local_120 + 8))(local_120,local_118);
    }
    FUN_7ff67410e2e0(param_1,&local_120);
  }
  FUN_7ff674132010(&local_120);
  return;
}



// ===== sub_97730  DonateGuildCraftBrandMaterialSync__HandlePropertyTransactionSyncSuccess  size=251 =====

void DonateGuildCraftBrandMaterialSync__HandlePropertyTransactionSyncSuccess(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 local_res8 [2];
  
  uVar3 = 0;
  local_res8[0] = 0;
  cVar2 = CacheDB__FinishToDonateGuildCraftBrandMaterial
                    (local_res8,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x58));
  if (cVar2 != '\0') {
    DonateGuildCraftBrandMaterialSync__sendOk(param_1);
    return;
  }
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (lVar1 != 0) {
    uVar3 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x1dc,
                   L"[%s], %s; failed to finish to donate guild craft brand material, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                   ,L"cache callback",
                   L"DonateGuildCraftBrandMaterialSync::HandlePropertyTransactionSyncSuccess",
                   local_res8[0],*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                   *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),param_1 + 0x60);
  DonateGuildCraftBrandMaterialSync__sendFail(param_1,0x5e);
  return;
}



// ===== sub_97830  DonateGuildCraftBrandMaterialSync__HandlePropertyTransactionSyncFailure  size=381 =====

void DonateGuildCraftBrandMaterialSync__HandlePropertyTransactionSyncFailure
               (longlong param_1,char param_2)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined4 local_res10 [6];
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffd0;
  undefined4 uVar9;
  
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffd0 >> 0x20);
  if (param_2 != '\0') {
    uVar3 = 0;
    local_res10[0] = 0;
    cVar2 = CacheDB__CancelToDonateGuildCraftBrandMaterial
                      (local_res10,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                       *(undefined8 *)(param_1 + 0x58));
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (cVar2 != '\0') {
      if (lVar1 != 0) {
        uVar3 = *(undefined4 *)(lVar1 + 0x20);
      }
      FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x1ef,
                       L"[%s], %s; succeeded to cancel to donate guild craft brand material, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                       ,L"cache callback",
                       L"DonateGuildCraftBrandMaterialSync::HandlePropertyTransactionSyncFailure",
                       *(undefined8 *)(param_1 + 0x20),
                       CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x28)),
                       *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar8,uVar3),
                       *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50),
                       *(undefined8 *)(param_1 + 0x58),param_1 + 0x60);
      uVar4 = 0x60;
      goto LAB_7ff674117902;
    }
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x1eb,
                     L"[%s], %s; failed to cancel to donate guild craft brand material, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                     ,L"cache callback",
                     L"DonateGuildCraftBrandMaterialSync::HandlePropertyTransactionSyncFailure",
                     CONCAT44(uVar5,local_res10[0]),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar7,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30)
                     ,lVar1,CONCAT44(uVar9,uVar3),*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),param_1 + 0x60)
    ;
  }
  uVar4 = 0x5f;
LAB_7ff674117902:
  DonateGuildCraftBrandMaterialSync__sendFail(param_1,uVar4);
  return;
}



// ===== sub_979B0  DonateGuildCraftBrandMaterialSync__sendOk  size=574 =====

void DonateGuildCraftBrandMaterialSync__sendOk(longlong param_1)

{
  longlong lVar1;
  longlong lVar2;
  short sVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar6;
  undefined *local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  undefined2 *local_20;
  longlong local_18;
  longlong local_10;
  
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar5 = 0;
  local_20 = (undefined2 *)0x0;
  local_28 = 0;
  local_18 = 0;
  local_10 = 0;
  local_40 = &DAT_7ff67417a430;
  local_38 = 0;
  local_30 = 0;
  FUN_7ff674096fd0(&local_40,"hqqqqs",0);
  local_40 = &DAT_7ff67417a430;
  local_18 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
  local_20 = (undefined2 *)(local_18 + 0x20);
  *local_20 = 2;
  lVar1 = param_1 + 0x60;
  local_10 = local_18;
  sVar3 = FUN_7ff6741323c0(&local_28,&local_40,6,0x9f,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),
                           *(undefined8 *)(param_1 + 0x20),lVar1);
  if (sVar3 == 0) {
    lVar2 = *(longlong *)(param_1 + 0x38);
    if (lVar2 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(lVar2 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x201,
                     L"== CRASH == [%s], %s; failed to compose donate guild craft brand material ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                     ,L"cache callback",L"DonateGuildCraftBrandMaterialSync::sendOk",
                     *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),lVar2,CONCAT44(uVar6,uVar4),
                     *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50),
                     *(undefined8 *)(param_1 + 0x58),lVar1);
    lVar2 = *(longlong *)(param_1 + 0x38);
    if (lVar2 != 0) {
      uVar5 = *(undefined4 *)(lVar2 + 0x20);
    }
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x201,
                     L"== CRASH == [%s], %s; failed to compose donate guild craft brand material ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                     ,L"cache callback",L"DonateGuildCraftBrandMaterialSync::sendOk",
                     *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),lVar2,uVar5,*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),lVar1);
  }
  else if (*(longlong *)(param_1 + 0x18) != 0) {
    FUN_7ff674134550(*(longlong *)(param_1 + 0x18),&local_28);
  }
  FUN_7ff674132010(&local_28);
  return;
}



// ===== sub_97BF0  DonateGuildCraftBrandMaterialSync__sendFail  size=853 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void DonateGuildCraftBrandMaterialSync__sendFail(longlong param_1,short param_2)

{
  longlong lVar1;
  longlong lVar2;
  char cVar3;
  short sVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined1 auStack_1b8 [32];
  wchar_t *local_198;
  wchar_t *local_190;
  longlong local_188;
  undefined8 local_180;
  longlong local_178;
  longlong local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 local_158;
  longlong local_150;
  longlong local_148;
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
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_1b8;
  uVar6 = 0;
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
  local_f8 = 0xa0;
  FUN_7ff674096fd0(&local_e0,"hiqqqqsECQqqcbQ;",2);
  local_120 = &local_100;
  FUN_7ff674132240(&local_120,&local_e0);
  lVar1 = param_1 + 0x60;
  local_180 = CONCAT44(local_180._4_4_,(int)param_2);
  local_190 = *(wchar_t **)(param_1 + 0x20);
  local_198 = *(wchar_t **)(param_1 + 0x58);
  local_188 = lVar1;
  sVar4 = FUN_7ff674097190(local_128,6,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x50));
  lVar2 = *(longlong *)(param_1 + 0x38);
  if (sVar4 == 0) {
    if (lVar2 == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = *(undefined4 *)(lVar2 + 0x20);
    }
    local_150 = *(undefined8 *)(param_1 + 0x58);
    local_158 = *(undefined8 *)(param_1 + 0x50);
    local_160 = *(undefined8 *)(param_1 + 0x48);
    local_168 = CONCAT44(local_168._4_4_,uVar5);
    local_178 = *(undefined8 *)(param_1 + 0x30);
    local_180 = CONCAT44(local_180._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_188 = *(undefined8 *)(param_1 + 0x20);
    local_190 = L"DonateGuildCraftBrandMaterialSync::sendFail";
    local_198 = L"cache callback";
    local_170 = lVar2;
    local_148 = lVar1;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x210,
                     L"== CRASH == [%s], %s; failed to compose donate guild craft brand material fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                    );
    local_178 = *(longlong *)(param_1 + 0x38);
    if (local_178 != 0) {
      uVar6 = *(undefined4 *)(local_178 + 0x20);
    }
    local_158 = *(undefined8 *)(param_1 + 0x58);
    local_160 = *(undefined8 *)(param_1 + 0x50);
    local_168 = *(undefined8 *)(param_1 + 0x48);
    local_170 = CONCAT44(local_170._4_4_,uVar6);
    local_180 = *(undefined8 *)(param_1 + 0x30);
    local_188 = CONCAT44(local_188._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_190 = *(wchar_t **)(param_1 + 0x20);
    local_198 = L"DonateGuildCraftBrandMaterialSync::sendFail";
    local_150 = lVar1;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x210,
                     L"== CRASH == [%s], %s; failed to compose donate guild craft brand material fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                     ,L"cache callback");
  }
  else if ((lVar2 == 0) || (cVar3 = FUN_7ff67410d340(lVar2,local_128), cVar3 == '\0')) {
    local_170 = *(longlong *)(param_1 + 0x38);
    if (local_170 == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = *(undefined4 *)(local_170 + 0x20);
    }
    local_150 = *(undefined8 *)(param_1 + 0x58);
    local_158 = *(undefined8 *)(param_1 + 0x50);
    local_160 = *(undefined8 *)(param_1 + 0x48);
    local_168 = CONCAT44(local_168._4_4_,uVar5);
    local_178 = *(undefined8 *)(param_1 + 0x30);
    local_180 = CONCAT44(local_180._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_188 = *(undefined8 *)(param_1 + 0x20);
    local_190 = L"DonateGuildCraftBrandMaterialSync::sendFail";
    local_198 = L"cache callback";
    local_148 = lVar1;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x214,
                     L"== CRASH == [%s], %s; failed to compose donate guild craft brand material fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                    );
    local_178 = *(longlong *)(param_1 + 0x38);
    if (local_178 != 0) {
      uVar6 = *(undefined4 *)(local_178 + 0x20);
    }
    local_158 = *(undefined8 *)(param_1 + 0x58);
    local_160 = *(undefined8 *)(param_1 + 0x50);
    local_168 = *(undefined8 *)(param_1 + 0x48);
    local_170 = CONCAT44(local_170._4_4_,uVar6);
    local_180 = *(undefined8 *)(param_1 + 0x30);
    local_188 = CONCAT44(local_188._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_190 = *(wchar_t **)(param_1 + 0x20);
    local_198 = L"DonateGuildCraftBrandMaterialSync::sendFail";
    local_150 = lVar1;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x214,
                     L"== CRASH == [%s], %s; failed to compose donate guild craft brand material fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s"
                     ,L"cache callback");
  }
  else {
    if (local_120 != (undefined **)0x0) {
      (**(code **)(*local_120 + 8))(local_120,local_118);
    }
    FUN_7ff67410e2e0(param_1,&local_120);
  }
  FUN_7ff674132010(&local_120);
  return;
}



// ===== sub_97F80  TakeGuildCraftSync__HandlePropertyTransactionSyncSuccess  size=264 =====

void TakeGuildCraftSync__HandlePropertyTransactionSyncSuccess(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 local_res8 [2];
  
  uVar3 = 0;
  local_res8[0] = 0;
  cVar2 = CacheDB__FinishToTakeGuildCraft
                    (local_res8,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x58));
  if (cVar2 != '\0') {
    TakeGuildCraftSync__sendOk(param_1);
    return;
  }
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (lVar1 != 0) {
    uVar3 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x241,
                   L"[%s], %s; failed to finish to take guild craft, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s, takeItemAmount:%d"
                   ,L"cache callback",L"TakeGuildCraftSync::HandlePropertyTransactionSyncSuccess",
                   local_res8[0],*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                   *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),param_1 + 0x60,
                   *(undefined4 *)(param_1 + 0xa4));
  TakeGuildCraftSync__sendFail(param_1,0x5e);
  return;
}



// ===== sub_98090  TakeGuildCraftSync__HandlePropertyTransactionSyncFailure  size=404 =====

void TakeGuildCraftSync__HandlePropertyTransactionSyncFailure(longlong param_1,char param_2)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined4 local_res10 [6];
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffa0;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffc0;
  undefined4 uVar9;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar10;
  
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffa0 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffc0 >> 0x20);
  if (param_2 != '\0') {
    uVar3 = 0;
    local_res10[0] = 0;
    cVar2 = CacheDB__CancelToTakeGuildCraft
                      (local_res10,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                       *(undefined8 *)(param_1 + 0x58));
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (cVar2 != '\0') {
      if (lVar1 != 0) {
        uVar3 = *(undefined4 *)(lVar1 + 0x20);
      }
      FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x254,
                       L"[%s], %s; succeeded to cancel to take guild craft, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s, takeItemAmount:%d"
                       ,L"cache callback",
                       L"TakeGuildCraftSync::HandlePropertyTransactionSyncFailure",
                       *(undefined8 *)(param_1 + 0x20),
                       CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x28)),
                       *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar8,uVar3),
                       *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50),
                       *(undefined8 *)(param_1 + 0x58),param_1 + 0x60,
                       CONCAT44(uVar10,*(undefined4 *)(param_1 + 0xa4)));
      uVar4 = 0x60;
      goto LAB_7ff67411816f;
    }
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x250,
                     L"[%s], %s; failed to cancel to take guild craft, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s, takeItemAmount:%d"
                     ,L"cache callback",L"TakeGuildCraftSync::HandlePropertyTransactionSyncFailure",
                     CONCAT44(uVar5,local_res10[0]),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar7,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30)
                     ,lVar1,CONCAT44(uVar9,uVar3),*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),param_1 + 0x60,
                     *(undefined4 *)(param_1 + 0xa4));
  }
  uVar4 = 0x5f;
LAB_7ff67411816f:
  TakeGuildCraftSync__sendFail(param_1,uVar4);
  return;
}



// ===== sub_98230  TakeGuildCraftSync__sendOk  size=1072 =====

void TakeGuildCraftSync__sendOk(longlong param_1)

{
  short sVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  wchar_t *pwVar4;
  longlong lVar5;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffff90;
  undefined4 uVar8;
  longlong lVar7;
  undefined8 uVar9;
  undefined *local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  undefined8 local_20;
  undefined8 local_18;
  undefined8 local_10;
  
  uVar2 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  uVar9 = 0xfffffffffffffffe;
  lVar5 = *(longlong *)(param_1 + 0x38);
  if ((lVar5 == 0) || (*(int *)(lVar5 + 0x20) != 1)) {
    uVar2 = 0;
    if (lVar5 == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = *(undefined4 *)(lVar5 + 0x20);
    }
    lVar7 = param_1 + 0x60;
    uVar9 = *(undefined8 *)(param_1 + 0x20);
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x262,
                     L"== CRASH == [%s], %s; invalid parameter, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s, takeItemAmount:%d"
                     ,L"cache callback",L"TakeGuildCraftSync::sendOk",uVar9,
                     *(undefined4 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x30),lVar5,uVar3,
                     *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50),
                     *(undefined8 *)(param_1 + 0x58),lVar7,*(undefined4 *)(param_1 + 0xa4),
                     0xfffffffffffffffe);
    uVar3 = (undefined4)((ulonglong)uVar9 >> 0x20);
    uVar6 = (undefined4)((ulonglong)lVar5 >> 0x20);
    uVar8 = (undefined4)((ulonglong)lVar7 >> 0x20);
    lVar5 = *(longlong *)(param_1 + 0x38);
    if (lVar5 != 0) {
      uVar2 = *(undefined4 *)(lVar5 + 0x20);
    }
    pwVar4 = 
    L"== CRASH == [%s], %s; invalid parameter, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s, takeItemAmount:%d"
    ;
    uVar9 = 0x262;
  }
  else {
    lVar7 = *(longlong *)(lVar5 + 0x18);
    if (lVar7 != 0) {
      uVar3 = 0;
      local_20 = 0;
      local_28 = 0;
      local_18 = 0;
      local_10 = 0;
      local_40 = &DAT_7ff67417a430;
      local_38 = 0;
      local_30 = 0;
      FUN_7ff674096fd0(&local_40,"hqqqqsqqi",0);
      local_40 = &DAT_7ff67417a430;
      FUN_7ff6741321a0(&local_28);
      lVar5 = param_1 + 0x60;
      sVar1 = FUN_7ff6741323c0(&local_28,&local_40,9,0xa8,*(undefined8 *)(param_1 + 0x48),
                               *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),
                               *(undefined8 *)(param_1 + 0x20),lVar5,*(undefined8 *)(lVar7 + 8),
                               *(undefined8 *)(lVar7 + 0x10),
                               CONCAT44(uVar2,*(undefined4 *)(param_1 + 0xa4)));
      if (sVar1 != 0) {
        if (*(longlong *)(param_1 + 0x18) != 0) {
          FUN_7ff674134550(*(longlong *)(param_1 + 0x18),&local_28);
        }
        FUN_7ff674132010(&local_28);
        return;
      }
      lVar7 = *(longlong *)(param_1 + 0x38);
      if (lVar7 == 0) {
        uVar2 = 0;
      }
      else {
        uVar2 = *(undefined4 *)(lVar7 + 0x20);
      }
      FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x271,
                       L"== CRASH == [%s], %s; failed to compose take guild craft ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s, takeItemAmount:%d"
                       ,L"cache callback",L"TakeGuildCraftSync::sendOk",
                       *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                       *(undefined8 *)(param_1 + 0x30),lVar7,uVar2,*(undefined8 *)(param_1 + 0x48),
                       *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),lVar5,
                       *(undefined4 *)(param_1 + 0xa4),uVar9);
      lVar7 = *(longlong *)(param_1 + 0x38);
      if (lVar7 != 0) {
        uVar3 = *(undefined4 *)(lVar7 + 0x20);
      }
      FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x271,
                       L"== CRASH == [%s], %s; failed to compose take guild craft ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s, takeItemAmount:%d"
                       ,L"cache callback",L"TakeGuildCraftSync::sendOk",
                       *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                       *(undefined8 *)(param_1 + 0x30),lVar7,uVar3,*(undefined8 *)(param_1 + 0x48),
                       *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),lVar5,
                       *(undefined4 *)(param_1 + 0xa4));
      FUN_7ff674132010(&local_28);
      return;
    }
    lVar7 = param_1 + 0x60;
    uVar9 = *(undefined8 *)(param_1 + 0x20);
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x268,
                     L"== CRASH == [%s], %s; sync result not found, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s, takeItemAmount:%d"
                     ,L"cache callback",L"TakeGuildCraftSync::sendOk",uVar9,
                     *(undefined4 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x30),lVar5,1,
                     *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50),
                     *(undefined8 *)(param_1 + 0x58),lVar7,*(undefined4 *)(param_1 + 0xa4),
                     0xfffffffffffffffe);
    uVar3 = (undefined4)((ulonglong)uVar9 >> 0x20);
    uVar6 = (undefined4)((ulonglong)lVar5 >> 0x20);
    uVar8 = (undefined4)((ulonglong)lVar7 >> 0x20);
    lVar5 = *(longlong *)(param_1 + 0x38);
    if (lVar5 == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = *(undefined4 *)(lVar5 + 0x20);
    }
    pwVar4 = 
    L"== CRASH == [%s], %s; sync result not found, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s, takeItemAmount:%d"
    ;
    uVar9 = 0x268;
  }
  FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",uVar9,pwVar4,L"cache callback",
                   L"TakeGuildCraftSync::sendOk",*(undefined8 *)(param_1 + 0x20),
                   CONCAT44(uVar3,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30),
                   lVar5,CONCAT44(uVar6,uVar2),*(undefined8 *)(param_1 + 0x48),
                   *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),param_1 + 0x60,
                   CONCAT44(uVar8,*(undefined4 *)(param_1 + 0xa4)));
  return;
}



// ===== sub_98660  TakeGuildCraftSync__sendFail  size=893 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void TakeGuildCraftSync__sendFail(longlong param_1,short param_2)

{
  longlong lVar1;
  longlong lVar2;
  char cVar3;
  short sVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined1 auStack_1b8 [32];
  wchar_t *local_198;
  wchar_t *local_190;
  longlong local_188;
  undefined8 local_180;
  longlong local_178;
  longlong local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 local_158;
  longlong local_150;
  longlong local_148;
  undefined4 local_140;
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
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_1b8;
  uVar6 = 0;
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
  local_f8 = 0xa9;
  FUN_7ff674096fd0(&local_e0,"hiqqqqsECQqqcbQ;",2);
  local_120 = &local_100;
  FUN_7ff674132240(&local_120,&local_e0);
  lVar1 = param_1 + 0x60;
  local_180 = CONCAT44(local_180._4_4_,(int)param_2);
  local_190 = *(wchar_t **)(param_1 + 0x20);
  local_198 = *(wchar_t **)(param_1 + 0x58);
  local_188 = lVar1;
  sVar4 = FUN_7ff674097190(local_128,6,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x50));
  lVar2 = *(longlong *)(param_1 + 0x38);
  if (sVar4 == 0) {
    if (lVar2 == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = *(undefined4 *)(lVar2 + 0x20);
    }
    local_140 = *(undefined4 *)(param_1 + 0xa4);
    local_150 = *(undefined8 *)(param_1 + 0x58);
    local_158 = *(undefined8 *)(param_1 + 0x50);
    local_160 = *(undefined8 *)(param_1 + 0x48);
    local_168 = CONCAT44(local_168._4_4_,uVar5);
    local_178 = *(undefined8 *)(param_1 + 0x30);
    local_180 = CONCAT44(local_180._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_188 = *(undefined8 *)(param_1 + 0x20);
    local_190 = L"TakeGuildCraftSync::sendFail";
    local_198 = L"cache callback";
    local_170 = lVar2;
    local_148 = lVar1;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x280,
                     L"== CRASH == [%s], %s; failed to compose take guild craft fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s, takeItemAmount:%d"
                    );
    local_178 = *(longlong *)(param_1 + 0x38);
    if (local_178 != 0) {
      uVar6 = *(undefined4 *)(local_178 + 0x20);
    }
    local_148 = CONCAT44(local_148._4_4_,*(undefined4 *)(param_1 + 0xa4));
    local_158 = *(undefined8 *)(param_1 + 0x58);
    local_160 = *(undefined8 *)(param_1 + 0x50);
    local_168 = *(undefined8 *)(param_1 + 0x48);
    local_170 = CONCAT44(local_170._4_4_,uVar6);
    local_180 = *(undefined8 *)(param_1 + 0x30);
    local_188 = CONCAT44(local_188._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_190 = *(wchar_t **)(param_1 + 0x20);
    local_198 = L"TakeGuildCraftSync::sendFail";
    local_150 = lVar1;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x280,
                     L"== CRASH == [%s], %s; failed to compose take guild craft fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s, takeItemAmount:%d"
                     ,L"cache callback");
  }
  else if ((lVar2 == 0) || (cVar3 = FUN_7ff67410d340(lVar2,local_128), cVar3 == '\0')) {
    local_170 = *(longlong *)(param_1 + 0x38);
    if (local_170 == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = *(undefined4 *)(local_170 + 0x20);
    }
    local_140 = *(undefined4 *)(param_1 + 0xa4);
    local_150 = *(undefined8 *)(param_1 + 0x58);
    local_158 = *(undefined8 *)(param_1 + 0x50);
    local_160 = *(undefined8 *)(param_1 + 0x48);
    local_168 = CONCAT44(local_168._4_4_,uVar5);
    local_178 = *(undefined8 *)(param_1 + 0x30);
    local_180 = CONCAT44(local_180._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_188 = *(undefined8 *)(param_1 + 0x20);
    local_190 = L"TakeGuildCraftSync::sendFail";
    local_198 = L"cache callback";
    local_148 = lVar1;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x284,
                     L"== CRASH == [%s], %s; failed to compose take guild craft fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s, takeItemAmount:%d"
                    );
    local_178 = *(longlong *)(param_1 + 0x38);
    if (local_178 != 0) {
      uVar6 = *(undefined4 *)(local_178 + 0x20);
    }
    local_148 = CONCAT44(local_148._4_4_,*(undefined4 *)(param_1 + 0xa4));
    local_158 = *(undefined8 *)(param_1 + 0x58);
    local_160 = *(undefined8 *)(param_1 + 0x50);
    local_168 = *(undefined8 *)(param_1 + 0x48);
    local_170 = CONCAT44(local_170._4_4_,uVar6);
    local_180 = *(undefined8 *)(param_1 + 0x30);
    local_188 = CONCAT44(local_188._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_190 = *(wchar_t **)(param_1 + 0x20);
    local_198 = L"TakeGuildCraftSync::sendFail";
    local_150 = lVar1;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x284,
                     L"== CRASH == [%s], %s; failed to compose take guild craft fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcName:%s, takeItemAmount:%d"
                     ,L"cache callback");
  }
  else {
    if (local_120 != (undefined **)0x0) {
      (**(code **)(*local_120 + 8))(local_120,local_118);
    }
    FUN_7ff67410e2e0(param_1,&local_120);
  }
  FUN_7ff674132010(&local_120);
  return;
}



// ===== sub_989E0  DonateGuildUniformMaterialSync__HandlePropertyTransactionSyncSuccess  size=365 =====

void DonateGuildUniformMaterialSync__HandlePropertyTransactionSyncSuccess(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 local_res8 [2];
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar4;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffd0;
  undefined4 uVar8;
  
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffd0 >> 0x20);
  uVar3 = 0;
  local_res8[0] = 0;
  cVar2 = CacheDB__FinishToDonateGuildUniformMaterial
                    (local_res8,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x58));
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (cVar2 == '\0') {
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x2a4,
                     L"[%s], %s; failed to finish to donate guild uniform material, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X"
                     ,L"cache callback",
                     L"DonateGuildUniformMaterialSync::HandlePropertyTransactionSyncSuccess",
                     CONCAT44(uVar4,local_res8[0]),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30)
                     ,lVar1,CONCAT44(uVar8,uVar3),*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58));
    DonateGuildUniformMaterialSync__sendFail(param_1,0x5e);
    return;
  }
  if (lVar1 != 0) {
    uVar3 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x2a8,
                   L"[%s], %s; succeeded to finish to donate guild uniform material, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X"
                   ,L"cache callback",
                   L"DonateGuildUniformMaterialSync::HandlePropertyTransactionSyncSuccess",
                   *(undefined8 *)(param_1 + 0x20),CONCAT44(uVar5,*(undefined4 *)(param_1 + 0x28)),
                   *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar7,uVar3),
                   *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50),
                   *(undefined8 *)(param_1 + 0x58));
  DonateGuildUniformMaterialSync__sendOk(param_1);
  return;
}



// ===== sub_98B50  DonateGuildUniformMaterialSync__HandlePropertyTransactionSyncFailure  size=363 =====

void DonateGuildUniformMaterialSync__HandlePropertyTransactionSyncFailure
               (longlong param_1,char param_2)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined4 local_res10 [6];
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffd0;
  undefined4 uVar9;
  
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffd0 >> 0x20);
  if (param_2 != '\0') {
    uVar3 = 0;
    local_res10[0] = 0;
    cVar2 = CacheDB__CancelToDonateGuildUniformMaterial
                      (local_res10,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                       *(undefined8 *)(param_1 + 0x58));
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (cVar2 != '\0') {
      if (lVar1 != 0) {
        uVar3 = *(undefined4 *)(lVar1 + 0x20);
      }
      FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x2b8,
                       L"[%s], %s; succeeded to cancel to donate guild uniform material, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X"
                       ,L"cache callback",
                       L"DonateGuildUniformMaterialSync::HandlePropertyTransactionSyncFailure",
                       *(undefined8 *)(param_1 + 0x20),
                       CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x28)),
                       *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar8,uVar3),
                       *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50),
                       *(undefined8 *)(param_1 + 0x58));
      uVar4 = 0x60;
      goto LAB_7ff674118c19;
    }
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x2b4,
                     L"[%s], %s; failed to cancel to donate guild uniform material, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X"
                     ,L"cache callback",
                     L"DonateGuildUniformMaterialSync::HandlePropertyTransactionSyncFailure",
                     CONCAT44(uVar5,local_res10[0]),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar7,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30)
                     ,lVar1,CONCAT44(uVar9,uVar3),*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58));
  }
  uVar4 = 0x5f;
LAB_7ff674118c19:
  DonateGuildUniformMaterialSync__sendFail(param_1,uVar4);
  return;
}



// ===== sub_98CC0  DonateGuildUniformMaterialSync__sendOk  size=540 =====

void DonateGuildUniformMaterialSync__sendOk(longlong param_1)

{
  longlong lVar1;
  short sVar2;
  undefined4 uVar3;
  undefined4 uVar5;
  undefined8 uVar4;
  undefined8 uVar6;
  undefined *local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  undefined2 *local_20;
  longlong local_18;
  longlong local_10;
  
  uVar6 = 0xfffffffffffffffe;
  uVar3 = 0;
  local_20 = (undefined2 *)0x0;
  local_28 = 0;
  local_18 = 0;
  local_10 = 0;
  local_40 = &DAT_7ff67417a430;
  local_38 = 0;
  local_30 = 0;
  FUN_7ff674096fd0(&local_40,"hqqqq",0);
  local_40 = &DAT_7ff67417a430;
  local_18 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
  local_20 = (undefined2 *)(local_18 + 0x20);
  *local_20 = 2;
  uVar4 = *(undefined8 *)(param_1 + 0x20);
  local_10 = local_18;
  sVar2 = FUN_7ff6741323c0(&local_28,&local_40,5,0xb1,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),uVar4);
  uVar5 = (undefined4)((ulonglong)uVar4 >> 0x20);
  if (sVar2 == 0) {
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x2ca,
                     L"[%s], %s; failed to compose donate guild uniform material success packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X"
                     ,L"cache callback",L"DonateGuildUniformMaterialSync::sendOk",
                     *(undefined8 *)(param_1 + 0x20),CONCAT44(uVar5,*(undefined4 *)(param_1 + 0x28))
                     ,*(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),uVar6);
  }
  else {
    if (*(longlong *)(param_1 + 0x18) != 0) {
      FUN_7ff674134550(*(longlong *)(param_1 + 0x18),&local_28);
    }
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(3,L"PropertyTransactionSyncCallback.cpp",0x2cf,
                     L"[%s], %s; sent donate guild uniform material success ack, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X"
                     ,L"cache callback",L"DonateGuildUniformMaterialSync::sendOk",
                     *(undefined8 *)(param_1 + 0x20),CONCAT44(uVar5,*(undefined4 *)(param_1 + 0x28))
                     ,*(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),uVar6);
  }
  FUN_7ff674132010(&local_28);
  return;
}



// ===== sub_98EE0  DonateGuildUniformMaterialSync__sendFail  size=717 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void DonateGuildUniformMaterialSync__sendFail(longlong param_1,short param_2)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  undefined1 auStack_198 [32];
  wchar_t *local_178;
  wchar_t *local_170;
  undefined8 local_168;
  undefined4 local_160;
  undefined8 local_158;
  longlong local_150;
  undefined4 local_148;
  undefined8 local_140;
  undefined8 local_138;
  undefined8 local_130;
  undefined8 local_128;
  undefined4 local_118 [2];
  undefined **local_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined *local_f0;
  undefined2 local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined *local_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined4 local_94;
  undefined4 local_30;
  ulonglong local_28;
  
  local_128 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_198;
  uVar3 = 0;
  local_108 = 0;
  local_110 = (undefined **)0x0;
  local_100 = 0;
  local_f8 = 0;
  local_f0 = &DAT_7ff6741df6a8;
  local_e0 = 0;
  local_d8 = 0;
  local_c8 = 0;
  local_c0 = 0;
  local_d0 = &DAT_7ff67419e9b0;
  local_94 = 0xffffffff;
  local_30 = 0xffffffff;
  local_118[0] = 0;
  local_e8 = 0xb2;
  FUN_7ff674096fd0(&local_d0,"hiqqqqECQqqcbQ;",2);
  local_110 = &local_f0;
  FUN_7ff674132240(&local_110,&local_d0);
  local_168 = CONCAT44(local_168._4_4_,(int)param_2);
  local_170 = *(wchar_t **)(param_1 + 0x20);
  local_178 = *(wchar_t **)(param_1 + 0x58);
  sVar2 = FUN_7ff674097190(local_118,5,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x50));
  local_150 = *(longlong *)(param_1 + 0x38);
  if (sVar2 == 0) {
    if (local_150 != 0) {
      uVar3 = *(undefined4 *)(local_150 + 0x20);
    }
    local_130 = *(undefined8 *)(param_1 + 0x58);
    local_138 = *(undefined8 *)(param_1 + 0x50);
    local_140 = *(undefined8 *)(param_1 + 0x48);
    local_158 = *(undefined8 *)(param_1 + 0x30);
    local_160 = *(undefined4 *)(param_1 + 0x28);
    local_168 = *(undefined8 *)(param_1 + 0x20);
    local_170 = L"DonateGuildUniformMaterialSync::sendFail";
    local_178 = L"cache callback";
    local_148 = uVar3;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x2dc,
                     L"[%s], %s; failed to compose donate guild uniform material failure packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X"
                    );
  }
  else if ((local_150 == 0) || (cVar1 = FUN_7ff67410d340(local_150,local_118), cVar1 == '\0')) {
    local_150 = *(longlong *)(param_1 + 0x38);
    if (local_150 != 0) {
      uVar3 = *(undefined4 *)(local_150 + 0x20);
    }
    local_130 = *(undefined8 *)(param_1 + 0x58);
    local_138 = *(undefined8 *)(param_1 + 0x50);
    local_140 = *(undefined8 *)(param_1 + 0x48);
    local_158 = *(undefined8 *)(param_1 + 0x30);
    local_160 = *(undefined4 *)(param_1 + 0x28);
    local_168 = *(undefined8 *)(param_1 + 0x20);
    local_170 = L"DonateGuildUniformMaterialSync::sendFail";
    local_178 = L"cache callback";
    local_148 = uVar3;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x2e1,
                     L"[%s], %s; failed to compose donate guild uniform material failure packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X"
                    );
  }
  else {
    if (local_110 != (undefined **)0x0) {
      (**(code **)(*local_110 + 8))(local_110,local_108);
    }
    FUN_7ff67410e2e0(param_1,&local_110);
    local_150 = *(longlong *)(param_1 + 0x38);
    if (local_150 != 0) {
      uVar3 = *(undefined4 *)(local_150 + 0x20);
    }
    local_130 = *(undefined8 *)(param_1 + 0x58);
    local_138 = *(undefined8 *)(param_1 + 0x50);
    local_140 = *(undefined8 *)(param_1 + 0x48);
    local_158 = *(undefined8 *)(param_1 + 0x30);
    local_160 = *(undefined4 *)(param_1 + 0x28);
    local_168 = *(undefined8 *)(param_1 + 0x20);
    local_170 = L"DonateGuildUniformMaterialSync::sendFail";
    local_178 = L"cache callback";
    local_148 = uVar3;
    FUN_7ff674131d20(3,L"PropertyTransactionSyncCallback.cpp",0x2e7,
                     L"[%s], %s; sent donate guild uniform material failure ack, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X"
                    );
  }
  FUN_7ff674132010(&local_110);
  return;
}



// ===== sub_991B0  IncreaseGuildUniformRegistrationQuotaSync__HandlePropertyTransactionSyncSuccess  size=338 =====

void IncreaseGuildUniformRegistrationQuotaSync__HandlePropertyTransactionSyncSuccess
               (longlong param_1)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 local_res8 [2];
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar4;
  undefined8 in_stack_ffffffffffffffc0;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar8;
  
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffc0 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  uVar3 = 0;
  local_res8[0] = 0;
  cVar2 = CacheDB__FinishToIncreaseGuildUniformRegistrationQuota
                    (local_res8,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x50));
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (cVar2 == '\0') {
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x300,
                     L"[%s], %s; failed to finish to increase guild uniform registration quota, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X"
                     ,L"cache callback",
                     L"IncreaseGuildUniformRegistrationQuotaSync::HandlePropertyTransactionSyncSuccess"
                     ,CONCAT44(uVar4,local_res8[0]),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30)
                     ,lVar1,CONCAT44(uVar8,uVar3),*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x50));
    IncreaseGuildUniformRegistrationQuotaSync__sendFail(param_1,0x5e);
    return;
  }
  if (lVar1 != 0) {
    uVar3 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x304,
                   L"[%s], %s; succeeded to finish to increase guild uniform registration quota, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X"
                   ,L"cache callback",
                   L"IncreaseGuildUniformRegistrationQuotaSync::HandlePropertyTransactionSyncSuccess"
                   ,*(undefined8 *)(param_1 + 0x20),CONCAT44(uVar5,*(undefined4 *)(param_1 + 0x28)),
                   *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar7,uVar3),
                   *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50));
  IncreaseGuildUniformRegistrationQuotaSync__sendOk(param_1);
  return;
}



// ===== sub_99310  IncreaseGuildUniformRegistrationQuotaSync__HandlePropertyTransactionSyncFailure  size=339 =====

void IncreaseGuildUniformRegistrationQuotaSync__HandlePropertyTransactionSyncFailure
               (longlong param_1,char param_2)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined4 local_res10 [6];
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffc0;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar9;
  
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffc0 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  if (param_2 != '\0') {
    uVar3 = 0;
    local_res10[0] = 0;
    cVar2 = CacheDB__CancelToIncreaseGuildUniformRegistrationQuota
                      (local_res10,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                       *(undefined8 *)(param_1 + 0x50));
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (cVar2 != '\0') {
      if (lVar1 != 0) {
        uVar3 = *(undefined4 *)(lVar1 + 0x20);
      }
      FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x314,
                       L"[%s], %s; succeeded to cancel to increase guild uniform registration quota, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X"
                       ,L"cache callback",
                       L"IncreaseGuildUniformRegistrationQuotaSync::HandlePropertyTransactionSyncFailure"
                       ,*(undefined8 *)(param_1 + 0x20),
                       CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x28)),
                       *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar8,uVar3),
                       *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50));
      uVar4 = 0x60;
      goto LAB_7ff6741193cd;
    }
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x310,
                     L"[%s], %s; failed to cancel to increase guild uniform registration quota, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X"
                     ,L"cache callback",
                     L"IncreaseGuildUniformRegistrationQuotaSync::HandlePropertyTransactionSyncFailure"
                     ,CONCAT44(uVar5,local_res10[0]),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar7,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30)
                     ,lVar1,CONCAT44(uVar9,uVar3),*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x50));
  }
  uVar4 = 0x5f;
LAB_7ff6741193cd:
  IncreaseGuildUniformRegistrationQuotaSync__sendFail(param_1,uVar4);
  return;
}



// ===== sub_99470  IncreaseGuildUniformRegistrationQuotaSync__sendOk  size=509 =====

void IncreaseGuildUniformRegistrationQuotaSync__sendOk(longlong param_1)

{
  longlong lVar1;
  short sVar2;
  undefined4 uVar3;
  undefined *local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  undefined2 *local_20;
  longlong local_18;
  longlong local_10;
  
  uVar3 = 0;
  local_20 = (undefined2 *)0x0;
  local_28 = 0;
  local_18 = 0;
  local_10 = 0;
  local_40 = &DAT_7ff67417a430;
  local_38 = 0;
  local_30 = 0;
  FUN_7ff674096fd0(&local_40,&DAT_7ff674179784,0);
  local_40 = &DAT_7ff67417a430;
  local_18 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
  local_20 = (undefined2 *)(local_18 + 0x20);
  *local_20 = 2;
  local_10 = local_18;
  sVar2 = FUN_7ff6741323c0(&local_28,&local_40,5,0xc6,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x20));
  if (sVar2 == 0) {
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x326,
                     L"[%s], %s; failed to compose increase guild uniform registration quota success packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X"
                     ,L"cache callback",L"IncreaseGuildUniformRegistrationQuotaSync::sendOk",
                     *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x50));
  }
  else {
    if (*(longlong *)(param_1 + 0x18) != 0) {
      FUN_7ff674134550(*(longlong *)(param_1 + 0x18),&local_28);
    }
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(3,L"PropertyTransactionSyncCallback.cpp",0x32b,
                     L"[%s], %s; sent increase guild uniform registration quota success ack, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X"
                     ,L"cache callback",L"IncreaseGuildUniformRegistrationQuotaSync::sendOk",
                     *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x50));
  }
  FUN_7ff674132010(&local_28);
  return;
}



// ===== sub_99670  IncreaseGuildUniformRegistrationQuotaSync__sendFail  size=681 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void IncreaseGuildUniformRegistrationQuotaSync__sendFail(longlong param_1,short param_2)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  undefined1 auStack_198 [32];
  wchar_t *local_178;
  wchar_t *local_170;
  undefined8 local_168;
  undefined4 local_160;
  undefined8 local_158;
  longlong local_150;
  undefined4 local_148;
  undefined8 local_140;
  undefined8 local_138;
  undefined8 local_128;
  undefined4 local_118 [2];
  undefined **local_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined *local_f0;
  undefined2 local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined *local_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined4 local_94;
  undefined4 local_30;
  ulonglong local_28;
  
  local_128 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_198;
  uVar3 = 0;
  local_108 = 0;
  local_110 = (undefined **)0x0;
  local_100 = 0;
  local_f8 = 0;
  local_f0 = &DAT_7ff6741df6a8;
  local_e0 = 0;
  local_d8 = 0;
  local_c8 = 0;
  local_c0 = 0;
  local_d0 = &DAT_7ff67419e9b0;
  local_94 = 0xffffffff;
  local_30 = 0xffffffff;
  local_118[0] = 0;
  local_e8 = 199;
  FUN_7ff674096fd0(&local_d0,"hiqqqECQqqcbQ;",2);
  local_110 = &local_f0;
  FUN_7ff674132240(&local_110,&local_d0);
  local_170 = (wchar_t *)CONCAT44(local_170._4_4_,(int)param_2);
  local_178 = *(wchar_t **)(param_1 + 0x20);
  sVar2 = FUN_7ff674097190(local_118,4,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x50));
  local_150 = *(longlong *)(param_1 + 0x38);
  if (sVar2 == 0) {
    if (local_150 != 0) {
      uVar3 = *(undefined4 *)(local_150 + 0x20);
    }
    local_138 = *(undefined8 *)(param_1 + 0x50);
    local_140 = *(undefined8 *)(param_1 + 0x48);
    local_158 = *(undefined8 *)(param_1 + 0x30);
    local_160 = *(undefined4 *)(param_1 + 0x28);
    local_168 = *(undefined8 *)(param_1 + 0x20);
    local_170 = L"IncreaseGuildUniformRegistrationQuotaSync::sendFail";
    local_178 = L"cache callback";
    local_148 = uVar3;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x337,
                     L"[%s], %s; failed to compose increase guild uniform registration quota failure packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X"
                    );
  }
  else if ((local_150 == 0) || (cVar1 = FUN_7ff67410d340(local_150,local_118), cVar1 == '\0')) {
    local_150 = *(longlong *)(param_1 + 0x38);
    if (local_150 != 0) {
      uVar3 = *(undefined4 *)(local_150 + 0x20);
    }
    local_138 = *(undefined8 *)(param_1 + 0x50);
    local_140 = *(undefined8 *)(param_1 + 0x48);
    local_158 = *(undefined8 *)(param_1 + 0x30);
    local_160 = *(undefined4 *)(param_1 + 0x28);
    local_168 = *(undefined8 *)(param_1 + 0x20);
    local_170 = L"IncreaseGuildUniformRegistrationQuotaSync::sendFail";
    local_178 = L"cache callback";
    local_148 = uVar3;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x33c,
                     L"[%s], %s; failed to compose increase guild uniform registration quota failure packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X"
                    );
  }
  else {
    if (local_110 != (undefined **)0x0) {
      (**(code **)(*local_110 + 8))(local_110,local_108);
    }
    FUN_7ff67410e2e0(param_1,&local_110);
    local_150 = *(longlong *)(param_1 + 0x38);
    if (local_150 != 0) {
      uVar3 = *(undefined4 *)(local_150 + 0x20);
    }
    local_138 = *(undefined8 *)(param_1 + 0x50);
    local_140 = *(undefined8 *)(param_1 + 0x48);
    local_158 = *(undefined8 *)(param_1 + 0x30);
    local_160 = *(undefined4 *)(param_1 + 0x28);
    local_168 = *(undefined8 *)(param_1 + 0x20);
    local_170 = L"IncreaseGuildUniformRegistrationQuotaSync::sendFail";
    local_178 = L"cache callback";
    local_148 = uVar3;
    FUN_7ff674131d20(3,L"PropertyTransactionSyncCallback.cpp",0x342,
                     L"[%s], %s; sent increase guild uniform registration quota failure ack, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, guildId:0x%I64X"
                    );
  }
  FUN_7ff674132010(&local_110);
  return;
}



// ===== sub_99920  PutCostumeIntoClosetSync__HandlePropertyTransactionSyncSuccess  size=362 =====

void PutCostumeIntoClosetSync__HandlePropertyTransactionSyncSuccess(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 local_res8 [2];
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar4;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffd0;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar9;
  
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffd0 >> 0x20);
  uVar3 = 0;
  local_res8[0] = 0;
  cVar2 = CacheDB__FinishToPutCostumeIntoCloset
                    (local_res8,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined2 *)(param_1 + 0x50));
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (cVar2 == '\0') {
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x35d,
                     L"[%s], %s; failed to finish to put costume into closet, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d, closetQuota:%d"
                     ,L"cache callback",
                     L"PutCostumeIntoClosetSync::HandlePropertyTransactionSyncSuccess",
                     CONCAT44(uVar4,local_res8[0]),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30)
                     ,lVar1,CONCAT44(uVar8,uVar3),*(undefined8 *)(param_1 + 0x48),
                     (int)*(short *)(param_1 + 0x50),(int)*(short *)(param_1 + 0x52));
    PutCostumeIntoClosetSync__sendFail(param_1,0x5e);
    return;
  }
  if (lVar1 != 0) {
    uVar3 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x361,
                   L"[%s], %s; succeeded to finish to put costume into closet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d, closetQuota:%d"
                   ,L"cache callback",
                   L"PutCostumeIntoClosetSync::HandlePropertyTransactionSyncSuccess",
                   *(undefined8 *)(param_1 + 0x20),CONCAT44(uVar5,*(undefined4 *)(param_1 + 0x28)),
                   *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar7,uVar3),
                   *(undefined8 *)(param_1 + 0x48),CONCAT44(uVar9,(int)*(short *)(param_1 + 0x50)),
                   (int)*(short *)(param_1 + 0x52));
  PutCostumeIntoClosetSync__sendOk(param_1);
  return;
}



// ===== sub_99A90  PutCostumeIntoClosetSync__HandlePropertyTransactionSyncFailure  size=360 =====

void PutCostumeIntoClosetSync__HandlePropertyTransactionSyncFailure(longlong param_1,char param_2)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined4 local_res10 [6];
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffd0;
  undefined4 uVar9;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar10;
  
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffd0 >> 0x20);
  if (param_2 != '\0') {
    uVar3 = 0;
    local_res10[0] = 0;
    cVar2 = CacheDB__CancelToPutCostumeIntoCloset
                      (local_res10,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                       *(undefined2 *)(param_1 + 0x50));
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (cVar2 != '\0') {
      if (lVar1 != 0) {
        uVar3 = *(undefined4 *)(lVar1 + 0x20);
      }
      FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x371,
                       L"[%s], %s; succeeded to cancel to put costume into closet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d, closetQuota:%d"
                       ,L"cache callback",
                       L"PutCostumeIntoClosetSync::HandlePropertyTransactionSyncFailure",
                       *(undefined8 *)(param_1 + 0x20),
                       CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x28)),
                       *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar8,uVar3),
                       *(undefined8 *)(param_1 + 0x48),
                       CONCAT44(uVar10,(int)*(short *)(param_1 + 0x50)),
                       (int)*(short *)(param_1 + 0x52));
      uVar4 = 0x60;
      goto LAB_7ff674119b58;
    }
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x36d,
                     L"[%s], %s; failed to cancel to put costume into closet, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d, closetQuota:%d"
                     ,L"cache callback",
                     L"PutCostumeIntoClosetSync::HandlePropertyTransactionSyncFailure",
                     CONCAT44(uVar5,local_res10[0]),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar7,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30)
                     ,lVar1,CONCAT44(uVar9,uVar3),*(undefined8 *)(param_1 + 0x48),
                     (int)*(short *)(param_1 + 0x50),(int)*(short *)(param_1 + 0x52));
  }
  uVar4 = 0x5f;
LAB_7ff674119b58:
  PutCostumeIntoClosetSync__sendFail(param_1,uVar4);
  return;
}



// ===== sub_99C00  PutCostumeIntoClosetSync__sendOk  size=507 =====

void PutCostumeIntoClosetSync__sendOk(longlong param_1)

{
  longlong lVar1;
  short sVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined *local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  undefined2 *local_20;
  longlong local_18;
  longlong local_10;
  
  uVar4 = 0xfffffffffffffffe;
  uVar3 = 0;
  local_20 = (undefined2 *)0x0;
  local_28 = 0;
  local_18 = 0;
  local_10 = 0;
  local_40 = &DAT_7ff67417a430;
  local_38 = 0;
  local_30 = 0;
  FUN_7ff674096fd0(&local_40,&DAT_7ff67418cf68,0);
  local_40 = &DAT_7ff67417a430;
  local_18 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
  local_20 = (undefined2 *)(local_18 + 0x20);
  *local_20 = 2;
  local_10 = local_18;
  sVar2 = FUN_7ff6741323c0(&local_28,&local_40,2,0xeb,*(undefined8 *)(param_1 + 0x48));
  if (sVar2 == 0) {
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",899,
                     L"[%s], %s; failed to compose put costume into closet success packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d, closetQuota:%d"
                     ,L"cache callback",L"PutCostumeIntoClosetSync::sendOk",
                     *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                     (int)*(short *)(param_1 + 0x50),(int)*(short *)(param_1 + 0x52),uVar4);
  }
  else {
    if (*(longlong *)(param_1 + 0x18) != 0) {
      FUN_7ff674134550(*(longlong *)(param_1 + 0x18),&local_28);
    }
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(3,L"PropertyTransactionSyncCallback.cpp",0x388,
                     L"[%s], %s; sent put costume into closet success ack, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d, closetQuota:%d"
                     ,L"cache callback",L"PutCostumeIntoClosetSync::sendOk",
                     *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                     (int)*(short *)(param_1 + 0x50),(int)*(short *)(param_1 + 0x52),uVar4);
  }
  FUN_7ff674132010(&local_28);
  return;
}



// ===== sub_99E00  PutCostumeIntoClosetSync__sendFail  size=694 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void PutCostumeIntoClosetSync__sendFail(longlong param_1,short param_2)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  undefined1 auStack_198 [32];
  wchar_t *local_178;
  wchar_t *local_170;
  undefined8 local_168;
  undefined4 local_160;
  undefined8 local_158;
  longlong local_150;
  undefined4 local_148;
  undefined8 local_140;
  int local_138;
  int local_130;
  undefined8 local_128;
  undefined4 local_118 [2];
  undefined **local_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined *local_f0;
  undefined2 local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined *local_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined4 local_94;
  undefined4 local_30;
  ulonglong local_28;
  
  local_128 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_198;
  uVar3 = 0;
  local_108 = 0;
  local_110 = (undefined **)0x0;
  local_100 = 0;
  local_f8 = 0;
  local_f0 = &DAT_7ff6741df6a8;
  local_e0 = 0;
  local_d8 = 0;
  local_c8 = 0;
  local_c0 = 0;
  local_d0 = &DAT_7ff67419e9b0;
  local_94 = 0xffffffff;
  local_30 = 0xffffffff;
  local_118[0] = 0;
  local_e8 = 0xec;
  FUN_7ff674096fd0(&local_d0,"hiqECQqqcbQ;",2);
  local_110 = &local_f0;
  FUN_7ff674132240(&local_110,&local_d0);
  sVar2 = FUN_7ff674097190(local_118,2,*(undefined8 *)(param_1 + 0x48),(int)param_2);
  if (sVar2 == 0) {
    local_150 = *(longlong *)(param_1 + 0x38);
    if (local_150 != 0) {
      uVar3 = *(undefined4 *)(local_150 + 0x20);
    }
    local_130 = (int)*(short *)(param_1 + 0x52);
    local_138 = (int)*(short *)(param_1 + 0x50);
    local_140 = *(undefined8 *)(param_1 + 0x48);
    local_158 = *(undefined8 *)(param_1 + 0x30);
    local_160 = *(undefined4 *)(param_1 + 0x28);
    local_168 = *(undefined8 *)(param_1 + 0x20);
    local_170 = L"PutCostumeIntoClosetSync::sendFail";
    local_178 = L"cache callback";
    local_148 = uVar3;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x391,
                     L"[%s], %s; failed to compose put costume into closet failure packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d, closetQuota:%d"
                    );
  }
  else if ((*(longlong *)(param_1 + 0x38) == 0) ||
          (cVar1 = FUN_7ff67410d340(*(longlong *)(param_1 + 0x38),local_118), cVar1 == '\0')) {
    local_150 = *(longlong *)(param_1 + 0x38);
    if (local_150 != 0) {
      uVar3 = *(undefined4 *)(local_150 + 0x20);
    }
    local_130 = (int)*(short *)(param_1 + 0x52);
    local_138 = (int)*(short *)(param_1 + 0x50);
    local_140 = *(undefined8 *)(param_1 + 0x48);
    local_158 = *(undefined8 *)(param_1 + 0x30);
    local_160 = *(undefined4 *)(param_1 + 0x28);
    local_168 = *(undefined8 *)(param_1 + 0x20);
    local_170 = L"PutCostumeIntoClosetSync::sendFail";
    local_178 = L"cache callback";
    local_148 = uVar3;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x396,
                     L"[%s], %s; failed to compose put costume into closet failure packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d, closetQuota:%d"
                    );
  }
  else {
    if (local_110 != (undefined **)0x0) {
      (**(code **)(*local_110 + 8))(local_110,local_108);
    }
    FUN_7ff67410e2e0(param_1,&local_110);
    local_150 = *(longlong *)(param_1 + 0x38);
    if (local_150 != 0) {
      uVar3 = *(undefined4 *)(local_150 + 0x20);
    }
    local_130 = (int)*(short *)(param_1 + 0x52);
    local_138 = (int)*(short *)(param_1 + 0x50);
    local_140 = *(undefined8 *)(param_1 + 0x48);
    local_158 = *(undefined8 *)(param_1 + 0x30);
    local_160 = *(undefined4 *)(param_1 + 0x28);
    local_168 = *(undefined8 *)(param_1 + 0x20);
    local_170 = L"PutCostumeIntoClosetSync::sendFail";
    local_178 = L"cache callback";
    local_148 = uVar3;
    FUN_7ff674131d20(3,L"PropertyTransactionSyncCallback.cpp",0x39c,
                     L"[%s], %s; sent put costume into closet failure ack, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d, closetQuota:%d"
                    );
  }
  FUN_7ff674132010(&local_110);
  return;
}



// ===== sub_9A0C0  TakeCostumeFromClosetSync__HandlePropertyTransactionSyncSuccess  size=337 =====

void TakeCostumeFromClosetSync__HandlePropertyTransactionSyncSuccess(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 local_res8 [2];
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar4;
  undefined8 in_stack_ffffffffffffffc0;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffe8;
  undefined4 uVar9;
  
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffc0 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffe8 >> 0x20);
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  uVar3 = 0;
  local_res8[0] = 0;
  cVar2 = CacheDB__FinishToTakeCostumeFromCloset
                    (local_res8,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined2 *)(param_1 + 0x50));
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (cVar2 == '\0') {
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x3b5,
                     L"[%s], %s; failed to finish to take costume from closet, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d"
                     ,L"cache callback",
                     L"TakeCostumeFromClosetSync::HandlePropertyTransactionSyncSuccess",
                     CONCAT44(uVar4,local_res8[0]),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30)
                     ,lVar1,CONCAT44(uVar8,uVar3),*(undefined8 *)(param_1 + 0x48),
                     (int)*(short *)(param_1 + 0x50));
    TakeCostumeFromClosetSync__sendFail(param_1,0x5e);
    return;
  }
  if (lVar1 != 0) {
    uVar3 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x3b9,
                   L"[%s], %s; succeeded to finish to take costume from closet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d"
                   ,L"cache callback",
                   L"TakeCostumeFromClosetSync::HandlePropertyTransactionSyncSuccess",
                   *(undefined8 *)(param_1 + 0x20),CONCAT44(uVar5,*(undefined4 *)(param_1 + 0x28)),
                   *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar7,uVar3),
                   *(undefined8 *)(param_1 + 0x48),CONCAT44(uVar9,(int)*(short *)(param_1 + 0x50)));
  TakeCostumeFromClosetSync__sendOk(param_1);
  return;
}



// ===== sub_9A220  TakeCostumeFromClosetSync__HandlePropertyTransactionSyncFailure  size=338 =====

void TakeCostumeFromClosetSync__HandlePropertyTransactionSyncFailure(longlong param_1,char param_2)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined4 local_res10 [6];
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffc0;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar9;
  undefined8 in_stack_ffffffffffffffe8;
  undefined4 uVar10;
  
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffc0 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffffe8 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  if (param_2 != '\0') {
    uVar3 = 0;
    local_res10[0] = 0;
    cVar2 = CacheDB__CancelToTakeCostumeFromCloset
                      (local_res10,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                       *(undefined2 *)(param_1 + 0x50));
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (cVar2 != '\0') {
      if (lVar1 != 0) {
        uVar3 = *(undefined4 *)(lVar1 + 0x20);
      }
      FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x3c9,
                       L"[%s], %s; succeeded to cancel to take costume from closet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d"
                       ,L"cache callback",
                       L"TakeCostumeFromClosetSync::HandlePropertyTransactionSyncFailure",
                       *(undefined8 *)(param_1 + 0x20),
                       CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x28)),
                       *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar8,uVar3),
                       *(undefined8 *)(param_1 + 0x48),
                       CONCAT44(uVar10,(int)*(short *)(param_1 + 0x50)));
      uVar4 = 0x60;
      goto LAB_7ff67411a2dd;
    }
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x3c5,
                     L"[%s], %s; failed to cancel to take costume from closet, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d"
                     ,L"cache callback",
                     L"TakeCostumeFromClosetSync::HandlePropertyTransactionSyncFailure",
                     CONCAT44(uVar5,local_res10[0]),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar7,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30)
                     ,lVar1,CONCAT44(uVar9,uVar3),*(undefined8 *)(param_1 + 0x48),
                     (int)*(short *)(param_1 + 0x50));
  }
  uVar4 = 0x5f;
LAB_7ff67411a2dd:
  TakeCostumeFromClosetSync__sendFail(param_1,uVar4);
  return;
}



// ===== sub_9A380  TakeCostumeFromClosetSync__sendOk  size=487 =====

void TakeCostumeFromClosetSync__sendOk(longlong param_1)

{
  longlong lVar1;
  short sVar2;
  undefined4 uVar3;
  undefined *local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  undefined2 *local_20;
  longlong local_18;
  longlong local_10;
  
  uVar3 = 0;
  local_20 = (undefined2 *)0x0;
  local_28 = 0;
  local_18 = 0;
  local_10 = 0;
  local_40 = &DAT_7ff67417a430;
  local_38 = 0;
  local_30 = 0;
  FUN_7ff674096fd0(&local_40,&DAT_7ff67418cf68,0);
  local_40 = &DAT_7ff67417a430;
  local_18 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
  local_20 = (undefined2 *)(local_18 + 0x20);
  *local_20 = 2;
  local_10 = local_18;
  sVar2 = FUN_7ff6741323c0(&local_28,&local_40,2,0xee,*(undefined8 *)(param_1 + 0x48));
  if (sVar2 == 0) {
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x3db,
                     L"[%s], %s; failed to compose take costume from closet success packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d"
                     ,L"cache callback",L"TakeCostumeFromClosetSync::sendOk",
                     *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                     (int)*(short *)(param_1 + 0x50));
  }
  else {
    if (*(longlong *)(param_1 + 0x18) != 0) {
      FUN_7ff674134550(*(longlong *)(param_1 + 0x18),&local_28);
    }
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(3,L"PropertyTransactionSyncCallback.cpp",0x3e0,
                     L"[%s], %s; sent take costume from closet success ack, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d"
                     ,L"cache callback",L"TakeCostumeFromClosetSync::sendOk",
                     *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                     (int)*(short *)(param_1 + 0x50));
  }
  FUN_7ff674132010(&local_28);
  return;
}



// ===== sub_9A570  TakeCostumeFromClosetSync__sendFail  size=662 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void TakeCostumeFromClosetSync__sendFail(longlong param_1,short param_2)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  undefined1 auStack_198 [32];
  wchar_t *local_178;
  wchar_t *local_170;
  undefined8 local_168;
  undefined4 local_160;
  undefined8 local_158;
  longlong local_150;
  undefined4 local_148;
  undefined8 local_140;
  int local_138;
  undefined8 local_128;
  undefined4 local_118 [2];
  undefined **local_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined *local_f0;
  undefined2 local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined *local_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined4 local_94;
  undefined4 local_30;
  ulonglong local_28;
  
  local_128 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_198;
  uVar3 = 0;
  local_108 = 0;
  local_110 = (undefined **)0x0;
  local_100 = 0;
  local_f8 = 0;
  local_f0 = &DAT_7ff6741df6a8;
  local_e0 = 0;
  local_d8 = 0;
  local_c8 = 0;
  local_c0 = 0;
  local_d0 = &DAT_7ff67419e9b0;
  local_94 = 0xffffffff;
  local_30 = 0xffffffff;
  local_118[0] = 0;
  local_e8 = 0xef;
  FUN_7ff674096fd0(&local_d0,"hiqECQqqcbQ;",2);
  local_110 = &local_f0;
  FUN_7ff674132240(&local_110,&local_d0);
  sVar2 = FUN_7ff674097190(local_118,2,*(undefined8 *)(param_1 + 0x48),(int)param_2);
  local_150 = *(longlong *)(param_1 + 0x38);
  if (sVar2 == 0) {
    if (local_150 != 0) {
      uVar3 = *(undefined4 *)(local_150 + 0x20);
    }
    local_138 = (int)*(short *)(param_1 + 0x50);
    local_140 = *(undefined8 *)(param_1 + 0x48);
    local_158 = *(undefined8 *)(param_1 + 0x30);
    local_160 = *(undefined4 *)(param_1 + 0x28);
    local_168 = *(undefined8 *)(param_1 + 0x20);
    local_170 = L"TakeCostumeFromClosetSync::sendFail";
    local_178 = L"cache callback";
    local_148 = uVar3;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x3e9,
                     L"[%s], %s; failed to compose take costume from closet failure packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d"
                    );
  }
  else if ((local_150 == 0) || (cVar1 = FUN_7ff67410d340(local_150,local_118), cVar1 == '\0')) {
    local_150 = *(longlong *)(param_1 + 0x38);
    if (local_150 != 0) {
      uVar3 = *(undefined4 *)(local_150 + 0x20);
    }
    local_138 = (int)*(short *)(param_1 + 0x50);
    local_140 = *(undefined8 *)(param_1 + 0x48);
    local_158 = *(undefined8 *)(param_1 + 0x30);
    local_160 = *(undefined4 *)(param_1 + 0x28);
    local_168 = *(undefined8 *)(param_1 + 0x20);
    local_170 = L"TakeCostumeFromClosetSync::sendFail";
    local_178 = L"cache callback";
    local_148 = uVar3;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x3ee,
                     L"[%s], %s; failed to compose take costume from closet failure packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d"
                    );
  }
  else {
    if (local_110 != (undefined **)0x0) {
      (**(code **)(*local_110 + 8))(local_110,local_108);
    }
    FUN_7ff67410e2e0(param_1,&local_110);
    local_150 = *(longlong *)(param_1 + 0x38);
    if (local_150 != 0) {
      uVar3 = *(undefined4 *)(local_150 + 0x20);
    }
    local_138 = (int)*(short *)(param_1 + 0x50);
    local_140 = *(undefined8 *)(param_1 + 0x48);
    local_158 = *(undefined8 *)(param_1 + 0x30);
    local_160 = *(undefined4 *)(param_1 + 0x28);
    local_168 = *(undefined8 *)(param_1 + 0x20);
    local_170 = L"TakeCostumeFromClosetSync::sendFail";
    local_178 = L"cache callback";
    local_148 = uVar3;
    FUN_7ff674131d20(3,L"PropertyTransactionSyncCallback.cpp",0x3f4,
                     L"[%s], %s; sent take costume from closet failure ack, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, closetGroupId:%d"
                    );
  }
  FUN_7ff674132010(&local_110);
  return;
}



// ===== sub_9A840  MakeMileageDepositSync__HandlePropertyTransactionSyncSuccess  size=220 =====

void MakeMileageDepositSync__HandlePropertyTransactionSyncSuccess(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 local_res8 [2];
  
  uVar3 = 0;
  local_res8[0] = 0;
  cVar2 = CacheDB__FinishToMakeMileageDeposit
                    (local_res8,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30));
  if (cVar2 != '\0') {
    MakeMileageDepositSync__sendOk(param_1);
    return;
  }
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (lVar1 != 0) {
    uVar3 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x415,
                   L"[%s], %s; failed to finish to make mileage deposit, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, mileageDepositId:%I64u"
                   ,L"cache callback",
                   L"MakeMileageDepositSync::HandlePropertyTransactionSyncSuccess",local_res8[0],
                   *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                   *(undefined8 *)(param_1 + 0x30));
  MakeMileageDepositSync__sendFail(param_1,0x5e);
  return;
}



// ===== sub_9A920  MakeMileageDepositSync__HandlePropertyTransactionSyncFailure  size=331 =====

void MakeMileageDepositSync__HandlePropertyTransactionSyncFailure(longlong param_1,char param_2)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined4 local_res10 [6];
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffc0;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar9;
  
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffc0 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  if (param_2 != '\0') {
    uVar3 = 0;
    local_res10[0] = 0;
    cVar2 = CacheDB__CancelToMakeMileageDeposit
                      (local_res10,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                       *(undefined8 *)(param_1 + 0x30));
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (cVar2 != '\0') {
      if (lVar1 != 0) {
        uVar3 = *(undefined4 *)(lVar1 + 0x20);
      }
      FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x42c,
                       L"[%s], %s; succeeded to cancel to make mileage deposit, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, mileageDepositId:%I64u"
                       ,L"cache callback",
                       L"MakeMileageDepositSync::HandlePropertyTransactionSyncFailure",
                       *(undefined8 *)(param_1 + 0x20),
                       CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x28)),
                       *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar8,uVar3),
                       *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x30));
      uVar4 = 0x60;
      goto LAB_7ff67411a9d9;
    }
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x426,
                     L"[%s], %s; failed to cancel to make mileage deposit, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, mileageDepositId:%I64u"
                     ,L"cache callback",
                     L"MakeMileageDepositSync::HandlePropertyTransactionSyncFailure",
                     CONCAT44(uVar5,local_res10[0]),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar7,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30)
                     ,lVar1,CONCAT44(uVar9,uVar3),*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x30));
  }
  uVar4 = 0x5f;
LAB_7ff67411a9d9:
  MakeMileageDepositSync__sendFail(param_1,uVar4);
  return;
}



// ===== sub_9AA70  MakeMileageDepositSync__sendOk  size=504 =====

void MakeMileageDepositSync__sendOk(longlong param_1)

{
  longlong lVar1;
  short sVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined8 in_stack_ffffffffffffff80;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar6;
  undefined *local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  undefined2 *local_20;
  longlong local_18;
  longlong local_10;
  
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffff80 >> 0x20);
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  uVar3 = 0;
  local_20 = (undefined2 *)0x0;
  local_28 = 0;
  local_18 = 0;
  local_10 = 0;
  local_40 = &DAT_7ff67417a430;
  local_38 = 0;
  local_30 = 0;
  FUN_7ff674096fd0(&local_40,&DAT_7ff674179784,0);
  local_40 = &DAT_7ff67417a430;
  local_18 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
  local_20 = (undefined2 *)(local_18 + 0x20);
  *local_20 = 2;
  local_10 = local_18;
  sVar2 = FUN_7ff6741323c0(&local_28,&local_40,4,0xf1,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x30),*(undefined8 *)(param_1 + 0x50));
  if (sVar2 == 0) {
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (lVar1 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x440,
                     L"== CRASH == [%s], %s; failed to compose make mileage deposit ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, mileageDepositId:%I64u"
                     ,L"cache callback",L"MakeMileageDepositSync::sendOk",
                     *(undefined8 *)(param_1 + 0x20),CONCAT44(uVar5,*(undefined4 *)(param_1 + 0x28))
                     ,*(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar6,uVar4),
                     *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x30));
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x440,
                     L"== CRASH == [%s], %s; failed to compose make mileage deposit ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, mileageDepositId:%I64u"
                     ,L"cache callback",L"MakeMileageDepositSync::sendOk",
                     *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x30));
  }
  else if (*(longlong *)(param_1 + 0x18) != 0) {
    FUN_7ff674134550(*(longlong *)(param_1 + 0x18),&local_28);
  }
  FUN_7ff674132010(&local_28);
  return;
}



// ===== sub_9AC70  MakeMileageDepositSync__sendFail  size=749 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void MakeMileageDepositSync__sendFail(longlong param_1,short param_2)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined1 auStack_198 [32];
  wchar_t *local_178;
  wchar_t *local_170;
  undefined8 local_168;
  undefined8 local_160;
  longlong local_158;
  longlong local_150;
  undefined8 local_148;
  undefined8 local_140;
  undefined8 local_138;
  undefined8 local_128;
  undefined4 local_118 [2];
  undefined **local_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined *local_f0;
  undefined2 local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined *local_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined4 local_94;
  undefined4 local_30;
  ulonglong local_28;
  
  local_128 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_198;
  uVar3 = 0;
  local_108 = 0;
  local_110 = (undefined **)0x0;
  local_100 = 0;
  local_f8 = 0;
  local_f0 = &DAT_7ff6741df6a8;
  local_e0 = 0;
  local_d8 = 0;
  local_c8 = 0;
  local_c0 = 0;
  local_d0 = &DAT_7ff67419e9b0;
  local_94 = 0xffffffff;
  local_30 = 0xffffffff;
  local_118[0] = 0;
  local_e8 = 0xf2;
  FUN_7ff674096fd0(&local_d0,"hiqECQqqcbQ;",2);
  local_110 = &local_f0;
  FUN_7ff674132240(&local_110,&local_d0);
  sVar2 = FUN_7ff674097190(local_118,2,*(undefined8 *)(param_1 + 0x48),(int)param_2);
  if (sVar2 == 0) {
    local_150 = *(longlong *)(param_1 + 0x38);
    if (local_150 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(local_150 + 0x20);
    }
    local_158 = *(undefined8 *)(param_1 + 0x30);
    local_140 = *(undefined8 *)(param_1 + 0x48);
    local_148 = CONCAT44(local_148._4_4_,uVar4);
    local_160 = CONCAT44(local_160._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_168 = *(undefined8 *)(param_1 + 0x20);
    local_170 = L"MakeMileageDepositSync::sendFail";
    local_178 = L"cache callback";
    local_138 = local_158;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x451,
                     L"== CRASH == [%s], %s; failed to compose make mileage deposit fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, mileageDepositId:%I64u"
                    );
    local_158 = *(longlong *)(param_1 + 0x38);
    if (local_158 != 0) {
      uVar3 = *(undefined4 *)(local_158 + 0x20);
    }
    local_160 = *(undefined8 *)(param_1 + 0x30);
    local_148 = *(undefined8 *)(param_1 + 0x48);
    local_150 = CONCAT44(local_150._4_4_,uVar3);
    local_168 = CONCAT44(local_168._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_170 = *(wchar_t **)(param_1 + 0x20);
    local_178 = L"MakeMileageDepositSync::sendFail";
    local_140 = local_160;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x451,
                     L"== CRASH == [%s], %s; failed to compose make mileage deposit fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, mileageDepositId:%I64u"
                     ,L"cache callback");
  }
  else if ((*(longlong *)(param_1 + 0x38) == 0) ||
          (cVar1 = FUN_7ff67410d340(*(longlong *)(param_1 + 0x38),local_118), cVar1 == '\0')) {
    local_150 = *(longlong *)(param_1 + 0x38);
    if (local_150 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(local_150 + 0x20);
    }
    local_158 = *(undefined8 *)(param_1 + 0x30);
    local_140 = *(undefined8 *)(param_1 + 0x48);
    local_148 = CONCAT44(local_148._4_4_,uVar4);
    local_160 = CONCAT44(local_160._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_168 = *(undefined8 *)(param_1 + 0x20);
    local_170 = L"MakeMileageDepositSync::sendFail";
    local_178 = L"cache callback";
    local_138 = local_158;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x457,
                     L"== CRASH == [%s], %s; failed to compose make mileage deposit fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, mileageDepositId:%I64u"
                    );
    local_158 = *(longlong *)(param_1 + 0x38);
    if (local_158 != 0) {
      uVar3 = *(undefined4 *)(local_158 + 0x20);
    }
    local_160 = *(undefined8 *)(param_1 + 0x30);
    local_148 = *(undefined8 *)(param_1 + 0x48);
    local_150 = CONCAT44(local_150._4_4_,uVar3);
    local_168 = CONCAT44(local_168._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_170 = *(wchar_t **)(param_1 + 0x20);
    local_178 = L"MakeMileageDepositSync::sendFail";
    local_140 = local_160;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x457,
                     L"== CRASH == [%s], %s; failed to compose make mileage deposit fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, mileageDepositId:%I64u"
                     ,L"cache callback");
  }
  else {
    if (local_110 != (undefined **)0x0) {
      (**(code **)(*local_110 + 8))(local_110,local_108);
    }
    FUN_7ff67410e2e0(param_1,&local_110);
  }
  FUN_7ff674132010(&local_110);
  return;
}



// ===== sub_9AF90  ChangeWeaponAppearanceSync__HandlePropertyTransactionSyncSuccess  size=295 =====

void ChangeWeaponAppearanceSync__HandlePropertyTransactionSyncSuccess(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 local_res8 [2];
  ulonglong in_stack_ffffffffffffffa8;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar4;
  undefined8 in_stack_ffffffffffffffc0;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar8;
  
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffc0 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  uVar3 = 0;
  local_res8[0] = 0;
  cVar2 = CacheDB__EndPropertyTransaction
                    (local_res8,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),in_stack_ffffffffffffffa8 & 0xffffffffffffff00)
  ;
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (cVar2 == '\0') {
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x47e,
                     L"[%s], %s; failed to end property transaction, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X"
                     ,L"cache callback",
                     L"ChangeWeaponAppearanceSync::HandlePropertyTransactionSyncSuccess",
                     CONCAT44(uVar4,local_res8[0]),*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30)
                     ,lVar1,CONCAT44(uVar8,uVar3),*(undefined8 *)(param_1 + 0x48));
  }
  else {
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x482,
                     L"[%s], %s; succeeded to end property transaction, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X"
                     ,L"cache callback",
                     L"ChangeWeaponAppearanceSync::HandlePropertyTransactionSyncSuccess",
                     *(undefined8 *)(param_1 + 0x20),CONCAT44(uVar5,*(undefined4 *)(param_1 + 0x28))
                     ,*(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar7,uVar3),
                     *(undefined8 *)(param_1 + 0x48));
  }
  ChangeWeaponAppearanceSync__sendOk(param_1);
  return;
}



// ===== sub_9B0C0  ChangeWeaponAppearanceSync__HandlePropertyTransactionSyncFailure  size=217 =====

void ChangeWeaponAppearanceSync__HandlePropertyTransactionSyncFailure(longlong param_1,char param_2)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined4 local_res10 [6];
  
  if (param_2 != '\0') {
    uVar3 = 0;
    local_res10[0] = 0;
    cVar2 = CacheDB__EndPropertyTransaction
                      (local_res10,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                       *(undefined8 *)(param_1 + 0x30),1);
    if (cVar2 != '\0') {
      uVar4 = 0x60;
      goto LAB_7ff67411b178;
    }
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x48f,
                     L"[%s], %s; failed to end property transaction, dbRetValue:%d, rollback:yes, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X"
                     ,L"cache callback",
                     L"ChangeWeaponAppearanceSync::HandlePropertyTransactionSyncFailure",
                     local_res10[0],*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48));
  }
  uVar4 = 0x5f;
LAB_7ff67411b178:
  ChangeWeaponAppearanceSync__sendFail(param_1,uVar4);
  return;
}



// ===== sub_9B1A0  ChangeWeaponAppearanceSync__sendOk  size=1057 =====

void ChangeWeaponAppearanceSync__sendOk(longlong param_1)

{
  int iVar1;
  longlong lVar2;
  bool bVar3;
  short sVar4;
  longlong lVar5;
  longlong lVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined8 uVar10;
  longlong local_res8;
  undefined8 in_stack_ffffffffffffff70;
  undefined8 in_stack_ffffffffffffff78;
  undefined4 uVar11;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar12;
  undefined8 in_stack_ffffffffffffff90;
  undefined4 uVar13;
  undefined *local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined2 *local_30;
  longlong local_28;
  longlong local_20;
  
  uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffff78 >> 0x20);
  uVar13 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffff70 >> 0x20);
  uVar12 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar9 = 0;
  local_30 = (undefined2 *)0x0;
  local_38 = 0;
  local_28 = 0;
  local_20 = 0;
  local_50 = &DAT_7ff67417a430;
  local_48 = 0;
  local_40 = 0;
  FUN_7ff674096fd0(&local_50,&DAT_7ff674179fdc);
  local_50 = &DAT_7ff67417a430;
  lVar5 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
  local_30 = (undefined2 *)(lVar5 + 0x20);
  *local_30 = 2;
  bVar3 = false;
  uVar10 = 0;
  iVar7 = 0;
  lVar2 = *(longlong *)(param_1 + 0x38);
  iVar1 = *(int *)(lVar2 + 0x20);
  local_28 = lVar5;
  local_20 = lVar5;
  if (0 < iVar1) {
    do {
      if (((iVar7 < 0) || (iVar1 <= iVar7)) ||
         (lVar6 = (longlong)iVar7 * 0x70 + *(longlong *)(lVar2 + 0x18), lVar6 == 0)) {
        iVar7 = 0;
        if (lVar2 != 0) {
          iVar7 = iVar1;
        }
        FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x4ac,
                         L"== CRASH == [%s], %s; sync result not found, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X"
                         ,L"cache callback",L"ChangeWeaponAppearanceSync::sendOk",
                         *(undefined8 *)(param_1 + 0x20),
                         CONCAT44(uVar8,*(undefined4 *)(param_1 + 0x28)),
                         *(undefined8 *)(param_1 + 0x30),lVar2,CONCAT44(uVar12,iVar7),
                         *(undefined8 *)(param_1 + 0x48));
        lVar2 = *(longlong *)(param_1 + 0x38);
        if (lVar2 != 0) {
          uVar9 = *(undefined4 *)(lVar2 + 0x20);
        }
        FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x4ac,
                         L"== CRASH == [%s], %s; sync result not found, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X"
                         ,L"cache callback",L"ChangeWeaponAppearanceSync::sendOk",
                         *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                         *(undefined8 *)(param_1 + 0x30),lVar2,uVar9,*(undefined8 *)(param_1 + 0x48)
                        );
        goto LAB_7ff67411b59c;
      }
      if (*(short *)(lVar6 + 2) == 0x49) {
        if (bVar3) {
          iVar7 = 0;
          if (lVar2 != 0) {
            iVar7 = iVar1;
          }
          FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x4ba,
                           L"== CRASH == [%s], %s; insert code is redundant, ",L"cache callback",
                           L"ChangeWeaponAppearanceSync::sendOk",
                           L"pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X"
                           ,*(undefined8 *)(param_1 + 0x20),
                           CONCAT44(uVar11,*(undefined4 *)(param_1 + 0x28)),
                           *(undefined8 *)(param_1 + 0x30),lVar2,CONCAT44(uVar13,iVar7),
                           *(undefined8 *)(param_1 + 0x48));
          lVar2 = *(longlong *)(param_1 + 0x38);
          if (lVar2 != 0) {
            uVar9 = *(undefined4 *)(lVar2 + 0x20);
          }
          FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x4ba,
                           L"== CRASH == [%s], %s; insert code is redundant, ",L"cache callback",
                           L"ChangeWeaponAppearanceSync::sendOk",
                           L"pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X"
                           ,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                           *(undefined8 *)(param_1 + 0x30),lVar2,uVar9,
                           *(undefined8 *)(param_1 + 0x48));
          goto LAB_7ff67411b59c;
        }
        uVar10 = *(undefined8 *)(lVar6 + 0x10);
        bVar3 = true;
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < iVar1);
  }
  sVar4 = FUN_7ff6741323c0(&local_38,&local_50,3,0x105,*(undefined8 *)(param_1 + 0x48),uVar10);
  if (sVar4 == 0) {
    lVar2 = *(longlong *)(param_1 + 0x38);
    if (lVar2 == 0) {
      uVar8 = 0;
    }
    else {
      uVar8 = *(undefined4 *)(lVar2 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x4c1,
                     L"== CRASH == [%s], %s; failed to compose change weapon appearance ok packet, "
                     ,L"cache callback",L"ChangeWeaponAppearanceSync::sendOk",
                     L"pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X"
                     ,*(undefined8 *)(param_1 + 0x20),
                     CONCAT44(uVar11,*(undefined4 *)(param_1 + 0x28)),
                     *(undefined8 *)(param_1 + 0x30),lVar2,CONCAT44(uVar13,uVar8),
                     *(undefined8 *)(param_1 + 0x48));
    lVar2 = *(longlong *)(param_1 + 0x38);
    if (lVar2 != 0) {
      uVar9 = *(undefined4 *)(lVar2 + 0x20);
    }
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x4c1,
                     L"== CRASH == [%s], %s; failed to compose change weapon appearance ok packet, "
                     ,L"cache callback",L"ChangeWeaponAppearanceSync::sendOk",
                     L"pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X"
                     ,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),lVar2,uVar9,*(undefined8 *)(param_1 + 0x48));
  }
  else {
    lVar2 = *(longlong *)(param_1 + 0x18);
    if (lVar2 != 0) {
      FUN_7ff674143c80(lVar5,*(undefined8 *)(lVar2 + 0x108),*(undefined8 *)(lVar2 + 0x120));
      local_res8 = lVar5;
      (*(code *)0x7ffddd12d780)(lVar2 + 0x18);
      FUN_7ff6741349a0(lVar2,&local_res8);
      (*(code *)0x7ffddd12d880)(lVar2 + 0x18);
    }
  }
LAB_7ff67411b59c:
  FUN_7ff674132010(&local_38);
  return;
}



// ===== sub_9B5D0  ChangeWeaponAppearanceSync__sendFail  size=728 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void ChangeWeaponAppearanceSync__sendFail(longlong param_1,short param_2)

{
  longlong lVar1;
  char cVar2;
  short sVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined1 auStack_188 [32];
  wchar_t *local_168;
  wchar_t *local_160;
  undefined8 local_158;
  undefined8 local_150;
  longlong local_148;
  longlong local_140;
  undefined8 local_138;
  undefined8 local_130;
  undefined8 local_128;
  undefined4 local_118 [2];
  undefined **local_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined *local_f0;
  undefined2 local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined *local_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined4 local_94;
  undefined4 local_30;
  ulonglong local_28;
  
  local_128 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_188;
  uVar5 = 0;
  local_108 = 0;
  local_110 = (undefined **)0x0;
  local_100 = 0;
  local_f8 = 0;
  local_f0 = &DAT_7ff6741df6a8;
  local_e0 = 0;
  local_d8 = 0;
  local_c8 = 0;
  local_c0 = 0;
  local_d0 = &DAT_7ff67419e9b0;
  local_94 = 0xffffffff;
  local_30 = 0xffffffff;
  local_118[0] = 0;
  local_e8 = 0x106;
  FUN_7ff674096fd0(&local_d0,"hiqECQqqcbQ;",2);
  local_110 = &local_f0;
  FUN_7ff674132240(&local_110,&local_d0);
  sVar3 = FUN_7ff674097190(local_118,2,*(undefined8 *)(param_1 + 0x48),(int)param_2);
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (sVar3 == 0) {
    if (lVar1 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(lVar1 + 0x20);
    }
    local_130 = *(undefined8 *)(param_1 + 0x48);
    local_138 = CONCAT44(local_138._4_4_,uVar4);
    local_148 = *(undefined8 *)(param_1 + 0x30);
    local_150 = CONCAT44(local_150._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_158 = *(undefined8 *)(param_1 + 0x20);
    local_160 = L"ChangeWeaponAppearanceSync::sendFail";
    local_168 = L"cache callback";
    local_140 = lVar1;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x4d2,
                     L"== CRASH == [%s], %s; failed to compose change weapon appearance fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X"
                    );
    local_148 = *(longlong *)(param_1 + 0x38);
    if (local_148 != 0) {
      uVar5 = *(undefined4 *)(local_148 + 0x20);
    }
    local_138 = *(undefined8 *)(param_1 + 0x48);
    local_140 = CONCAT44(local_140._4_4_,uVar5);
    local_150 = *(undefined8 *)(param_1 + 0x30);
    local_158 = CONCAT44(local_158._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_160 = *(wchar_t **)(param_1 + 0x20);
    local_168 = L"ChangeWeaponAppearanceSync::sendFail";
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x4d2,
                     L"== CRASH == [%s], %s; failed to compose change weapon appearance fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X"
                     ,L"cache callback");
  }
  else if ((lVar1 == 0) || (cVar2 = FUN_7ff67410d340(lVar1,local_118), cVar2 == '\0')) {
    local_140 = *(longlong *)(param_1 + 0x38);
    if (local_140 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(local_140 + 0x20);
    }
    local_130 = *(undefined8 *)(param_1 + 0x48);
    local_138 = CONCAT44(local_138._4_4_,uVar4);
    local_148 = *(undefined8 *)(param_1 + 0x30);
    local_150 = CONCAT44(local_150._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_158 = *(undefined8 *)(param_1 + 0x20);
    local_160 = L"ChangeWeaponAppearanceSync::sendFail";
    local_168 = L"cache callback";
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x4d8,
                     L"== CRASH == [%s], %s; failed to compose change weapon appearance fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X"
                    );
    local_148 = *(longlong *)(param_1 + 0x38);
    if (local_148 != 0) {
      uVar5 = *(undefined4 *)(local_148 + 0x20);
    }
    local_138 = *(undefined8 *)(param_1 + 0x48);
    local_140 = CONCAT44(local_140._4_4_,uVar5);
    local_150 = *(undefined8 *)(param_1 + 0x30);
    local_158 = CONCAT44(local_158._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_160 = *(wchar_t **)(param_1 + 0x20);
    local_168 = L"ChangeWeaponAppearanceSync::sendFail";
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x4d8,
                     L"== CRASH == [%s], %s; failed to compose change weapon appearance fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X"
                     ,L"cache callback");
  }
  else {
    if (local_110 != (undefined **)0x0) {
      (**(code **)(*local_110 + 8))(local_110,local_108);
    }
    FUN_7ff67410e2e0(param_1,&local_110);
  }
  FUN_7ff674132010(&local_110);
  return;
}



// ===== sub_9B8E0  TakeRankingRewardSync__HandlePropertyTransactionSyncSuccess  size=312 =====

void TakeRankingRewardSync__HandlePropertyTransactionSyncSuccess(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 local_res8 [2];
  
  uVar3 = 0;
  local_res8[0] = 0;
  cVar2 = CacheDB__FinishToTakeSeasonContentsRankingReward
                    (local_res8,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30));
  if (cVar2 != '\0') {
    FUN_7ff67411bb20(param_1);
    return;
  }
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (lVar1 != 0) {
    uVar3 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x50a,
                   L"[%s], %s; failed to finish to take season contents ranking reward, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, seasonContentsRankingRewardId:0x%I64X, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardType:%d, rankingPerJob:%d, rewardDataId:%d, rewardMoney:%d, rewardExp:%d"
                   ,L"cache callback",L"TakeRankingRewardSync::HandlePropertyTransactionSyncSuccess"
                   ,local_res8[0],*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                   *(undefined8 *)(param_1 + 0x30),(int)*(char *)(param_1 + 0x50),
                   (int)*(short *)(param_1 + 0x52),(int)*(short *)(param_1 + 0x54),
                   (int)*(char *)(param_1 + 0x56),*(undefined4 *)(param_1 + 0x58),
                   *(undefined4 *)(param_1 + 0x5c),*(undefined4 *)(param_1 + 0x60),
                   *(undefined4 *)(param_1 + 100));
  TakeRankingRewardSync__sendFail(param_1,0x5e);
  return;
}



// ===== sub_9BA20  TakeRankingRewardSync__HandlePropertyTransactionSyncFailure  size=243 =====

void TakeRankingRewardSync__HandlePropertyTransactionSyncFailure(longlong param_1)

{
  longlong lVar1;
  undefined4 uVar2;
  
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (lVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x517,
                   L"[%s], %s; failed to sync take ranking reward, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, seasonContentsRankingRewardId:0x%I64X, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardType:%d, rankingPerJob:%d, rewardDataId:%d, rewardMoney:%d, rewardExp:%d"
                   ,L"cache callback",L"TakeRankingRewardSync::HandlePropertyTransactionSyncFailure"
                   ,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x30),lVar1,uVar2,*(undefined8 *)(param_1 + 0x48),
                   *(undefined8 *)(param_1 + 0x30),(int)*(char *)(param_1 + 0x50),
                   (int)*(short *)(param_1 + 0x52),(int)*(short *)(param_1 + 0x54),
                   (int)*(char *)(param_1 + 0x56),*(undefined4 *)(param_1 + 0x58),
                   *(undefined4 *)(param_1 + 0x5c),*(undefined4 *)(param_1 + 0x60),
                   *(undefined4 *)(param_1 + 100));
  TakeRankingRewardSync__sendFail(param_1,0x5f);
  return;
}



// ===== sub_9C1E0  TakeRankingRewardSync__sendFail  size=1133 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void TakeRankingRewardSync__sendFail(longlong param_1,short param_2)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined1 auStack_1d8 [32];
  wchar_t *local_1b8;
  wchar_t *local_1b0;
  undefined8 local_1a8;
  undefined8 local_1a0;
  longlong local_198;
  longlong local_190;
  undefined8 local_188;
  undefined8 local_180;
  undefined8 local_178;
  int local_170;
  int local_168;
  int local_160;
  int local_158;
  undefined4 local_150;
  undefined4 local_148;
  undefined4 local_140;
  undefined4 local_138;
  undefined8 local_128;
  undefined4 local_118 [2];
  undefined **local_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined *local_f0;
  undefined2 local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined *local_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined4 local_94;
  undefined4 local_30;
  ulonglong local_28;
  
  local_128 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_1d8;
  uVar3 = 0;
  local_108 = 0;
  local_110 = (undefined **)0x0;
  local_100 = 0;
  local_f8 = 0;
  local_f0 = &DAT_7ff6741df6a8;
  local_e0 = 0;
  local_d8 = 0;
  local_c8 = 0;
  local_c0 = 0;
  local_d0 = &DAT_7ff67419e9b0;
  local_94 = 0xffffffff;
  local_30 = 0xffffffff;
  local_118[0] = 0;
  local_e8 = 0x10f;
  FUN_7ff674096fd0(&local_d0,"hiqqchhQiiiiECQqqcbQ;",2);
  local_110 = &local_f0;
  FUN_7ff674132240(&local_110,&local_d0);
  local_178 = CONCAT44(local_178._4_4_,(int)param_2);
  local_180 = CONCAT44(local_180._4_4_,*(undefined4 *)(param_1 + 100));
  local_188 = CONCAT44(local_188._4_4_,*(undefined4 *)(param_1 + 0x60));
  local_190 = CONCAT44(local_190._4_4_,*(undefined4 *)(param_1 + 0x5c));
  local_198 = CONCAT44(local_198._4_4_,*(undefined4 *)(param_1 + 0x58));
  local_1a0 = CONCAT44(local_1a0._4_4_,(int)*(char *)(param_1 + 0x56));
  local_1a8 = CONCAT44(local_1a8._4_4_,(int)*(short *)(param_1 + 0x54));
  local_1b0 = (wchar_t *)CONCAT44(local_1b0._4_4_,(int)*(short *)(param_1 + 0x52));
  local_1b8 = (wchar_t *)CONCAT44(local_1b8._4_4_,(int)*(char *)(param_1 + 0x50));
  sVar2 = FUN_7ff674097190(local_118,0xb,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x20));
  if (sVar2 == 0) {
    local_190 = *(longlong *)(param_1 + 0x38);
    if (local_190 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(local_190 + 0x20);
    }
    local_198 = *(undefined8 *)(param_1 + 0x30);
    local_158 = (int)*(char *)(param_1 + 0x56);
    local_160 = (int)*(short *)(param_1 + 0x54);
    local_168 = (int)*(short *)(param_1 + 0x52);
    local_170 = (int)*(char *)(param_1 + 0x50);
    local_138 = *(undefined4 *)(param_1 + 100);
    local_140 = *(undefined4 *)(param_1 + 0x60);
    local_148 = *(undefined4 *)(param_1 + 0x5c);
    local_150 = *(undefined4 *)(param_1 + 0x58);
    local_180 = *(undefined8 *)(param_1 + 0x48);
    local_188 = CONCAT44(local_188._4_4_,uVar4);
    local_1a0 = CONCAT44(local_1a0._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_1a8 = *(undefined8 *)(param_1 + 0x20);
    local_1b0 = L"TakeRankingRewardSync::sendFail";
    local_1b8 = L"cache callback";
    local_178 = local_198;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x561,
                     L"== CRASH == [%s], %s; failed to compose take ranking reward fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, seasonContentsRankingRewardId:0x%I64X, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardType:%d, rankingPerJob:%d, rewardDataId:%d, rewardMoney:%d, rewardExp:%d"
                    );
    local_198 = *(longlong *)(param_1 + 0x38);
    if (local_198 != 0) {
      uVar3 = *(undefined4 *)(local_198 + 0x20);
    }
    local_1a0 = *(undefined8 *)(param_1 + 0x30);
    local_160 = (int)*(char *)(param_1 + 0x56);
    local_168 = (int)*(short *)(param_1 + 0x54);
    local_170 = (int)*(short *)(param_1 + 0x52);
    local_140 = *(undefined4 *)(param_1 + 100);
    local_148 = *(undefined4 *)(param_1 + 0x60);
    local_150 = *(undefined4 *)(param_1 + 0x5c);
    local_158 = *(undefined4 *)(param_1 + 0x58);
    local_178 = CONCAT44(local_178._4_4_,(int)*(char *)(param_1 + 0x50));
    local_188 = *(undefined8 *)(param_1 + 0x48);
    local_190 = CONCAT44(local_190._4_4_,uVar3);
    local_1a8 = CONCAT44(local_1a8._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_1b0 = *(wchar_t **)(param_1 + 0x20);
    local_1b8 = L"TakeRankingRewardSync::sendFail";
    local_180 = local_1a0;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x561,
                     L"== CRASH == [%s], %s; failed to compose take ranking reward fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, seasonContentsRankingRewardId:0x%I64X, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardType:%d, rankingPerJob:%d, rewardDataId:%d, rewardMoney:%d, rewardExp:%d"
                     ,L"cache callback");
  }
  else if ((*(longlong *)(param_1 + 0x38) == 0) ||
          (cVar1 = FUN_7ff67410d340(*(longlong *)(param_1 + 0x38),local_118), cVar1 == '\0')) {
    local_190 = *(longlong *)(param_1 + 0x38);
    if (local_190 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(local_190 + 0x20);
    }
    local_198 = *(undefined8 *)(param_1 + 0x30);
    local_158 = (int)*(char *)(param_1 + 0x56);
    local_160 = (int)*(short *)(param_1 + 0x54);
    local_168 = (int)*(short *)(param_1 + 0x52);
    local_170 = (int)*(char *)(param_1 + 0x50);
    local_138 = *(undefined4 *)(param_1 + 100);
    local_140 = *(undefined4 *)(param_1 + 0x60);
    local_148 = *(undefined4 *)(param_1 + 0x5c);
    local_150 = *(undefined4 *)(param_1 + 0x58);
    local_180 = *(undefined8 *)(param_1 + 0x48);
    local_188 = CONCAT44(local_188._4_4_,uVar4);
    local_1a0 = CONCAT44(local_1a0._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_1a8 = *(undefined8 *)(param_1 + 0x20);
    local_1b0 = L"TakeRankingRewardSync::sendFail";
    local_1b8 = L"cache callback";
    local_178 = local_198;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x567,
                     L"== CRASH == [%s], %s; failed to compose make mileage deposit fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, seasonContentsRankingRewardId:0x%I64X, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardType:%d, rankingPerJob:%d, rewardDataId:%d, rewardMoney:%d, rewardExp:%d"
                    );
    local_198 = *(longlong *)(param_1 + 0x38);
    if (local_198 != 0) {
      uVar3 = *(undefined4 *)(local_198 + 0x20);
    }
    local_1a0 = *(undefined8 *)(param_1 + 0x30);
    local_160 = (int)*(char *)(param_1 + 0x56);
    local_168 = (int)*(short *)(param_1 + 0x54);
    local_170 = (int)*(short *)(param_1 + 0x52);
    local_140 = *(undefined4 *)(param_1 + 100);
    local_148 = *(undefined4 *)(param_1 + 0x60);
    local_150 = *(undefined4 *)(param_1 + 0x5c);
    local_158 = *(undefined4 *)(param_1 + 0x58);
    local_178 = CONCAT44(local_178._4_4_,(int)*(char *)(param_1 + 0x50));
    local_188 = *(undefined8 *)(param_1 + 0x48);
    local_190 = CONCAT44(local_190._4_4_,uVar3);
    local_1a8 = CONCAT44(local_1a8._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_1b0 = *(wchar_t **)(param_1 + 0x20);
    local_1b8 = L"TakeRankingRewardSync::sendFail";
    local_180 = local_1a0;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x567,
                     L"== CRASH == [%s], %s; failed to compose make mileage deposit fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, seasonContentsRankingRewardId:0x%I64X, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardType:%d, rankingPerJob:%d, rewardDataId:%d, rewardMoney:%d, rewardExp:%d"
                     ,L"cache callback");
  }
  else {
    if (local_110 != (undefined **)0x0) {
      (**(code **)(*local_110 + 8))(local_110,local_108);
    }
    FUN_7ff67410e2e0(param_1,&local_110);
  }
  FUN_7ff674132010(&local_110);
  return;
}



// ===== sub_9C680  TakeDuelBotTrainingRoomRewardSync__HandlePropertyTransactionSyncSuccess  size=278 =====

void TakeDuelBotTrainingRoomRewardSync__HandlePropertyTransactionSyncSuccess(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 local_res8 [2];
  
  uVar3 = 0;
  local_res8[0] = 0;
  cVar2 = CacheDB__FinishToTakeDuelBotTrainingRoomReward
                    (local_res8,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28));
  if (cVar2 != '\0') {
    TakeDuelBotTrainingRoomRewardSync__sendOk(param_1);
    return;
  }
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (lVar1 != 0) {
    uVar3 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x594,
                   L"[%s], %s; failed to finish to take duelbot training room reward, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, transactionId:0x%I64X, duelBotTrainingRoomVersion:%d, duelBotJob:%d, duelBotGrade:%d, duelBotReward:%d, rewardExp:%d "
                   ,L"cache callback",
                   L"TakeDuelBotTrainingRoomRewardSync::HandlePropertyTransactionSyncSuccess",
                   local_res8[0],*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x50),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                   *(undefined8 *)(param_1 + 0x50),(int)*(short *)(param_1 + 0x58),
                   (int)*(short *)(param_1 + 0x5a),(int)*(short *)(param_1 + 0x5c),
                   (int)*(char *)(param_1 + 0x5e),*(undefined4 *)(param_1 + 0x60));
  TakeDuelBotTrainingRoomRewardSync__sendFail(param_1,0x5e);
  return;
}



// ===== sub_9C7A0  TakeDuelBotTrainingRoomRewardSync__HandlePropertyTransactionSyncFailure  size=213 =====

void TakeDuelBotTrainingRoomRewardSync__HandlePropertyTransactionSyncFailure(longlong param_1)

{
  longlong lVar1;
  undefined4 uVar2;
  
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (lVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x5a1,
                   L"[%s], %s; failed to sync take duelbot training room reward, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, transactionId:0x%I64X, duelBotTrainingRoomVersion:%d, duelBotJob:%d, duelBotGrade:%d, duelBotReward:%d, rewardExp:%d "
                   ,L"cache callback",
                   L"TakeDuelBotTrainingRoomRewardSync::HandlePropertyTransactionSyncFailure",
                   *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x50),lVar1,uVar2,*(undefined8 *)(param_1 + 0x48),
                   *(undefined8 *)(param_1 + 0x50),(int)*(short *)(param_1 + 0x58),
                   (int)*(short *)(param_1 + 0x5a),(int)*(short *)(param_1 + 0x5c),
                   (int)*(char *)(param_1 + 0x5e),*(undefined4 *)(param_1 + 0x60));
  TakeDuelBotTrainingRoomRewardSync__sendFail(param_1,0x5f);
  return;
}



// ===== sub_9C880  TakeDuelBotTrainingRoomRewardSync__sendOk  size=1514 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void TakeDuelBotTrainingRoomRewardSync__sendOk(longlong param_1)

{
  short sVar1;
  longlong lVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  longlong lVar6;
  undefined1 auStack_198 [32];
  wchar_t *local_178;
  wchar_t *local_170;
  undefined8 local_168;
  undefined8 local_160;
  longlong local_158;
  longlong local_150;
  undefined8 local_148;
  undefined8 local_140;
  undefined8 local_138;
  int local_130;
  int local_128;
  int local_120;
  int local_118;
  undefined4 local_110;
  undefined8 local_108;
  undefined2 *local_100;
  longlong local_f8;
  longlong local_f0;
  longlong local_e8 [2];
  undefined *local_d8;
  undefined8 local_d0;
  undefined8 local_c8;
  undefined8 auStack_c0 [3];
  int aiStack_a8 [10];
  int aiStack_80 [18];
  int local_38;
  ulonglong local_28;
  
  local_e8[1] = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_198;
  uVar3 = 0;
  local_100 = (undefined2 *)0x0;
  local_108 = 0;
  local_f8 = 0;
  local_f0 = 0;
  local_d8 = &DAT_7ff67417a430;
  local_d0 = 0;
  local_c8 = 0;
  FUN_7ff674096fd0(local_e8 + 2,"hqqhhhciCqq;",0);
  local_d8 = &DAT_7ff67419e9b0;
  aiStack_a8[3] = -1;
  local_38 = -1;
  lVar2 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
  local_100 = (undefined2 *)(lVar2 + 0x20);
  *local_100 = 2;
  local_148 = CONCAT44(local_148._4_4_,*(undefined4 *)(param_1 + 0x60));
  local_150 = CONCAT44(local_150._4_4_,(int)*(char *)(param_1 + 0x5e));
  local_158 = CONCAT44(local_158._4_4_,(int)*(short *)(param_1 + 0x5c));
  local_160 = CONCAT44(local_160._4_4_,(int)*(short *)(param_1 + 0x5a));
  local_168 = CONCAT44(local_168._4_4_,(int)*(short *)(param_1 + 0x58));
  local_170 = *(wchar_t **)(param_1 + 0x20);
  local_178 = *(wchar_t **)(param_1 + 0x48);
  local_f8 = lVar2;
  local_f0 = lVar2;
  sVar1 = FUN_7ff6741323c0(&local_108,local_e8 + 2,8,0x121);
  if (sVar1 == 0) {
    local_150 = *(longlong *)(param_1 + 0x38);
    if (local_150 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(local_150 + 0x20);
    }
    local_158 = *(undefined8 *)(param_1 + 0x50);
    local_118 = (int)*(char *)(param_1 + 0x5e);
    local_120 = (int)*(short *)(param_1 + 0x5c);
    local_128 = (int)*(short *)(param_1 + 0x5a);
    local_130 = (int)*(short *)(param_1 + 0x58);
    local_110 = *(undefined4 *)(param_1 + 0x60);
    local_140 = *(undefined8 *)(param_1 + 0x48);
    local_148 = CONCAT44(local_148._4_4_,uVar4);
    local_160 = CONCAT44(local_160._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_168 = *(undefined8 *)(param_1 + 0x20);
    local_170 = L"TakeDuelBotTrainingRoomRewardSync::sendOk";
    local_178 = L"cache callback";
    local_138 = local_158;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x5bc,
                     L"== CRASH == [%s], %s; failed to compose take duelbot training room reward ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, transactionId:0x%I64X, duelBotTrainingRoomVersion:%d, duelBotJob:%d, duelBotGrade:%d, duelBotReward:%d, rewardExp:%d "
                    );
    local_158 = *(longlong *)(param_1 + 0x38);
    if (local_158 != 0) {
      uVar3 = *(undefined4 *)(local_158 + 0x20);
    }
    local_160 = *(undefined8 *)(param_1 + 0x50);
    local_120 = (int)*(char *)(param_1 + 0x5e);
    local_128 = (int)*(short *)(param_1 + 0x5c);
    local_130 = (int)*(short *)(param_1 + 0x5a);
    local_118 = *(undefined4 *)(param_1 + 0x60);
    local_138 = CONCAT44(local_138._4_4_,(int)*(short *)(param_1 + 0x58));
    local_148 = *(undefined8 *)(param_1 + 0x48);
    local_150 = CONCAT44(local_150._4_4_,uVar3);
    local_168 = CONCAT44(local_168._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_170 = *(wchar_t **)(param_1 + 0x20);
    local_178 = L"TakeDuelBotTrainingRoomRewardSync::sendOk";
    local_140 = local_160;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x5bc,
                     L"== CRASH == [%s], %s; failed to compose take duelbot training room reward ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, transactionId:0x%I64X, duelBotTrainingRoomVersion:%d, duelBotJob:%d, duelBotGrade:%d, duelBotReward:%d, rewardExp:%d "
                     ,L"cache callback");
  }
  else {
    FUN_7ff67413a200(local_e8 + 2,&local_108);
    iVar5 = 0;
    lVar6 = *(longlong *)(param_1 + 0x38);
    if (0 < *(int *)(lVar6 + 0x20)) {
      do {
        if (((iVar5 < 0) || (*(int *)(lVar6 + 0x20) <= iVar5)) ||
           (lVar6 = (longlong)iVar5 * 0x70 + *(longlong *)(lVar6 + 0x18), lVar6 == 0)) {
          local_150 = *(longlong *)(param_1 + 0x38);
          if (local_150 == 0) {
            uVar4 = 0;
          }
          else {
            uVar4 = *(undefined4 *)(local_150 + 0x20);
          }
          local_158 = *(undefined8 *)(param_1 + 0x50);
          local_118 = (int)*(char *)(param_1 + 0x5e);
          local_120 = (int)*(short *)(param_1 + 0x5c);
          local_128 = (int)*(short *)(param_1 + 0x5a);
          local_130 = (int)*(short *)(param_1 + 0x58);
          local_110 = *(undefined4 *)(param_1 + 0x60);
          local_140 = *(undefined8 *)(param_1 + 0x48);
          local_148 = CONCAT44(local_148._4_4_,uVar4);
          local_160 = CONCAT44(local_160._4_4_,*(undefined4 *)(param_1 + 0x28));
          local_168 = *(undefined8 *)(param_1 + 0x20);
          local_170 = L"TakeDuelBotTrainingRoomRewardSync::sendOk";
          local_178 = L"cache callback";
          local_138 = local_158;
          FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x5c6,
                           L"== CRASH == [%s], %s; sync result not found, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, transactionId:0x%I64X, duelBotTrainingRoomVersion:%d, duelBotJob:%d, duelBotGrade:%d, duelBotReward:%d, rewardExp:%d "
                          );
          local_158 = *(longlong *)(param_1 + 0x38);
          if (local_158 != 0) {
            uVar3 = *(undefined4 *)(local_158 + 0x20);
          }
          local_160 = *(undefined8 *)(param_1 + 0x50);
          local_120 = (int)*(char *)(param_1 + 0x5e);
          local_128 = (int)*(short *)(param_1 + 0x5c);
          local_130 = (int)*(short *)(param_1 + 0x5a);
          local_118 = *(undefined4 *)(param_1 + 0x60);
          local_138 = CONCAT44(local_138._4_4_,(int)*(short *)(param_1 + 0x58));
          local_148 = *(undefined8 *)(param_1 + 0x48);
          local_150 = CONCAT44(local_150._4_4_,uVar3);
          local_168 = CONCAT44(local_168._4_4_,*(undefined4 *)(param_1 + 0x28));
          local_170 = *(wchar_t **)(param_1 + 0x20);
          local_178 = L"TakeDuelBotTrainingRoomRewardSync::sendOk";
          local_140 = local_160;
          FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x5c6,
                           L"== CRASH == [%s], %s; sync result not found, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, transactionId:0x%I64X, duelBotTrainingRoomVersion:%d, duelBotJob:%d, duelBotGrade:%d, duelBotReward:%d, rewardExp:%d "
                           ,L"cache callback");
          goto LAB_7ff67411ce38;
        }
        local_178 = *(wchar_t **)(lVar6 + 0x10);
        sVar1 = FUN_7ff6741323c0(&local_108,local_e8 + 2,2,*(undefined8 *)(lVar6 + 8));
        if (sVar1 == 0) {
          local_150 = *(longlong *)(param_1 + 0x38);
          if (local_150 == 0) {
            uVar4 = 0;
          }
          else {
            uVar4 = *(undefined4 *)(local_150 + 0x20);
          }
          local_158 = *(undefined8 *)(param_1 + 0x50);
          local_118 = (int)*(char *)(param_1 + 0x5e);
          local_120 = (int)*(short *)(param_1 + 0x5c);
          local_128 = (int)*(short *)(param_1 + 0x5a);
          local_130 = (int)*(short *)(param_1 + 0x58);
          local_110 = *(undefined4 *)(param_1 + 0x60);
          local_140 = *(undefined8 *)(param_1 + 0x48);
          local_148 = CONCAT44(local_148._4_4_,uVar4);
          local_160 = CONCAT44(local_160._4_4_,*(undefined4 *)(param_1 + 0x28));
          local_168 = *(undefined8 *)(param_1 + 0x20);
          local_170 = L"TakeDuelBotTrainingRoomRewardSync::sendOk";
          local_178 = L"cache callback";
          local_138 = local_158;
          FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x5cb,
                           L"== CRASH == [%s], %s; failed to compose take duelbot training room reward packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, transactionId:0x%I64X, duelBotTrainingRoomVersion:%d, duelBotJob:%d, duelBotGrade:%d, duelBotReward:%d, rewardExp:%d "
                          );
          local_158 = *(longlong *)(param_1 + 0x38);
          if (local_158 != 0) {
            uVar3 = *(undefined4 *)(local_158 + 0x20);
          }
          local_160 = *(undefined8 *)(param_1 + 0x50);
          local_120 = (int)*(char *)(param_1 + 0x5e);
          local_128 = (int)*(short *)(param_1 + 0x5c);
          local_130 = (int)*(short *)(param_1 + 0x5a);
          local_118 = *(undefined4 *)(param_1 + 0x60);
          local_138 = CONCAT44(local_138._4_4_,(int)*(short *)(param_1 + 0x58));
          local_148 = *(undefined8 *)(param_1 + 0x48);
          local_150 = CONCAT44(local_150._4_4_,uVar3);
          local_168 = CONCAT44(local_168._4_4_,*(undefined4 *)(param_1 + 0x28));
          local_170 = *(wchar_t **)(param_1 + 0x20);
          local_178 = L"TakeDuelBotTrainingRoomRewardSync::sendOk";
          local_140 = local_160;
          FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x5cb,
                           L"== CRASH == [%s], %s; failed to compose take duelbot training room reward packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, transactionId:0x%I64X, duelBotTrainingRoomVersion:%d, duelBotJob:%d, duelBotGrade:%d, duelBotReward:%d, rewardExp:%d "
                           ,L"cache callback");
          goto LAB_7ff67411ce38;
        }
        if (local_38 < 0) {
          local_c8 = CONCAT44(aiStack_a8[aiStack_a8[3]] + 1,(undefined4)local_c8);
        }
        else {
          aiStack_80[(longlong)local_38 * 8] = aiStack_a8[aiStack_a8[3]] + 1;
        }
        *(short *)auStack_c0[aiStack_a8[3]] = *(short *)auStack_c0[aiStack_a8[3]] + 1;
        iVar5 = iVar5 + 1;
        lVar6 = *(longlong *)(param_1 + 0x38);
      } while (iVar5 < *(int *)(lVar6 + 0x20));
    }
    FUN_7ff67413a4d0(local_e8 + 2);
    lVar6 = *(longlong *)(param_1 + 0x18);
    if (lVar6 != 0) {
      FUN_7ff674143c80(lVar2,*(undefined8 *)(lVar6 + 0x108),*(undefined8 *)(lVar6 + 0x120));
      local_e8[0] = lVar2;
      (*(code *)0x7ffddd12d780)(lVar6 + 0x18);
      FUN_7ff6741349a0(lVar6,local_e8);
      (*(code *)0x7ffddd12d880)(lVar6 + 0x18);
    }
  }
LAB_7ff67411ce38:
  FUN_7ff674132010(&local_108);
  return;
}



// ===== sub_9CE70  TakeDuelBotTrainingRoomRewardSync__sendFail  size=992 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void TakeDuelBotTrainingRoomRewardSync__sendFail(longlong param_1,short param_2)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined1 auStack_1b8 [32];
  wchar_t *local_198;
  wchar_t *local_190;
  undefined8 local_188;
  undefined8 local_180;
  longlong local_178;
  longlong local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 local_158;
  int local_150;
  int local_148;
  int local_140;
  int local_138;
  undefined4 local_130;
  undefined8 local_128;
  undefined4 local_118 [2];
  undefined **local_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined *local_f0;
  undefined2 local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined *local_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined4 local_94;
  undefined4 local_30;
  ulonglong local_28;
  
  local_128 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_1b8;
  uVar3 = 0;
  local_108 = 0;
  local_110 = (undefined **)0x0;
  local_100 = 0;
  local_f8 = 0;
  local_f0 = &DAT_7ff6741df6a8;
  local_e0 = 0;
  local_d8 = 0;
  local_c8 = 0;
  local_c0 = 0;
  local_d0 = &DAT_7ff67419e9b0;
  local_94 = 0xffffffff;
  local_30 = 0xffffffff;
  local_118[0] = 0;
  local_e8 = 0x122;
  FUN_7ff674096fd0(&local_d0,"hiqqhhhciECQqqcbQ;",2);
  local_110 = &local_f0;
  FUN_7ff674132240(&local_110,&local_d0);
  local_170 = CONCAT44(local_170._4_4_,(int)param_2);
  local_178 = CONCAT44(local_178._4_4_,*(undefined4 *)(param_1 + 0x60));
  local_180 = CONCAT44(local_180._4_4_,(int)*(char *)(param_1 + 0x5e));
  local_188 = CONCAT44(local_188._4_4_,(int)*(short *)(param_1 + 0x5c));
  local_190 = (wchar_t *)CONCAT44(local_190._4_4_,(int)*(short *)(param_1 + 0x5a));
  local_198 = (wchar_t *)CONCAT44(local_198._4_4_,(int)*(short *)(param_1 + 0x58));
  sVar2 = FUN_7ff674097190(local_118,8,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x20));
  if (sVar2 == 0) {
    local_170 = *(longlong *)(param_1 + 0x38);
    if (local_170 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(local_170 + 0x20);
    }
    local_178 = *(undefined8 *)(param_1 + 0x50);
    local_138 = (int)*(char *)(param_1 + 0x5e);
    local_140 = (int)*(short *)(param_1 + 0x5c);
    local_148 = (int)*(short *)(param_1 + 0x5a);
    local_150 = (int)*(short *)(param_1 + 0x58);
    local_130 = *(undefined4 *)(param_1 + 0x60);
    local_160 = *(undefined8 *)(param_1 + 0x48);
    local_168 = CONCAT44(local_168._4_4_,uVar4);
    local_180 = CONCAT44(local_180._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_188 = *(undefined8 *)(param_1 + 0x20);
    local_190 = L"TakeDuelBotTrainingRoomRewardSync::sendFail";
    local_198 = L"cache callback";
    local_158 = local_178;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x5e9,
                     L"== CRASH == [%s], %s; failed to compose take duelbot training room reward fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, transactionId:0x%I64X, duelBotTrainingRoomVersion:%d, duelBotJob:%d, duelBotGrade:%d, duelBotReward:%d, rewardExp:%d "
                    );
    local_178 = *(longlong *)(param_1 + 0x38);
    if (local_178 != 0) {
      uVar3 = *(undefined4 *)(local_178 + 0x20);
    }
    local_180 = *(undefined8 *)(param_1 + 0x50);
    local_140 = (int)*(char *)(param_1 + 0x5e);
    local_148 = (int)*(short *)(param_1 + 0x5c);
    local_150 = (int)*(short *)(param_1 + 0x5a);
    local_138 = *(undefined4 *)(param_1 + 0x60);
    local_158 = CONCAT44(local_158._4_4_,(int)*(short *)(param_1 + 0x58));
    local_168 = *(undefined8 *)(param_1 + 0x48);
    local_170 = CONCAT44(local_170._4_4_,uVar3);
    local_188 = CONCAT44(local_188._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_190 = *(wchar_t **)(param_1 + 0x20);
    local_198 = L"TakeDuelBotTrainingRoomRewardSync::sendFail";
    local_160 = local_180;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x5e9,
                     L"== CRASH == [%s], %s; failed to compose take duelbot training room reward fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, transactionId:0x%I64X, duelBotTrainingRoomVersion:%d, duelBotJob:%d, duelBotGrade:%d, duelBotReward:%d, rewardExp:%d "
                     ,L"cache callback");
  }
  else if ((*(longlong *)(param_1 + 0x38) == 0) ||
          (cVar1 = FUN_7ff67410d340(*(longlong *)(param_1 + 0x38),local_118), cVar1 == '\0')) {
    local_170 = *(longlong *)(param_1 + 0x38);
    if (local_170 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(local_170 + 0x20);
    }
    local_178 = *(undefined8 *)(param_1 + 0x50);
    local_138 = (int)*(char *)(param_1 + 0x5e);
    local_140 = (int)*(short *)(param_1 + 0x5c);
    local_148 = (int)*(short *)(param_1 + 0x5a);
    local_150 = (int)*(short *)(param_1 + 0x58);
    local_130 = *(undefined4 *)(param_1 + 0x60);
    local_160 = *(undefined8 *)(param_1 + 0x48);
    local_168 = CONCAT44(local_168._4_4_,uVar4);
    local_180 = CONCAT44(local_180._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_188 = *(undefined8 *)(param_1 + 0x20);
    local_190 = L"TakeDuelBotTrainingRoomRewardSync::sendFail";
    local_198 = L"cache callback";
    local_158 = local_178;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x5ef,
                     L"== CRASH == [%s], %s; failed to compose make mileage deposit fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, transactionId:0x%I64X, duelBotTrainingRoomVersion:%d, duelBotJob:%d, duelBotGrade:%d, duelBotReward:%d, rewardExp:%d "
                    );
    local_178 = *(longlong *)(param_1 + 0x38);
    if (local_178 != 0) {
      uVar3 = *(undefined4 *)(local_178 + 0x20);
    }
    local_180 = *(undefined8 *)(param_1 + 0x50);
    local_140 = (int)*(char *)(param_1 + 0x5e);
    local_148 = (int)*(short *)(param_1 + 0x5c);
    local_150 = (int)*(short *)(param_1 + 0x5a);
    local_138 = *(undefined4 *)(param_1 + 0x60);
    local_158 = CONCAT44(local_158._4_4_,(int)*(short *)(param_1 + 0x58));
    local_168 = *(undefined8 *)(param_1 + 0x48);
    local_170 = CONCAT44(local_170._4_4_,uVar3);
    local_188 = CONCAT44(local_188._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_190 = *(wchar_t **)(param_1 + 0x20);
    local_198 = L"TakeDuelBotTrainingRoomRewardSync::sendFail";
    local_160 = local_180;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x5ef,
                     L"== CRASH == [%s], %s; failed to compose make mileage deposit fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, transactionId:0x%I64X, duelBotTrainingRoomVersion:%d, duelBotJob:%d, duelBotGrade:%d, duelBotReward:%d, rewardExp:%d "
                     ,L"cache callback");
  }
  else {
    if (local_110 != (undefined **)0x0) {
      (**(code **)(*local_110 + 8))(local_110,local_108);
    }
    FUN_7ff67410e2e0(param_1,&local_110);
  }
  FUN_7ff674132010(&local_110);
  return;
}



// ===== sub_9D280  TakeAchievementRewardSync__HandlePropertyTransactionSyncSuccess  size=241 =====

void TakeAchievementRewardSync__HandlePropertyTransactionSyncSuccess(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 local_res8 [2];
  ulonglong in_stack_ffffffffffffff98;
  
  uVar3 = 0;
  local_res8[0] = 0;
  cVar2 = CacheDB__UpdateToTakeAchievementReward
                    (local_res8,*(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x30),in_stack_ffffffffffffff98 & 0xffffffffffffff00)
  ;
  if (cVar2 != '\0') {
    TakeAchievementRewardSync__sendOk(param_1);
    return;
  }
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (lVar1 != 0) {
    uVar3 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x616,
                   L"[%s], %s; failed to finish to take achievement reward, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, tid:0X%I64X, achievementRewardId:0X%I64X, achievementId:%d, rewardStep:%d"
                   ,L"cache callback",
                   L"TakeAchievementRewardSync::HandlePropertyTransactionSyncSuccess",local_res8[0],
                   *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x30),
                   (int)*(short *)(param_1 + 0x50),(int)*(short *)(param_1 + 0x52));
  TakeAchievementRewardSync__sendFail(param_1,0x5e);
  return;
}



// ===== sub_9D380  TakeAchievementRewardSync__HandlePropertyTransactionSyncFailure  size=155 =====

void TakeAchievementRewardSync__HandlePropertyTransactionSyncFailure(longlong param_1)

{
  longlong lVar1;
  undefined4 uVar2;
  
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (lVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x623,
                   L"[%s], %s; failed to sync take achievement reward, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, tid:0X%I64X, achievementRewardId:0X%I64X, achievementId:%d, rewardStep:%d"
                   ,L"cache callback",
                   L"TakeAchievementRewardSync::HandlePropertyTransactionSyncFailure",
                   *(undefined8 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x30),lVar1,uVar2,*(undefined8 *)(param_1 + 0x30),
                   (int)*(short *)(param_1 + 0x50),(int)*(short *)(param_1 + 0x52));
  TakeAchievementRewardSync__sendFail(param_1,0x5f);
  return;
}



// ===== sub_9D420  TakeAchievementRewardSync__sendOk  size=1267 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void TakeAchievementRewardSync__sendOk(longlong param_1)

{
  short sVar1;
  longlong lVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  longlong lVar6;
  undefined1 auStack_178 [32];
  wchar_t *local_158;
  wchar_t *local_150;
  undefined8 local_148;
  undefined8 local_140;
  longlong local_138;
  longlong local_130;
  undefined8 local_128;
  undefined8 local_120;
  int local_118;
  int local_110;
  undefined8 local_108;
  undefined2 *local_100;
  longlong local_f8;
  longlong local_f0;
  longlong local_e8 [2];
  undefined *local_d8;
  undefined8 local_d0;
  undefined8 local_c8;
  undefined8 auStack_c0 [3];
  int aiStack_a8 [10];
  int aiStack_80 [18];
  int local_38;
  ulonglong local_28;
  
  local_e8[1] = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_178;
  uVar4 = 0;
  local_100 = (undefined2 *)0x0;
  local_108 = 0;
  local_f8 = 0;
  local_f0 = 0;
  local_d8 = &DAT_7ff67417a430;
  local_d0 = 0;
  local_c8 = 0;
  FUN_7ff674096fd0(local_e8 + 2,"hqqqhhCqq;",0);
  local_d8 = &DAT_7ff67419e9b0;
  aiStack_a8[3] = -1;
  local_38 = -1;
  lVar2 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
  local_100 = (undefined2 *)(lVar2 + 0x20);
  *local_100 = 2;
  local_138 = CONCAT44(local_138._4_4_,(int)*(short *)(param_1 + 0x52));
  local_140 = CONCAT44(local_140._4_4_,(int)*(short *)(param_1 + 0x50));
  local_148 = *(undefined8 *)(param_1 + 0x20);
  local_150 = *(wchar_t **)(param_1 + 0x30);
  local_158 = *(wchar_t **)(param_1 + 0x48);
  local_f8 = lVar2;
  local_f0 = lVar2;
  sVar1 = FUN_7ff6741323c0(&local_108,local_e8 + 2,6,0x151);
  if (sVar1 == 0) {
    local_130 = *(longlong *)(param_1 + 0x38);
    if (local_130 == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = *(undefined4 *)(local_130 + 0x20);
    }
    local_138 = *(undefined8 *)(param_1 + 0x30);
    local_110 = (int)*(short *)(param_1 + 0x52);
    local_118 = (int)*(short *)(param_1 + 0x50);
    local_128 = CONCAT44(local_128._4_4_,uVar5);
    local_140 = CONCAT44(local_140._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_148 = *(undefined8 *)(param_1 + 0x20);
    local_150 = L"TakeAchievementRewardSync::sendOk";
    local_158 = L"cache callback";
    local_120 = local_138;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x639,
                     L"== CRASH == [%s], %s; failed to compose take achievement reward ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, tid:0X%I64X, achievementRewardId:0X%I64X, achievementId:%d, rewardStep:%d"
                    );
    local_138 = *(longlong *)(param_1 + 0x38);
    if (local_138 != 0) {
      uVar4 = *(undefined4 *)(local_138 + 0x20);
    }
    local_140 = *(undefined8 *)(param_1 + 0x30);
    local_118 = (int)*(short *)(param_1 + 0x52);
    local_120 = CONCAT44(local_120._4_4_,(int)*(short *)(param_1 + 0x50));
    local_130 = CONCAT44(local_130._4_4_,uVar4);
    local_148 = CONCAT44(local_148._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_150 = *(wchar_t **)(param_1 + 0x20);
    local_158 = L"TakeAchievementRewardSync::sendOk";
    local_128 = local_140;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x639,
                     L"== CRASH == [%s], %s; failed to compose take achievement reward ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, tid:0X%I64X, achievementRewardId:0X%I64X, achievementId:%d, rewardStep:%d"
                     ,L"cache callback");
  }
  else {
    FUN_7ff67413a200(local_e8 + 2,&local_108);
    iVar3 = 0;
    lVar6 = *(longlong *)(param_1 + 0x38);
    if (0 < *(int *)(lVar6 + 0x20)) {
      do {
        if (((iVar3 < 0) || (*(int *)(lVar6 + 0x20) <= iVar3)) ||
           (lVar6 = (longlong)iVar3 * 0x70 + *(longlong *)(lVar6 + 0x18), lVar6 == 0)) {
          local_130 = *(longlong *)(param_1 + 0x38);
          if (local_130 == 0) {
            uVar5 = 0;
          }
          else {
            uVar5 = *(undefined4 *)(local_130 + 0x20);
          }
          local_138 = *(undefined8 *)(param_1 + 0x30);
          local_110 = (int)*(short *)(param_1 + 0x52);
          local_118 = (int)*(short *)(param_1 + 0x50);
          local_128 = CONCAT44(local_128._4_4_,uVar5);
          local_140 = CONCAT44(local_140._4_4_,*(undefined4 *)(param_1 + 0x28));
          local_148 = *(undefined8 *)(param_1 + 0x20);
          local_150 = L"TakeAchievementRewardSync::sendOk";
          local_158 = L"cache callback";
          local_120 = local_138;
          FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x643,
                           L"== CRASH == [%s], %s; sync result not found, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, tid:0X%I64X, achievementRewardId:0X%I64X, achievementId:%d, rewardStep:%d"
                          );
          local_138 = *(longlong *)(param_1 + 0x38);
          if (local_138 != 0) {
            uVar4 = *(undefined4 *)(local_138 + 0x20);
          }
          local_140 = *(undefined8 *)(param_1 + 0x30);
          local_118 = (int)*(short *)(param_1 + 0x52);
          local_120 = CONCAT44(local_120._4_4_,(int)*(short *)(param_1 + 0x50));
          local_130 = CONCAT44(local_130._4_4_,uVar4);
          local_148 = CONCAT44(local_148._4_4_,*(undefined4 *)(param_1 + 0x28));
          local_150 = *(wchar_t **)(param_1 + 0x20);
          local_158 = L"TakeAchievementRewardSync::sendOk";
          local_128 = local_140;
          FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x643,
                           L"== CRASH == [%s], %s; sync result not found, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, tid:0X%I64X, achievementRewardId:0X%I64X, achievementId:%d, rewardStep:%d"
                           ,L"cache callback");
          goto LAB_7ff67411d8e0;
        }
        local_158 = *(wchar_t **)(lVar6 + 0x10);
        sVar1 = FUN_7ff6741323c0(&local_108,local_e8 + 2,2,*(undefined8 *)(lVar6 + 8));
        if (sVar1 == 0) {
          local_130 = *(longlong *)(param_1 + 0x38);
          if (local_130 == 0) {
            uVar5 = 0;
          }
          else {
            uVar5 = *(undefined4 *)(local_130 + 0x20);
          }
          local_138 = *(undefined8 *)(param_1 + 0x30);
          local_110 = (int)*(short *)(param_1 + 0x52);
          local_118 = (int)*(short *)(param_1 + 0x50);
          local_128 = CONCAT44(local_128._4_4_,uVar5);
          local_140 = CONCAT44(local_140._4_4_,*(undefined4 *)(param_1 + 0x28));
          local_148 = *(undefined8 *)(param_1 + 0x20);
          local_150 = L"TakeAchievementRewardSync::sendOk";
          local_158 = L"cache callback";
          local_120 = local_138;
          FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x648,
                           L"== CRASH == [%s], %s; failed to compose take achievement reward packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, tid:0X%I64X, achievementRewardId:0X%I64X, achievementId:%d, rewardStep:%d"
                          );
          local_138 = *(longlong *)(param_1 + 0x38);
          if (local_138 != 0) {
            uVar4 = *(undefined4 *)(local_138 + 0x20);
          }
          local_140 = *(undefined8 *)(param_1 + 0x30);
          local_118 = (int)*(short *)(param_1 + 0x52);
          local_120 = CONCAT44(local_120._4_4_,(int)*(short *)(param_1 + 0x50));
          local_130 = CONCAT44(local_130._4_4_,uVar4);
          local_148 = CONCAT44(local_148._4_4_,*(undefined4 *)(param_1 + 0x28));
          local_150 = *(wchar_t **)(param_1 + 0x20);
          local_158 = L"TakeAchievementRewardSync::sendOk";
          local_128 = local_140;
          FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x648,
                           L"== CRASH == [%s], %s; failed to compose take achievement reward packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, tid:0X%I64X, achievementRewardId:0X%I64X, achievementId:%d, rewardStep:%d"
                           ,L"cache callback");
          goto LAB_7ff67411d8e0;
        }
        if (local_38 < 0) {
          local_c8 = CONCAT44(aiStack_a8[aiStack_a8[3]] + 1,(undefined4)local_c8);
        }
        else {
          aiStack_80[(longlong)local_38 * 8] = aiStack_a8[aiStack_a8[3]] + 1;
        }
        *(short *)auStack_c0[aiStack_a8[3]] = *(short *)auStack_c0[aiStack_a8[3]] + 1;
        iVar3 = iVar3 + 1;
        lVar6 = *(longlong *)(param_1 + 0x38);
      } while (iVar3 < *(int *)(lVar6 + 0x20));
    }
    FUN_7ff67413a4d0(local_e8 + 2);
    lVar6 = *(longlong *)(param_1 + 0x18);
    if (lVar6 != 0) {
      FUN_7ff674143c80(lVar2,*(undefined8 *)(lVar6 + 0x108),*(undefined8 *)(lVar6 + 0x120));
      local_e8[0] = lVar2;
      (*(code *)0x7ffddd12d780)(lVar6 + 0x18);
      FUN_7ff6741349a0(lVar6,local_e8);
      (*(code *)0x7ffddd12d880)(lVar6 + 0x18);
    }
  }
LAB_7ff67411d8e0:
  FUN_7ff674132010(&local_108);
  return;
}



// ===== sub_9D920  TakeAchievementRewardSync__sendFail  size=800 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void TakeAchievementRewardSync__sendFail(longlong param_1,short param_2)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined1 auStack_198 [32];
  wchar_t *local_178;
  wchar_t *local_170;
  undefined8 local_168;
  undefined8 local_160;
  longlong local_158;
  longlong local_150;
  undefined8 local_148;
  undefined8 local_140;
  int local_138;
  int local_130;
  undefined8 local_128;
  undefined4 local_118 [2];
  undefined **local_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined *local_f0;
  undefined2 local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined *local_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined4 local_94;
  undefined4 local_30;
  ulonglong local_28;
  
  local_128 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_198;
  uVar3 = 0;
  local_108 = 0;
  local_110 = (undefined **)0x0;
  local_100 = 0;
  local_f8 = 0;
  local_f0 = &DAT_7ff6741df6a8;
  local_e0 = 0;
  local_d8 = 0;
  local_c8 = 0;
  local_c0 = 0;
  local_d0 = &DAT_7ff67419e9b0;
  local_94 = 0xffffffff;
  local_30 = 0xffffffff;
  local_118[0] = 0;
  local_e8 = 0x152;
  FUN_7ff674096fd0(&local_d0,"hiqqhhECQqqcbQ;",2);
  local_110 = &local_f0;
  FUN_7ff674132240(&local_110,&local_d0);
  local_168 = CONCAT44(local_168._4_4_,(int)param_2);
  local_170 = (wchar_t *)CONCAT44(local_170._4_4_,(int)*(short *)(param_1 + 0x52));
  local_178 = (wchar_t *)CONCAT44(local_178._4_4_,(int)*(short *)(param_1 + 0x50));
  sVar2 = FUN_7ff674097190(local_118,5,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x20));
  if (sVar2 == 0) {
    local_150 = *(longlong *)(param_1 + 0x38);
    if (local_150 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(local_150 + 0x20);
    }
    local_158 = *(undefined8 *)(param_1 + 0x30);
    local_130 = (int)*(short *)(param_1 + 0x52);
    local_138 = (int)*(short *)(param_1 + 0x50);
    local_148 = CONCAT44(local_148._4_4_,uVar4);
    local_160 = CONCAT44(local_160._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_168 = *(undefined8 *)(param_1 + 0x20);
    local_170 = L"TakeAchievementRewardSync::sendFail";
    local_178 = L"cache callback";
    local_140 = local_158;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x664,
                     L"== CRASH == [%s], %s; failed to compose take achievement reward fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, tid:0X%I64X, achievementRewardId:0X%I64X, achievementId:%d, rewardStep:%d"
                    );
    local_158 = *(longlong *)(param_1 + 0x38);
    if (local_158 != 0) {
      uVar3 = *(undefined4 *)(local_158 + 0x20);
    }
    local_160 = *(undefined8 *)(param_1 + 0x30);
    local_138 = (int)*(short *)(param_1 + 0x52);
    local_140 = CONCAT44(local_140._4_4_,(int)*(short *)(param_1 + 0x50));
    local_150 = CONCAT44(local_150._4_4_,uVar3);
    local_168 = CONCAT44(local_168._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_170 = *(wchar_t **)(param_1 + 0x20);
    local_178 = L"TakeAchievementRewardSync::sendFail";
    local_148 = local_160;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x664,
                     L"== CRASH == [%s], %s; failed to compose take achievement reward fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, tid:0X%I64X, achievementRewardId:0X%I64X, achievementId:%d, rewardStep:%d"
                     ,L"cache callback");
  }
  else if ((*(longlong *)(param_1 + 0x38) == 0) ||
          (cVar1 = FUN_7ff67410d340(*(longlong *)(param_1 + 0x38),local_118), cVar1 == '\0')) {
    local_150 = *(longlong *)(param_1 + 0x38);
    if (local_150 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(local_150 + 0x20);
    }
    local_158 = *(undefined8 *)(param_1 + 0x30);
    local_130 = (int)*(short *)(param_1 + 0x52);
    local_138 = (int)*(short *)(param_1 + 0x50);
    local_148 = CONCAT44(local_148._4_4_,uVar4);
    local_160 = CONCAT44(local_160._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_168 = *(undefined8 *)(param_1 + 0x20);
    local_170 = L"TakeAchievementRewardSync::sendFail";
    local_178 = L"cache callback";
    local_140 = local_158;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x66b,
                     L"== CRASH == [%s], %s; failed to compose take achievement reward a fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, tid:0X%I64X, achievementRewardId:0X%I64X, achievementId:%d, rewardStep:%d"
                    );
    local_158 = *(longlong *)(param_1 + 0x38);
    if (local_158 != 0) {
      uVar3 = *(undefined4 *)(local_158 + 0x20);
    }
    local_160 = *(undefined8 *)(param_1 + 0x30);
    local_138 = (int)*(short *)(param_1 + 0x52);
    local_140 = CONCAT44(local_140._4_4_,(int)*(short *)(param_1 + 0x50));
    local_150 = CONCAT44(local_150._4_4_,uVar3);
    local_168 = CONCAT44(local_168._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_170 = *(wchar_t **)(param_1 + 0x20);
    local_178 = L"TakeAchievementRewardSync::sendFail";
    local_148 = local_160;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x66b,
                     L"== CRASH == [%s], %s; failed to compose take achievement reward a fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, tid:0X%I64X, achievementRewardId:0X%I64X, achievementId:%d, rewardStep:%d"
                     ,L"cache callback");
  }
  else {
    if (local_110 != (undefined **)0x0) {
      (**(code **)(*local_110 + 8))(local_110,local_108);
    }
    FUN_7ff67410e2e0(param_1,&local_110);
  }
  FUN_7ff674132010(&local_110);
  return;
}



// ===== sub_9DE00  RegisterCraftSync__HandlePropertyTransactionSyncSuccess  size=462 =====

void RegisterCraftSync__HandlePropertyTransactionSyncSuccess(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 local_res8 [2];
  
  uVar3 = 0;
  local_res8[0] = 0;
  cVar2 = CacheDB__FinishToRegisterCraft
                    (local_res8,*(undefined8 *)(param_1 + 0x50),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x68));
  if (cVar2 != '\0') {
    RegisterCraftSync__sendOk(param_1);
    return;
  }
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (lVar1 != 0) {
    uVar3 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x6a7,
                   L"[%s], %s; failed to finish to register craft, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, unionType:%d, recipeId:0x%I64X, costMoney:%d, craftId:0x%I64X, startTime:%04d-%02d-%02d %02d:%02d:%02d, endTime:%04d-%02d-%02d %02d:%02d:%02d"
                   ,L"cache callback",L"RegisterCraftSync::HandlePropertyTransactionSyncSuccess",
                   local_res8[0],*(undefined8 *)(param_1 + 0x50),*(undefined4 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                   *(undefined8 *)(param_1 + 0x50),(int)*(char *)(param_1 + 0x58),
                   *(undefined4 *)(param_1 + 0x5c),*(undefined4 *)(param_1 + 0x60),
                   *(undefined8 *)(param_1 + 0x68),*(int *)(param_1 + 0xd4) + 0x76c,
                   *(int *)(param_1 + 0xd0) + 1,*(undefined4 *)(param_1 + 0xcc),
                   *(undefined4 *)(param_1 + 200),*(undefined4 *)(param_1 + 0xc4),
                   *(undefined4 *)(param_1 + 0xc0),*(int *)(param_1 + 0xf8) + 0x76c,
                   *(int *)(param_1 + 0xf4) + 1,*(undefined4 *)(param_1 + 0xf0),
                   *(undefined4 *)(param_1 + 0xec),*(undefined4 *)(param_1 + 0xe8),
                   *(undefined4 *)(param_1 + 0xe4));
  RegisterCraftSync__sendFail(param_1,0x5e);
  return;
}



// ===== sub_9DFD0  RegisterCraftSync__HandlePropertyTransactionSyncFailure  size=776 =====

void RegisterCraftSync__HandlePropertyTransactionSyncFailure(longlong param_1,char param_2)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined4 local_res10 [2];
  undefined8 in_stack_ffffffffffffff38;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffff40;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffff48;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffff58;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffff60;
  undefined4 uVar9;
  undefined8 in_stack_ffffffffffffff70;
  undefined4 uVar10;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar11;
  undefined8 in_stack_ffffffffffffff90;
  undefined4 uVar12;
  
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffff40 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffff58 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffff70 >> 0x20);
  uVar12 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffff38 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffff48 >> 0x20);
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffff60 >> 0x20);
  uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  if (param_2 != '\0') {
    uVar3 = 0;
    local_res10[0] = 0;
    cVar2 = CacheDB__CancelToRegisterCraft
                      (local_res10,*(undefined8 *)(param_1 + 0x50),*(undefined4 *)(param_1 + 0x28),
                       *(undefined8 *)(param_1 + 0x68));
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (cVar2 != '\0') {
      if (lVar1 != 0) {
        uVar3 = *(undefined4 *)(lVar1 + 0x20);
      }
      FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x6ba,
                       L"[%s], %s; succeeded to cancel to register craft, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, unionType:%d, recipeId:0x%I64X, costMoney:%d, craftId:0x%I64X, startTime:%04d-%02d-%02d %02d:%02d:%02d, endTime:%04d-%02d-%02d %02d:%02d:%02d"
                       ,L"cache callback",L"RegisterCraftSync::HandlePropertyTransactionSyncFailure"
                       ,*(undefined8 *)(param_1 + 0x50),
                       CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x28)),
                       *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar8,uVar3),
                       *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50),
                       CONCAT44(uVar10,(int)*(char *)(param_1 + 0x58)),
                       *(undefined4 *)(param_1 + 0x5c),*(undefined4 *)(param_1 + 0x60),
                       *(undefined8 *)(param_1 + 0x68),
                       CONCAT44(uVar12,*(int *)(param_1 + 0xd4) + 0x76c),
                       *(int *)(param_1 + 0xd0) + 1,*(undefined4 *)(param_1 + 0xcc),
                       *(undefined4 *)(param_1 + 200),*(undefined4 *)(param_1 + 0xc4),
                       *(undefined4 *)(param_1 + 0xc0),*(int *)(param_1 + 0xf8) + 0x76c,
                       *(int *)(param_1 + 0xf4) + 1,*(undefined4 *)(param_1 + 0xf0),
                       *(undefined4 *)(param_1 + 0xec),*(undefined4 *)(param_1 + 0xe8),
                       *(undefined4 *)(param_1 + 0xe4));
      uVar4 = 0x60;
      goto LAB_7ff67411e169;
    }
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x6b6,
                     L"[%s], %s; failed to cancel to register craft, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, unionType:%d, recipeId:0x%I64X, costMoney:%d, craftId:0x%I64X, startTime:%04d-%02d-%02d %02d:%02d:%02d, endTime:%04d-%02d-%02d %02d:%02d:%02d"
                     ,L"cache callback",L"RegisterCraftSync::HandlePropertyTransactionSyncFailure",
                     CONCAT44(uVar5,local_res10[0]),*(undefined8 *)(param_1 + 0x50),
                     CONCAT44(uVar7,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30)
                     ,lVar1,CONCAT44(uVar9,uVar3),*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x50),(int)*(char *)(param_1 + 0x58),
                     *(undefined4 *)(param_1 + 0x5c),
                     CONCAT44(uVar11,*(undefined4 *)(param_1 + 0x60)),
                     *(undefined8 *)(param_1 + 0x68),*(int *)(param_1 + 0xd4) + 0x76c,
                     *(int *)(param_1 + 0xd0) + 1,*(undefined4 *)(param_1 + 0xcc),
                     *(undefined4 *)(param_1 + 200),*(undefined4 *)(param_1 + 0xc4),
                     *(undefined4 *)(param_1 + 0xc0),*(int *)(param_1 + 0xf8) + 0x76c,
                     *(int *)(param_1 + 0xf4) + 1,*(undefined4 *)(param_1 + 0xf0),
                     *(undefined4 *)(param_1 + 0xec),*(undefined4 *)(param_1 + 0xe8),
                     *(undefined4 *)(param_1 + 0xe4));
  }
  uVar4 = 0x5f;
LAB_7ff67411e169:
  RegisterCraftSync__sendFail(param_1,uVar4);
  return;
}



// ===== sub_9E2E0  RegisterCraftSync__sendOk  size=1052 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void RegisterCraftSync__sendOk(longlong param_1)

{
  short sVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined1 auStack_1f8 [32];
  wchar_t *local_1d8;
  wchar_t *local_1d0;
  undefined8 local_1c8;
  undefined8 local_1c0;
  longlong local_1b8;
  longlong local_1b0;
  undefined8 local_1a8;
  undefined8 local_1a0;
  undefined8 local_198;
  int local_190;
  undefined4 local_188;
  undefined8 local_180;
  undefined8 local_178;
  int local_170;
  int local_168;
  undefined4 local_160;
  undefined4 local_158;
  undefined4 local_150;
  int local_148;
  int local_140;
  int local_138;
  undefined4 local_130;
  undefined4 local_128;
  undefined4 local_120;
  undefined4 local_118;
  undefined8 local_108;
  undefined2 *local_100;
  longlong local_f8;
  longlong local_f0;
  undefined8 local_e8;
  undefined *local_d8;
  undefined8 local_d0;
  undefined8 local_c8;
  undefined4 local_9c;
  undefined4 local_38;
  ulonglong local_28;
  
  local_e8 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_1f8;
  uVar3 = 0;
  local_100 = (undefined2 *)0x0;
  local_108 = 0;
  local_f8 = 0;
  local_f0 = 0;
  local_d8 = &DAT_7ff67417a430;
  local_d0 = 0;
  local_c8 = 0;
  FUN_7ff674096fd0(&local_d8,"hqqiciqqq",0);
  local_d8 = &DAT_7ff67419e9b0;
  local_9c = 0xffffffff;
  local_38 = 0xffffffff;
  local_f8 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
  local_100 = (undefined2 *)(local_f8 + 0x20);
  *local_100 = 2;
  local_1a0 = *(undefined8 *)(param_1 + 0x78);
  local_1a8 = *(undefined8 *)(param_1 + 0x70);
  local_1b0 = *(undefined8 *)(param_1 + 0x68);
  local_1b8 = CONCAT44(local_1b8._4_4_,*(undefined4 *)(param_1 + 0x60));
  local_1c0 = CONCAT44(local_1c0._4_4_,(int)*(char *)(param_1 + 0x58));
  local_1c8 = CONCAT44(local_1c8._4_4_,*(undefined4 *)(param_1 + 0x5c));
  local_1d0 = *(wchar_t **)(param_1 + 0x50);
  local_1d8 = *(wchar_t **)(param_1 + 0x48);
  local_f0 = local_f8;
  sVar1 = FUN_7ff6741323c0(&local_108,&local_d8,9,0x127);
  if (sVar1 == 0) {
    local_1b0 = *(longlong *)(param_1 + 0x38);
    if (local_1b0 == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = *(undefined4 *)(local_1b0 + 0x20);
    }
    local_1c8 = *(undefined8 *)(param_1 + 0x50);
    local_138 = *(int *)(param_1 + 0xf4) + 1;
    local_140 = *(int *)(param_1 + 0xf8) + 0x76c;
    local_168 = *(int *)(param_1 + 0xd0) + 1;
    local_170 = *(int *)(param_1 + 0xd4) + 0x76c;
    local_190 = (int)*(char *)(param_1 + 0x58);
    local_118 = *(undefined4 *)(param_1 + 0xe4);
    local_120 = *(undefined4 *)(param_1 + 0xe8);
    local_128 = *(undefined4 *)(param_1 + 0xec);
    local_130 = *(undefined4 *)(param_1 + 0xf0);
    local_148 = *(undefined4 *)(param_1 + 0xc0);
    local_150 = *(undefined4 *)(param_1 + 0xc4);
    local_158 = *(undefined4 *)(param_1 + 200);
    local_160 = *(undefined4 *)(param_1 + 0xcc);
    local_178 = *(undefined8 *)(param_1 + 0x68);
    local_180 = CONCAT44(local_180._4_4_,*(undefined4 *)(param_1 + 0x60));
    local_188 = *(undefined4 *)(param_1 + 0x5c);
    local_1a0 = *(undefined8 *)(param_1 + 0x48);
    local_1a8 = CONCAT44(local_1a8._4_4_,uVar2);
    local_1b8 = *(undefined8 *)(param_1 + 0x30);
    local_1c0 = CONCAT44(local_1c0._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_1d0 = L"RegisterCraftSync::sendOk";
    local_1d8 = L"cache callback";
    local_198 = local_1c8;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x6cc,
                     L"== CRASH == [%s], %s; failed to compose register craft ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, unionType:%d, recipeId:0x%I64X, costMoney:%d, craftId:0x%I64X, startTime:%04d-%02d-%02d %02d:%02d:%02d, endTime:%04d-%02d-%02d %02d:%02d:%02d"
                    );
    local_1b8 = *(longlong *)(param_1 + 0x38);
    if (local_1b8 != 0) {
      uVar3 = *(undefined4 *)(local_1b8 + 0x20);
    }
    local_1d0 = *(wchar_t **)(param_1 + 0x50);
    local_140 = *(int *)(param_1 + 0xf4) + 1;
    local_148 = *(int *)(param_1 + 0xf8) + 0x76c;
    local_170 = *(int *)(param_1 + 0xd0) + 1;
    local_120 = *(undefined4 *)(param_1 + 0xe4);
    local_128 = *(undefined4 *)(param_1 + 0xe8);
    local_130 = *(undefined4 *)(param_1 + 0xec);
    local_138 = *(undefined4 *)(param_1 + 0xf0);
    local_150 = *(undefined4 *)(param_1 + 0xc0);
    local_158 = *(undefined4 *)(param_1 + 0xc4);
    local_160 = *(undefined4 *)(param_1 + 200);
    local_168 = *(undefined4 *)(param_1 + 0xcc);
    local_178 = CONCAT44(local_178._4_4_,*(int *)(param_1 + 0xd4) + 0x76c);
    local_180 = *(undefined8 *)(param_1 + 0x68);
    local_188 = *(undefined4 *)(param_1 + 0x60);
    local_190 = *(undefined4 *)(param_1 + 0x5c);
    local_198 = CONCAT44(local_198._4_4_,(int)*(char *)(param_1 + 0x58));
    local_1a8 = *(undefined8 *)(param_1 + 0x48);
    local_1b0 = CONCAT44(local_1b0._4_4_,uVar3);
    local_1c0 = *(undefined8 *)(param_1 + 0x30);
    local_1c8 = CONCAT44(local_1c8._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_1d8 = L"RegisterCraftSync::sendOk";
    local_1a0 = local_1d0;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x6cc,
                     L"== CRASH == [%s], %s; failed to compose register craft ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, unionType:%d, recipeId:0x%I64X, costMoney:%d, craftId:0x%I64X, startTime:%04d-%02d-%02d %02d:%02d:%02d, endTime:%04d-%02d-%02d %02d:%02d:%02d"
                     ,L"cache callback");
  }
  else if (*(longlong *)(param_1 + 0x18) != 0) {
    FUN_7ff674134550(*(longlong *)(param_1 + 0x18),&local_108);
  }
  FUN_7ff674132010(&local_108);
  return;
}



// ===== sub_9E700  RegisterCraftSync__sendFail  size=1634 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void RegisterCraftSync__sendFail(longlong param_1,short param_2)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined1 auStack_228 [32];
  wchar_t *local_208;
  wchar_t *local_200;
  undefined8 local_1f8;
  undefined8 local_1f0;
  longlong local_1e8;
  longlong local_1e0;
  undefined8 local_1d8;
  undefined8 local_1d0;
  undefined8 local_1c8;
  int local_1c0;
  undefined4 local_1b8;
  undefined8 local_1b0;
  undefined8 local_1a8;
  int local_1a0;
  int local_198;
  undefined4 local_190;
  undefined4 local_188;
  undefined4 local_180;
  int local_178;
  int local_170;
  int local_168;
  undefined4 local_160;
  undefined4 local_158;
  undefined4 local_150;
  undefined4 local_148;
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
  local_38 = DAT_7ff674217020 ^ (ulonglong)auStack_228;
  uVar3 = 0;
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
  local_f8 = 0x128;
  FUN_7ff674096fd0(&local_e0,"hiqqiciECQqqcbQ;",2);
  local_120 = &local_100;
  FUN_7ff674132240(&local_120,&local_e0);
  local_1f0 = CONCAT44(local_1f0._4_4_,(int)param_2);
  local_1f8 = CONCAT44(local_1f8._4_4_,*(undefined4 *)(param_1 + 0x60));
  local_200 = (wchar_t *)CONCAT44(local_200._4_4_,(int)*(char *)(param_1 + 0x58));
  local_208 = (wchar_t *)CONCAT44(local_208._4_4_,*(undefined4 *)(param_1 + 0x5c));
  sVar2 = FUN_7ff674097190(local_128,6,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x50));
  if (sVar2 == 0) {
    local_1e0 = *(longlong *)(param_1 + 0x38);
    if (local_1e0 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(local_1e0 + 0x20);
    }
    local_1f8 = *(undefined8 *)(param_1 + 0x50);
    local_168 = *(int *)(param_1 + 0xf4) + 1;
    local_170 = *(int *)(param_1 + 0xf8) + 0x76c;
    local_198 = *(int *)(param_1 + 0xd0) + 1;
    local_1a0 = *(int *)(param_1 + 0xd4) + 0x76c;
    local_1c0 = (int)*(char *)(param_1 + 0x58);
    local_148 = *(undefined4 *)(param_1 + 0xe4);
    local_150 = *(undefined4 *)(param_1 + 0xe8);
    local_158 = *(undefined4 *)(param_1 + 0xec);
    local_160 = *(undefined4 *)(param_1 + 0xf0);
    local_178 = *(undefined4 *)(param_1 + 0xc0);
    local_180 = *(undefined4 *)(param_1 + 0xc4);
    local_188 = *(undefined4 *)(param_1 + 200);
    local_190 = *(undefined4 *)(param_1 + 0xcc);
    local_1a8 = *(undefined8 *)(param_1 + 0x68);
    local_1b0 = CONCAT44(local_1b0._4_4_,*(undefined4 *)(param_1 + 0x60));
    local_1b8 = *(undefined4 *)(param_1 + 0x5c);
    local_1d0 = *(undefined8 *)(param_1 + 0x48);
    local_1d8 = CONCAT44(local_1d8._4_4_,uVar4);
    local_1e8 = *(undefined8 *)(param_1 + 0x30);
    local_1f0 = CONCAT44(local_1f0._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_200 = L"RegisterCraftSync::sendFail";
    local_208 = L"cache callback";
    local_1c8 = local_1f8;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x6db,
                     L"== CRASH == [%s], %s; failed to compose register craft fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, unionType:%d, recipeId:0x%I64X, costMoney:%d, craftId:0x%I64X, startTime:%04d-%02d-%02d %02d:%02d:%02d, endTime:%04d-%02d-%02d %02d:%02d:%02d"
                    );
    local_1e8 = *(longlong *)(param_1 + 0x38);
    if (local_1e8 != 0) {
      uVar3 = *(undefined4 *)(local_1e8 + 0x20);
    }
    local_200 = *(wchar_t **)(param_1 + 0x50);
    local_170 = *(int *)(param_1 + 0xf4) + 1;
    local_178 = *(int *)(param_1 + 0xf8) + 0x76c;
    local_1a0 = *(int *)(param_1 + 0xd0) + 1;
    local_150 = *(undefined4 *)(param_1 + 0xe4);
    local_158 = *(undefined4 *)(param_1 + 0xe8);
    local_160 = *(undefined4 *)(param_1 + 0xec);
    local_168 = *(undefined4 *)(param_1 + 0xf0);
    local_180 = *(undefined4 *)(param_1 + 0xc0);
    local_188 = *(undefined4 *)(param_1 + 0xc4);
    local_190 = *(undefined4 *)(param_1 + 200);
    local_198 = *(undefined4 *)(param_1 + 0xcc);
    local_1a8 = CONCAT44(local_1a8._4_4_,*(int *)(param_1 + 0xd4) + 0x76c);
    local_1b0 = *(undefined8 *)(param_1 + 0x68);
    local_1b8 = *(undefined4 *)(param_1 + 0x60);
    local_1c0 = *(undefined4 *)(param_1 + 0x5c);
    local_1c8 = CONCAT44(local_1c8._4_4_,(int)*(char *)(param_1 + 0x58));
    local_1d8 = *(undefined8 *)(param_1 + 0x48);
    local_1e0 = CONCAT44(local_1e0._4_4_,uVar3);
    local_1f0 = *(undefined8 *)(param_1 + 0x30);
    local_1f8 = CONCAT44(local_1f8._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_208 = L"RegisterCraftSync::sendFail";
    local_1d0 = local_200;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x6db,
                     L"== CRASH == [%s], %s; failed to compose register craft fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, unionType:%d, recipeId:0x%I64X, costMoney:%d, craftId:0x%I64X, startTime:%04d-%02d-%02d %02d:%02d:%02d, endTime:%04d-%02d-%02d %02d:%02d:%02d"
                     ,L"cache callback");
  }
  else if ((*(longlong *)(param_1 + 0x38) == 0) ||
          (cVar1 = FUN_7ff67410d340(*(longlong *)(param_1 + 0x38),local_128), cVar1 == '\0')) {
    local_1e0 = *(longlong *)(param_1 + 0x38);
    if (local_1e0 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(local_1e0 + 0x20);
    }
    local_1f8 = *(undefined8 *)(param_1 + 0x50);
    local_168 = *(int *)(param_1 + 0xf4) + 1;
    local_170 = *(int *)(param_1 + 0xf8) + 0x76c;
    local_198 = *(int *)(param_1 + 0xd0) + 1;
    local_1a0 = *(int *)(param_1 + 0xd4) + 0x76c;
    local_1c0 = (int)*(char *)(param_1 + 0x58);
    local_148 = *(undefined4 *)(param_1 + 0xe4);
    local_150 = *(undefined4 *)(param_1 + 0xe8);
    local_158 = *(undefined4 *)(param_1 + 0xec);
    local_160 = *(undefined4 *)(param_1 + 0xf0);
    local_178 = *(undefined4 *)(param_1 + 0xc0);
    local_180 = *(undefined4 *)(param_1 + 0xc4);
    local_188 = *(undefined4 *)(param_1 + 200);
    local_190 = *(undefined4 *)(param_1 + 0xcc);
    local_1a8 = *(undefined8 *)(param_1 + 0x68);
    local_1b0 = CONCAT44(local_1b0._4_4_,*(undefined4 *)(param_1 + 0x60));
    local_1b8 = *(undefined4 *)(param_1 + 0x5c);
    local_1d0 = *(undefined8 *)(param_1 + 0x48);
    local_1d8 = CONCAT44(local_1d8._4_4_,uVar4);
    local_1e8 = *(undefined8 *)(param_1 + 0x30);
    local_1f0 = CONCAT44(local_1f0._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_200 = L"RegisterCraftSync::sendFail";
    local_208 = L"cache callback";
    local_1c8 = local_1f8;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x6df,
                     L"== CRASH == [%s], %s; failed to compose register craft fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, unionType:%d, recipeId:0x%I64X, costMoney:%d, craftId:0x%I64X, startTime:%04d-%02d-%02d %02d:%02d:%02d, endTime:%04d-%02d-%02d %02d:%02d:%02d"
                    );
    local_1e8 = *(longlong *)(param_1 + 0x38);
    if (local_1e8 != 0) {
      uVar3 = *(undefined4 *)(local_1e8 + 0x20);
    }
    local_200 = *(wchar_t **)(param_1 + 0x50);
    local_170 = *(int *)(param_1 + 0xf4) + 1;
    local_178 = *(int *)(param_1 + 0xf8) + 0x76c;
    local_1a0 = *(int *)(param_1 + 0xd0) + 1;
    local_150 = *(undefined4 *)(param_1 + 0xe4);
    local_158 = *(undefined4 *)(param_1 + 0xe8);
    local_160 = *(undefined4 *)(param_1 + 0xec);
    local_168 = *(undefined4 *)(param_1 + 0xf0);
    local_180 = *(undefined4 *)(param_1 + 0xc0);
    local_188 = *(undefined4 *)(param_1 + 0xc4);
    local_190 = *(undefined4 *)(param_1 + 200);
    local_198 = *(undefined4 *)(param_1 + 0xcc);
    local_1a8 = CONCAT44(local_1a8._4_4_,*(int *)(param_1 + 0xd4) + 0x76c);
    local_1b0 = *(undefined8 *)(param_1 + 0x68);
    local_1b8 = *(undefined4 *)(param_1 + 0x60);
    local_1c0 = *(undefined4 *)(param_1 + 0x5c);
    local_1c8 = CONCAT44(local_1c8._4_4_,(int)*(char *)(param_1 + 0x58));
    local_1d8 = *(undefined8 *)(param_1 + 0x48);
    local_1e0 = CONCAT44(local_1e0._4_4_,uVar3);
    local_1f0 = *(undefined8 *)(param_1 + 0x30);
    local_1f8 = CONCAT44(local_1f8._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_208 = L"RegisterCraftSync::sendFail";
    local_1d0 = local_200;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x6df,
                     L"== CRASH == [%s], %s; failed to compose register craft fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, unionType:%d, recipeId:0x%I64X, costMoney:%d, craftId:0x%I64X, startTime:%04d-%02d-%02d %02d:%02d:%02d, endTime:%04d-%02d-%02d %02d:%02d:%02d"
                     ,L"cache callback");
  }
  else {
    if (local_120 != (undefined **)0x0) {
      (**(code **)(*local_120 + 8))(local_120,local_118);
    }
    FUN_7ff67410e2e0(param_1,&local_120);
  }
  FUN_7ff674132010(&local_120);
  return;
}



// ===== sub_9EDA0  TakeCraftSync__HandlePropertyTransactionSyncSuccess  size=268 =====

void TakeCraftSync__HandlePropertyTransactionSyncSuccess(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 local_res8 [2];
  
  uVar3 = 0;
  local_res8[0] = 0;
  cVar2 = CacheDB__FinishToTakeCraft
                    (local_res8,*(undefined8 *)(param_1 + 0x50),*(undefined4 *)(param_1 + 0x28),
                     *(undefined8 *)(param_1 + 0x58),*(undefined2 *)(param_1 + 0x62));
  if (cVar2 != '\0') {
    TakeCraftSync__sendOk(param_1);
    return;
  }
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (lVar1 != 0) {
    uVar3 = *(undefined4 *)(lVar1 + 0x20);
  }
  FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x706,
                   L"[%s], %s; failed to finish to take craft, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                   ,L"cache callback",L"TakeCraftSync::HandlePropertyTransactionSyncSuccess",
                   local_res8[0],*(undefined8 *)(param_1 + 0x50),*(undefined4 *)(param_1 + 0x28),
                   *(undefined8 *)(param_1 + 0x30),lVar1,uVar3,*(undefined8 *)(param_1 + 0x48),
                   *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),
                   (int)*(short *)(param_1 + 0x60),(int)*(short *)(param_1 + 0x62));
  TakeCraftSync__sendFail(param_1,0x5e);
  return;
}



// ===== sub_9EEB0  TakeCraftSync__HandlePropertyTransactionSyncFailure  size=392 =====

void TakeCraftSync__HandlePropertyTransactionSyncFailure(longlong param_1,char param_2)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined4 local_res10 [6];
  undefined8 in_stack_ffffffffffffff98;
  undefined4 uVar5;
  undefined8 in_stack_ffffffffffffffa0;
  undefined4 uVar6;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffc0;
  undefined4 uVar9;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar10;
  
  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffa0 >> 0x20);
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffff98 >> 0x20);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffc0 >> 0x20);
  if (param_2 != '\0') {
    uVar3 = 0;
    local_res10[0] = 0;
    cVar2 = CacheDB__CancelToTakeCraft
                      (local_res10,*(undefined8 *)(param_1 + 0x50),*(undefined4 *)(param_1 + 0x28),
                       *(undefined8 *)(param_1 + 0x58));
    lVar1 = *(longlong *)(param_1 + 0x38);
    if (cVar2 != '\0') {
      if (lVar1 != 0) {
        uVar3 = *(undefined4 *)(lVar1 + 0x20);
      }
      FUN_7ff674131d20(1,L"PropertyTransactionSyncCallback.cpp",0x719,
                       L"[%s], %s; succeeded to cancel to take craft, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                       ,L"cache callback",L"TakeCraftSync::HandlePropertyTransactionSyncFailure",
                       *(undefined8 *)(param_1 + 0x50),
                       CONCAT44(uVar6,*(undefined4 *)(param_1 + 0x28)),
                       *(undefined8 *)(param_1 + 0x30),lVar1,CONCAT44(uVar8,uVar3),
                       *(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x50),
                       *(undefined8 *)(param_1 + 0x58),
                       CONCAT44(uVar10,(int)*(short *)(param_1 + 0x60)),
                       (int)*(short *)(param_1 + 0x62));
      uVar4 = 0x60;
      goto LAB_7ff67411ef89;
    }
    if (lVar1 != 0) {
      uVar3 = *(undefined4 *)(lVar1 + 0x20);
    }
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x715,
                     L"[%s], %s; failed to cancel to take craft, dbRetValue:%d, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                     ,L"cache callback",L"TakeCraftSync::HandlePropertyTransactionSyncFailure",
                     CONCAT44(uVar5,local_res10[0]),*(undefined8 *)(param_1 + 0x50),
                     CONCAT44(uVar7,*(undefined4 *)(param_1 + 0x28)),*(undefined8 *)(param_1 + 0x30)
                     ,lVar1,CONCAT44(uVar9,uVar3),*(undefined8 *)(param_1 + 0x48),
                     *(undefined8 *)(param_1 + 0x50),*(undefined8 *)(param_1 + 0x58),
                     (int)*(short *)(param_1 + 0x60),(int)*(short *)(param_1 + 0x62));
  }
  uVar4 = 0x5f;
LAB_7ff67411ef89:
  TakeCraftSync__sendFail(param_1,uVar4);
  return;
}



// ===== sub_9F040  TakeCraftSync__sendOk  size=1364 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void TakeCraftSync__sendOk(longlong param_1)

{
  short sVar1;
  longlong lVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  longlong lVar6;
  undefined1 auStack_188 [32];
  wchar_t *local_168;
  wchar_t *local_160;
  undefined8 local_158;
  undefined8 local_150;
  longlong local_148;
  longlong local_140;
  undefined8 local_138;
  undefined8 local_130;
  undefined8 local_128;
  undefined8 local_120;
  int local_118;
  int local_110;
  undefined8 local_108;
  undefined2 *local_100;
  longlong local_f8;
  longlong local_f0;
  longlong local_e8 [2];
  undefined *local_d8;
  undefined8 local_d0;
  undefined8 local_c8;
  undefined8 auStack_c0 [3];
  int aiStack_a8 [10];
  int aiStack_80 [18];
  int local_38;
  ulonglong local_28;
  
  local_e8[1] = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_188;
  uVar4 = 0;
  local_100 = (undefined2 *)0x0;
  local_108 = 0;
  local_f8 = 0;
  local_f0 = 0;
  local_d8 = &DAT_7ff67417a430;
  local_d0 = 0;
  local_c8 = 0;
  FUN_7ff674096fd0(local_e8 + 2,"hqqqhCqq;",0);
  local_d8 = &DAT_7ff67419e9b0;
  aiStack_a8[3] = -1;
  local_38 = -1;
  lVar2 = FUN_7ff674143db0(*(undefined8 *)(*(longlong *)ThreadLocalStoragePointer + 0x28));
  local_100 = (undefined2 *)(lVar2 + 0x20);
  *local_100 = 2;
  local_150 = CONCAT44(local_150._4_4_,(int)*(short *)(param_1 + 0x60));
  local_158 = *(undefined8 *)(param_1 + 0x58);
  local_160 = *(wchar_t **)(param_1 + 0x50);
  local_168 = *(wchar_t **)(param_1 + 0x48);
  local_f8 = lVar2;
  local_f0 = lVar2;
  sVar1 = FUN_7ff6741323c0(&local_108,local_e8 + 2,5,0x12a);
  if (sVar1 == 0) {
    local_140 = *(longlong *)(param_1 + 0x38);
    if (local_140 == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = *(undefined4 *)(local_140 + 0x20);
    }
    local_158 = *(undefined8 *)(param_1 + 0x50);
    local_110 = (int)*(short *)(param_1 + 0x62);
    local_118 = (int)*(short *)(param_1 + 0x60);
    local_120 = *(undefined8 *)(param_1 + 0x58);
    local_130 = *(undefined8 *)(param_1 + 0x48);
    local_138 = CONCAT44(local_138._4_4_,uVar5);
    local_148 = *(undefined8 *)(param_1 + 0x30);
    local_150 = CONCAT44(local_150._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_160 = L"TakeCraftSync::sendOk";
    local_168 = L"cache callback";
    local_128 = local_158;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x72b,
                     L"== CRASH == [%s], %s; failed to compose take craft ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                    );
    local_148 = *(longlong *)(param_1 + 0x38);
    if (local_148 != 0) {
      uVar4 = *(undefined4 *)(local_148 + 0x20);
    }
    local_160 = *(wchar_t **)(param_1 + 0x50);
    local_118 = (int)*(short *)(param_1 + 0x62);
    local_120 = CONCAT44(local_120._4_4_,(int)*(short *)(param_1 + 0x60));
    local_128 = *(undefined8 *)(param_1 + 0x58);
    local_138 = *(undefined8 *)(param_1 + 0x48);
    local_140 = CONCAT44(local_140._4_4_,uVar4);
    local_150 = *(undefined8 *)(param_1 + 0x30);
    local_158 = CONCAT44(local_158._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_168 = L"TakeCraftSync::sendOk";
    local_130 = local_160;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x72b,
                     L"== CRASH == [%s], %s; failed to compose take craft ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                     ,L"cache callback");
  }
  else {
    FUN_7ff67413a200(local_e8 + 2,&local_108);
    iVar3 = 0;
    lVar6 = *(longlong *)(param_1 + 0x38);
    if (0 < *(int *)(lVar6 + 0x20)) {
      do {
        if (((iVar3 < 0) || (*(int *)(lVar6 + 0x20) <= iVar3)) ||
           (lVar6 = (longlong)iVar3 * 0x70 + *(longlong *)(lVar6 + 0x18), lVar6 == 0)) {
          local_140 = *(longlong *)(param_1 + 0x38);
          if (local_140 == 0) {
            uVar5 = 0;
          }
          else {
            uVar5 = *(undefined4 *)(local_140 + 0x20);
          }
          local_158 = *(undefined8 *)(param_1 + 0x50);
          local_110 = (int)*(short *)(param_1 + 0x62);
          local_118 = (int)*(short *)(param_1 + 0x60);
          local_120 = *(undefined8 *)(param_1 + 0x58);
          local_130 = *(undefined8 *)(param_1 + 0x48);
          local_138 = CONCAT44(local_138._4_4_,uVar5);
          local_148 = *(undefined8 *)(param_1 + 0x30);
          local_150 = CONCAT44(local_150._4_4_,*(undefined4 *)(param_1 + 0x28));
          local_160 = L"TakeCraftSync::sendOk";
          local_168 = L"cache callback";
          local_128 = local_158;
          FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x735,
                           L"== CRASH == [%s], %s; sync result not found, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                          );
          local_148 = *(longlong *)(param_1 + 0x38);
          if (local_148 != 0) {
            uVar4 = *(undefined4 *)(local_148 + 0x20);
          }
          local_160 = *(wchar_t **)(param_1 + 0x50);
          local_118 = (int)*(short *)(param_1 + 0x62);
          local_120 = CONCAT44(local_120._4_4_,(int)*(short *)(param_1 + 0x60));
          local_128 = *(undefined8 *)(param_1 + 0x58);
          local_138 = *(undefined8 *)(param_1 + 0x48);
          local_140 = CONCAT44(local_140._4_4_,uVar4);
          local_150 = *(undefined8 *)(param_1 + 0x30);
          local_158 = CONCAT44(local_158._4_4_,*(undefined4 *)(param_1 + 0x28));
          local_168 = L"TakeCraftSync::sendOk";
          local_130 = local_160;
          FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x735,
                           L"== CRASH == [%s], %s; sync result not found, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                           ,L"cache callback");
          goto LAB_7ff67411f562;
        }
        local_168 = *(wchar_t **)(lVar6 + 0x10);
        sVar1 = FUN_7ff6741323c0(&local_108,local_e8 + 2,2,*(undefined8 *)(lVar6 + 8));
        if (sVar1 == 0) {
          local_140 = *(longlong *)(param_1 + 0x38);
          if (local_140 == 0) {
            uVar5 = 0;
          }
          else {
            uVar5 = *(undefined4 *)(local_140 + 0x20);
          }
          local_158 = *(undefined8 *)(param_1 + 0x50);
          local_110 = (int)*(short *)(param_1 + 0x62);
          local_118 = (int)*(short *)(param_1 + 0x60);
          local_120 = *(undefined8 *)(param_1 + 0x58);
          local_130 = *(undefined8 *)(param_1 + 0x48);
          local_138 = CONCAT44(local_138._4_4_,uVar5);
          local_148 = *(undefined8 *)(param_1 + 0x30);
          local_150 = CONCAT44(local_150._4_4_,*(undefined4 *)(param_1 + 0x28));
          local_160 = L"TakeCraftSync::sendOk";
          local_168 = L"cache callback";
          local_128 = local_158;
          FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x73a,
                           L"== CRASH == [%s], %s; failed to compose take craft ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                          );
          local_148 = *(longlong *)(param_1 + 0x38);
          if (local_148 != 0) {
            uVar4 = *(undefined4 *)(local_148 + 0x20);
          }
          local_160 = *(wchar_t **)(param_1 + 0x50);
          local_118 = (int)*(short *)(param_1 + 0x62);
          local_120 = CONCAT44(local_120._4_4_,(int)*(short *)(param_1 + 0x60));
          local_128 = *(undefined8 *)(param_1 + 0x58);
          local_138 = *(undefined8 *)(param_1 + 0x48);
          local_140 = CONCAT44(local_140._4_4_,uVar4);
          local_150 = *(undefined8 *)(param_1 + 0x30);
          local_158 = CONCAT44(local_158._4_4_,*(undefined4 *)(param_1 + 0x28));
          local_168 = L"TakeCraftSync::sendOk";
          local_130 = local_160;
          FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x73a,
                           L"== CRASH == [%s], %s; failed to compose take craft ok packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                           ,L"cache callback");
          goto LAB_7ff67411f562;
        }
        if (local_38 < 0) {
          local_c8 = CONCAT44(aiStack_a8[aiStack_a8[3]] + 1,(undefined4)local_c8);
        }
        else {
          aiStack_80[(longlong)local_38 * 8] = aiStack_a8[aiStack_a8[3]] + 1;
        }
        *(short *)auStack_c0[aiStack_a8[3]] = *(short *)auStack_c0[aiStack_a8[3]] + 1;
        iVar3 = iVar3 + 1;
        lVar6 = *(longlong *)(param_1 + 0x38);
      } while (iVar3 < *(int *)(lVar6 + 0x20));
    }
    FUN_7ff67413a4d0(local_e8 + 2);
    lVar6 = *(longlong *)(param_1 + 0x18);
    if (lVar6 != 0) {
      FUN_7ff674143c80(lVar2,*(undefined8 *)(lVar6 + 0x108),*(undefined8 *)(lVar6 + 0x120));
      local_e8[0] = lVar2;
      (*(code *)0x7ffddd12d780)(lVar6 + 0x18);
      FUN_7ff6741349a0(lVar6,local_e8);
      (*(code *)0x7ffddd12d880)(lVar6 + 0x18);
    }
  }
LAB_7ff67411f562:
  FUN_7ff674132010(&local_108);
  return;
}



// ===== sub_9F5A0  TakeCraftSync__sendFail  size=880 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void TakeCraftSync__sendFail(longlong param_1,short param_2)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined1 auStack_1a8 [32];
  wchar_t *local_188;
  wchar_t *local_180;
  undefined8 local_178;
  undefined8 local_170;
  longlong local_168;
  longlong local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 local_148;
  undefined8 local_140;
  int local_138;
  int local_130;
  undefined8 local_128;
  undefined4 local_118 [2];
  undefined **local_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined *local_f0;
  undefined2 local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined *local_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined4 local_94;
  undefined4 local_30;
  ulonglong local_28;
  
  local_128 = 0xfffffffffffffffe;
  local_28 = DAT_7ff674217020 ^ (ulonglong)auStack_1a8;
  uVar3 = 0;
  local_108 = 0;
  local_110 = (undefined **)0x0;
  local_100 = 0;
  local_f8 = 0;
  local_f0 = &DAT_7ff6741df6a8;
  local_e0 = 0;
  local_d8 = 0;
  local_c8 = 0;
  local_c0 = 0;
  local_d0 = &DAT_7ff67419e9b0;
  local_94 = 0xffffffff;
  local_30 = 0xffffffff;
  local_118[0] = 0;
  local_e8 = 299;
  FUN_7ff674096fd0(&local_d0,"hiqqqhECQqqcbQ;",2);
  local_110 = &local_f0;
  FUN_7ff674132240(&local_110,&local_d0);
  local_178 = CONCAT44(local_178._4_4_,(int)param_2);
  local_180 = (wchar_t *)CONCAT44(local_180._4_4_,(int)*(short *)(param_1 + 0x60));
  local_188 = *(wchar_t **)(param_1 + 0x58);
  sVar2 = FUN_7ff674097190(local_118,5,*(undefined8 *)(param_1 + 0x48),
                           *(undefined8 *)(param_1 + 0x50));
  if (sVar2 == 0) {
    local_160 = *(longlong *)(param_1 + 0x38);
    if (local_160 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(local_160 + 0x20);
    }
    local_178 = *(undefined8 *)(param_1 + 0x50);
    local_130 = (int)*(short *)(param_1 + 0x62);
    local_138 = (int)*(short *)(param_1 + 0x60);
    local_140 = *(undefined8 *)(param_1 + 0x58);
    local_150 = *(undefined8 *)(param_1 + 0x48);
    local_158 = CONCAT44(local_158._4_4_,uVar4);
    local_168 = *(undefined8 *)(param_1 + 0x30);
    local_170 = CONCAT44(local_170._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_180 = L"TakeCraftSync::sendFail";
    local_188 = L"cache callback";
    local_148 = local_178;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x74c,
                     L"== CRASH == [%s], %s; failed to compose take craft fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                    );
    local_168 = *(longlong *)(param_1 + 0x38);
    if (local_168 != 0) {
      uVar3 = *(undefined4 *)(local_168 + 0x20);
    }
    local_180 = *(wchar_t **)(param_1 + 0x50);
    local_138 = (int)*(short *)(param_1 + 0x62);
    local_140 = CONCAT44(local_140._4_4_,(int)*(short *)(param_1 + 0x60));
    local_148 = *(undefined8 *)(param_1 + 0x58);
    local_158 = *(undefined8 *)(param_1 + 0x48);
    local_160 = CONCAT44(local_160._4_4_,uVar3);
    local_170 = *(undefined8 *)(param_1 + 0x30);
    local_178 = CONCAT44(local_178._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_188 = L"TakeCraftSync::sendFail";
    local_150 = local_180;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x74c,
                     L"== CRASH == [%s], %s; failed to compose take craft fail packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                     ,L"cache callback");
  }
  else if ((*(longlong *)(param_1 + 0x38) == 0) ||
          (cVar1 = FUN_7ff67410d340(*(longlong *)(param_1 + 0x38),local_118), cVar1 == '\0')) {
    local_160 = *(longlong *)(param_1 + 0x38);
    if (local_160 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(local_160 + 0x20);
    }
    local_178 = *(undefined8 *)(param_1 + 0x50);
    local_130 = (int)*(short *)(param_1 + 0x62);
    local_138 = (int)*(short *)(param_1 + 0x60);
    local_140 = *(undefined8 *)(param_1 + 0x58);
    local_150 = *(undefined8 *)(param_1 + 0x48);
    local_158 = CONCAT44(local_158._4_4_,uVar4);
    local_168 = *(undefined8 *)(param_1 + 0x30);
    local_170 = CONCAT44(local_170._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_180 = L"TakeCraftSync::sendFail";
    local_188 = L"cache callback";
    local_148 = local_178;
    FUN_7ff674131d20(0,L"PropertyTransactionSyncCallback.cpp",0x750,
                     L"== CRASH == [%s], %s; failed to compose take craft fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                    );
    local_168 = *(longlong *)(param_1 + 0x38);
    if (local_168 != 0) {
      uVar3 = *(undefined4 *)(local_168 + 0x20);
    }
    local_180 = *(wchar_t **)(param_1 + 0x50);
    local_138 = (int)*(short *)(param_1 + 0x62);
    local_140 = CONCAT44(local_140._4_4_,(int)*(short *)(param_1 + 0x60));
    local_148 = *(undefined8 *)(param_1 + 0x58);
    local_158 = *(undefined8 *)(param_1 + 0x48);
    local_160 = CONCAT44(local_160._4_4_,uVar3);
    local_170 = *(undefined8 *)(param_1 + 0x30);
    local_178 = CONCAT44(local_178._4_4_,*(undefined4 *)(param_1 + 0x28));
    local_188 = L"TakeCraftSync::sendFail";
    local_150 = local_180;
    FUN_7ff674131110(L"PropertyTransactionSyncCallback.cpp",0x750,
                     L"== CRASH == [%s], %s; failed to compose take craft fail sync result list packet, pcId:0x%I64X, transactionType:%d, transactionId:0x%I64X, syncContext:0x%p, syncCount:%d, gameTid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, rewardExp:%d, maxRewardExp:%d"
                     ,L"cache callback");
  }
  else {
    if (local_110 != (undefined **)0x0) {
      (**(code **)(*local_110 + 8))(local_110,local_108);
    }
    FUN_7ff67410e2e0(param_1,&local_110);
  }
  FUN_7ff674132010(&local_110);
  return;
}



// ===== sub_9F910  Publisher__GetPublisherCode  size=198 =====

uint Publisher__GetPublisherCode(longlong param_1)

{
  int iVar1;
  uint uVar2;
  undefined8 *puVar3;
  
  if (param_1 == 0) {
    FUN_7ff674131d20(0,L"Publisher.cpp",0x33,
                     L"== CRASH == [%s], %s; invalid parameter, publisher:0x%p",L"publisher",
                     L"Publisher::GetPublisherCode",0);
    FUN_7ff674131110(L"Publisher.cpp",0x33,
                     L"== CRASH == [%s], %s; invalid parameter, publisher:0x%p",L"publisher",
                     L"Publisher::GetPublisherCode",0);
  }
  else {
    puVar3 = &DAT_7ff67416cd60;
    uVar2 = 0;
    do {
      iVar1 = (*(code *)0x7614bcfc)(*puVar3,param_1);
      if (iVar1 == 0) {
        return uVar2;
      }
      uVar2 = uVar2 + 1;
      puVar3 = puVar3 + 1;
    } while (uVar2 < 8);
  }
  return 0xffffffff;
}



// ===== sub_A04D0  FragmentPacketConcatenater__Add___failed__add_failed  size=408 =====

undefined8
FragmentPacketConcatenater__Add___failed__add_failed
          (longlong *param_1,longlong param_2,undefined1 *param_3)

{
  short *psVar1;
  int iVar2;
  longlong lVar3;
  char cVar4;
  ushort uVar5;
  short sVar6;
  undefined8 uVar7;
  wchar_t *pwVar8;
  
  lVar3 = *(longlong *)(param_2 + 8);
  *param_3 = 0;
  iVar2 = *(int *)(lVar3 + 4);
  if (iVar2 == 0) {
    cVar4 = FUN_7ff67413aba0(param_1,*(short **)(param_2 + 8) + 1,**(short **)(param_2 + 8) + -2);
    if (cVar4 == '\0') {
      pwVar8 = L"FragmentPacketConcatenater::Add() failed, END_DATA";
      uVar7 = 0xac;
    }
    else {
      if ((int)param_1[2] == *(int *)((longlong)param_1 + 100)) {
LAB_7ff6741205f4:
        *param_3 = 1;
        return 1;
      }
      pwVar8 = L"FragmentPacketConcatenater::Add() failed, Size != total";
      uVar7 = 0xb0;
    }
  }
  else if (iVar2 == -1) {
    if ((int)param_1[2] == 0) {
      pwVar8 = L"FragmentPacketConcatenater::Add() failed, Size = 0";
      uVar7 = 0xb8;
    }
    else {
      cVar4 = FUN_7ff67413aba0(param_1,*(short **)(param_2 + 8) + 1,**(short **)(param_2 + 8) + -2);
      if (cVar4 != '\0') {
        return 1;
      }
      pwVar8 = L"FragmentPacketConcatenater::Add() failed, MORE_DATA";
      uVar7 = 0xbc;
    }
  }
  else if (iVar2 < 1) {
    pwVar8 = L"FragmentPacketConcatenater::Add() failed, total < 0";
    uVar7 = 0xd2;
  }
  else if (((ushort)(**(short **)(param_2 + 8) - 2) - 6 == iVar2) && ((int)param_1[2] == 0)) {
    psVar1 = *(short **)(param_2 + 8) + 1;
    sVar6 = **(short **)(param_2 + 8) + -2;
    uVar5 = (**(code **)(*param_1 + 0x28))(param_1,psVar1,sVar6);
    if (uVar5 < 0x8000) {
      param_1[1] = (longlong)(short)uVar5 + (longlong)psVar1;
      *(int *)(param_1 + 2) = (int)sVar6 - (int)(short)uVar5;
      goto LAB_7ff6741205f4;
    }
    pwVar8 = L"FragmentPacketConcatenater::Add() failed, add failed";
    uVar7 = 0xc4;
  }
  else {
    cVar4 = FUN_7ff67413aba0(param_1,*(short **)(param_2 + 8) + 1,**(short **)(param_2 + 8) + -2);
    if (cVar4 != '\0') {
      return 1;
    }
    pwVar8 = L"FragmentPacketConcatenater::Add() failed, FIRST";
    uVar7 = 0xcc;
  }
  FUN_7ff674131d20(0,L"..\\Packet\\FragmentPacket.cpp",uVar7,pwVar8);
  return 0;
}



// ===== sub_B0430  WorldManager__SetWorldClusterId  size=225 =====

ulonglong WorldManager__SetWorldClusterId(short *param_1,short param_2)

{
  ulonglong uVar1;
  undefined4 uVar2;
  
  if (param_2 < 1) {
    uVar2 = 0x7ff6;
    FUN_7ff674131d20(0,L"WorldManager.cpp",0x20,
                     L"== CRASH == [%s], %s; invalid parameter, worldClusterId:%d",L"world manager",
                     L"WorldManager::SetWorldClusterId",(int)param_2);
    uVar1 = FUN_7ff674131110(L"WorldManager.cpp",0x20,
                             L"== CRASH == [%s], %s; invalid parameter, worldClusterId:%d",
                             L"world manager",L"WorldManager::SetWorldClusterId",
                             CONCAT44(uVar2,(int)param_2));
    return uVar1 & 0xffffffffffffff00;
  }
  if (*param_1 == 0) {
    *param_1 = param_2;
    return 1;
  }
  uVar1 = FUN_7ff674131d20(0,L"WorldManager.cpp",0x25,
                           L"[%s], %s; world cluster id already set, currentWorldClusterId:%d",
                           L"world manager",L"WorldManager::SetWorldClusterId",(int)*param_1);
  return uVar1 & 0xffffffffffffff00;
}



// ===== sub_B0520  WorldManager__AddWorld  size=305 =====

undefined8 WorldManager__AddWorld(longlong param_1,short param_2)

{
  short local_res10 [4];
  undefined4 uVar1;
  undefined1 local_18 [8];
  char local_10;
  
  local_res10[0] = param_2;
  if (param_2 < 1) {
    uVar1 = 0x7ff6;
    FUN_7ff674131d20(0,L"WorldManager.cpp",0x31,
                     L"== CRASH == [%s], %s; invalid parameter, worldId:%d",L"world manager",
                     L"WorldManager::AddWorld",(int)param_2);
    FUN_7ff674131110(L"WorldManager.cpp",0x31,L"== CRASH == [%s], %s; invalid parameter, worldId:%d"
                     ,L"world manager",L"WorldManager::AddWorld",CONCAT44(uVar1,(int)param_2));
    return 0;
  }
  FUN_7ff674130820(param_1 + 8,local_18,local_res10);
  if (local_10 == '\0') {
    FUN_7ff674131d20(0,L"WorldManager.cpp",0x38,L"[%s], %s; failed to add world, worldId:%d",
                     L"world manager",L"WorldManager::AddWorld",(int)param_2);
    return 0;
  }
  *(int *)(param_1 + 0x28) = *(int *)(param_1 + 0x28) + 1;
  FUN_7ff674131d20(1,L"WorldManager.cpp",0x3e,L"[%s], %s; succeeded to add world, worldId:%d",
                   L"world manager",L"WorldManager::AddWorld",(int)param_2);
  return 1;
}



// ===== sub_B0660  WorldManager__ComposeWorldListPacket  size=441 =====

undefined8 WorldManager__ComposeWorldListPacket(short *param_1,longlong param_2,undefined8 param_3)

{
  char cVar1;
  short *psVar2;
  longlong *plVar3;
  longlong lVar4;
  longlong *plVar5;
  short sVar6;
  int iVar7;
  longlong *plVar8;
  
  sVar6 = FUN_7ff6741323c0(param_3,param_2,1,(int)*param_1);
  if (sVar6 == 0) {
    FUN_7ff674131d20(0,L"WorldManager.cpp",0x46,
                     L"[%s], %s; failed to compose world list packet, worldClusterId:%d",
                     L"world manager",L"WorldManager::ComposeWorldListPacket",(int)*param_1);
    return 0;
  }
  FUN_7ff67413a200(param_2,param_3);
  plVar8 = (longlong *)**(longlong **)(param_1 + 8);
  if (plVar8 != *(longlong **)(param_1 + 8)) {
    do {
      lVar4 = plVar8[3];
      sVar6 = FUN_7ff6741323c0(param_3,param_2,1,(int)(short)lVar4);
      if (sVar6 == 0) {
        FUN_7ff674131d20(0,L"WorldManager.cpp",0x4e,
                         L"[%s], %s; failed to compose world list packet, worldId:%d",
                         L"world manager",L"WorldManager::ComposeWorldListPacket",(int)(short)lVar4)
        ;
        return 0;
      }
      iVar7 = *(int *)(param_2 + 0x30 + (longlong)*(int *)(param_2 + 0x3c) * 4) + 1;
      if (*(int *)(param_2 + 0xa0) < 0) {
        *(int *)(param_2 + 0x14) = iVar7;
      }
      else {
        *(int *)((longlong)*(int *)(param_2 + 0xa0) * 0x20 + 0x58 + param_2) = iVar7;
      }
      psVar2 = *(short **)(param_2 + 0x18 + (longlong)*(int *)(param_2 + 0x3c) * 8);
      *psVar2 = *psVar2 + 1;
      if (*(char *)((longlong)plVar8 + 0x1b) == '\0') {
        plVar3 = (longlong *)plVar8[2];
        if (*(char *)((longlong)plVar3 + 0x1b) == '\0') {
          cVar1 = *(char *)(*plVar3 + 0x1b);
          plVar8 = plVar3;
          plVar3 = (longlong *)*plVar3;
          while (cVar1 == '\0') {
            cVar1 = *(char *)(*plVar3 + 0x1b);
            plVar8 = plVar3;
            plVar3 = (longlong *)*plVar3;
          }
        }
        else {
          cVar1 = *(char *)(plVar8[1] + 0x1b);
          plVar5 = (longlong *)plVar8[1];
          plVar3 = plVar8;
          while ((plVar8 = plVar5, cVar1 == '\0' && (plVar3 == (longlong *)plVar8[2]))) {
            cVar1 = *(char *)(plVar8[1] + 0x1b);
            plVar5 = (longlong *)plVar8[1];
            plVar3 = plVar8;
          }
        }
      }
    } while (plVar8 != *(longlong **)(param_1 + 8));
  }
  FUN_7ff67413a4d0(param_2);
  return 1;
}



// ===== sub_B57B0  DbTransaction__Prepare____Not_initialized  size=163 =====

undefined2 DbTransaction__Prepare____Not_initialized(longlong param_1,undefined8 param_2)

{
  short sVar1;
  undefined8 uVar2;
  wchar_t *pwVar3;
  
  if (*(longlong *)(param_1 + 0x10) == 0) {
    pwVar3 = L"DbTransaction::Prepare(), Not initialized";
    uVar2 = 0x147;
  }
  else {
    if (*(char *)(param_1 + 0x19) == '\0') {
      sVar1 = (*(code *)0x7ffdbd9e5fa0)(*(longlong *)(param_1 + 0x10),param_2,0xfffffffd);
      if ((sVar1 == 0) || (sVar1 == 1)) {
        *(undefined1 *)(param_1 + 0x19) = 1;
        return 1;
      }
      FUN_7ff674135df0(param_1,L"SQLPrepare(%s)",param_2);
      return 0;
    }
    pwVar3 = L"DbTransaction::Prepare(), Already called";
    uVar2 = 0x14b;
  }
  FUN_7ff674131d20(0,L"source\\Db.cpp",uVar2,pwVar3);
  return 0;
}



// ===== sub_B5860  DbTransaction__BindParam____Not_initialized  size=319 =====

undefined8
DbTransaction__BindParam____Not_initialized
          (longlong param_1,undefined4 param_2,undefined4 param_3,ulonglong param_4,
          undefined8 param_5,undefined8 param_6,undefined4 param_7,undefined4 param_8,
          undefined8 param_9)

{
  short sVar1;
  undefined8 uVar2;
  wchar_t *pwVar3;
  ulonglong uVar4;
  
  if (*(longlong *)(param_1 + 0x10) == 0) {
    pwVar3 = L"DbTransaction::BindParam(), Not initialized";
    uVar2 = 0x175;
  }
  else {
    if (*(char *)(param_1 + 0x19) != '\0') {
      uVar4 = param_4;
      sVar1 = (*(code *)0x7ffdbd9b0100)();
      if ((sVar1 == 0) || (sVar1 == 1)) {
        uVar2 = 1;
      }
      else {
        FUN_7ff674135df0(param_1,L"SQLBindParameter(%d, %d, %d, %d, %d, %d, %p, %d, %p)",param_2,
                         param_3,param_8,param_7,param_6,uVar4 & 0xffffffff00000000,param_4,param_5,
                         param_9);
        uVar2 = 0;
      }
      return uVar2;
    }
    pwVar3 = L"DbTransaction::BindParam(), Not prepared";
    uVar2 = 0x179;
  }
  FUN_7ff674131d20(0,L"source\\Db.cpp",uVar2,pwVar3);
  return 0;
}



// ===== sub_B59A0  DbTransaction__Execute____Not_initialized  size=113 =====

undefined2 DbTransaction__Execute____Not_initialized(longlong param_1)

{
  short sVar1;
  
  if ((*(longlong *)(param_1 + 0x10) == 0) || (*(char *)(param_1 + 0x19) == '\0')) {
    FUN_7ff674131d20(0,L"source\\Db.cpp",0x19f,L"DbTransaction::Execute(), Not initialized");
    return 0;
  }
  sVar1 = (*(code *)0x7ffdbd9bad00)();
  if ((sVar1 == 0) || (sVar1 == 1)) {
    return 1;
  }
  FUN_7ff674135df0(param_1,L"SQLExecute()");
  return 0;
}



// ===== sub_B5A20  DbTransaction__Fetch____Not_initialized  size=133 =====

undefined8 DbTransaction__Fetch____Not_initialized(longlong param_1)

{
  short sVar1;
  undefined8 uVar2;
  
  if (*(longlong *)(param_1 + 0x10) == 0) {
    FUN_7ff674131d20(0,L"source\\Db.cpp",0x1b1,L"DbTransaction::Fetch(), Not initialized");
    return 0xffffffff;
  }
  sVar1 = (*(code *)0x7ffdbd9b9a20)();
  uVar2 = 0xffffffff;
  if ((sVar1 == -1) || (uVar2 = 1, sVar1 == 1)) {
    FUN_7ff674135df0(param_1,L"SQLFetch()");
  }
  else if (sVar1 != 0) {
    return 0;
  }
  return uVar2;
}



// ===== sub_B5D00  DbConnection__initStatement____Connection_is_not_initialized  size=178 =====

ushort DbConnection__initStatement____Connection_is_not_initialized(longlong param_1)

{
  undefined2 in_AX;
  undefined1 uVar3;
  ushort uVar1;
  short sVar2;
  undefined1 extraout_AH;
  
  uVar3 = (undefined1)((ushort)in_AX >> 8);
  if (*(longlong *)(param_1 + 8) == 0) {
    uVar1 = FUN_7ff674131d20(0,L"source\\Db.cpp",0x226,
                             L"DbConnection::initStatement(), Connection is not initialized");
    return uVar1 & 0xff00;
  }
  if (*(longlong *)(param_1 + 0x10) == 0) {
    sVar2 = (*(code *)0x7ffdbd9c26a0)(3,*(longlong *)(param_1 + 8),param_1 + 0x10);
    if ((sVar2 != 0) && (sVar2 != 1)) {
      uVar1 = FUN_7ff674135dc0(param_1,L"SQLAllocHandle(SQL_HANDLE_STMT, %p)",
                               *(undefined8 *)(param_1 + 8));
      return uVar1 & 0xff00;
    }
    (*(code *)0x7ffdbd9ae740)(*(undefined8 *)(param_1 + 0x10),7);
    (*(code *)0x7ffdbd9ae740)(*(undefined8 *)(param_1 + 0x10),0,10);
    uVar3 = extraout_AH;
  }
  return CONCAT11(uVar3,1);
}


