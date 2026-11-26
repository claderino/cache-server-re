// #### module: cache   (3 functions) ####

// ===== sub_AC8F0  PcCache__FetchGameSyncPcData  size=1998 =====

undefined8 PcCache__FetchGameSyncPcData(longlong *param_1,longlong param_2)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  char cVar5;
  ushort uVar6;
  short sVar7;
  int iVar8;
  uint uVar9;
  undefined8 uVar10;
  longlong lVar11;
  longlong *plVar12;
  longlong *plVar13;
  undefined8 uVar14;
  longlong lVar15;
  int iVar16;
  longlong local_res18;
  undefined8 local_58;
  longlong local_50;
  
  uVar10 = (**(code **)(*param_1 + 0x30))();
  iVar16 = *(int *)(DAT_7ff6742205a0 + 0x730);
  cVar5 = FUN_7ff674132730(param_2 + 8,param_2 + 0x48,&local_58);
  lVar15 = local_50;
  if (cVar5 == '\0') {
    FUN_7ff674131d20(0,L"PcCache.cpp",0x2d9,L"[%s], %s; failed to reserve packet, pcId:0x%I64X",
                     L"pc cache",L"PcCache::FetchGameSyncPcData",uVar10);
    return 0;
  }
  cVar5 = (**(code **)(*param_1 + 0x28))(param_1,local_50,local_58);
  if (cVar5 == '\0') {
    FUN_7ff674131d20(0,L"PcCache.cpp",0x2dd,
                     L"[%s], %s; failed to fetch creature property data, pcId:0x%I64X",L"pc cache",
                     L"PcCache::FetchGameSyncPcData",uVar10);
  }
  else {
    iVar8 = (**(code **)(param_1[0x10] + 0x30))(param_1 + 0x10);
    if ((0x6f < iVar8) || (param_1[0x13] == 0)) {
      lVar11 = (**(code **)(param_1[0x10] + 0x28))(param_1 + 0x10);
      uVar6 = *(ushort *)
               (((undefined8 *)param_1[0x13])[3] + (longlong)*(short *)(lVar11 + 0x5058) * 2);
      if ((uVar6 & 1) != 0) {
        if (**(char **)param_1[0x13] == '\x01') {
          uVar9 = (uint)(uVar6 >> 1);
        }
        else {
          uVar9 = (uVar6 >> 1) + 2;
        }
        *(undefined8 *)((int)uVar9 + lVar15) = 0;
        FUN_7ff674132920(param_2 + 8,param_2 + 0x48,&local_58);
        FUN_7ff6740cc460(param_2);
        lVar15 = (longlong)iVar16 * 0x10;
        iVar16 = 0;
        local_res18 = 0;
        if (0 < *(int *)(&DAT_7ff6742173f8 + lVar15)) {
          do {
            plVar12 = (longlong *)
                      (**(code **)(*param_1 + 0x88))
                                (param_1,*(undefined1 *)
                                          (local_res18 + *(longlong *)(&DAT_7ff6742173f0 + lVar15)))
            ;
            if (plVar12 == (longlong *)0x0) {
              FUN_7ff674131d20(0,L"PcCache.cpp",0x2f6,
                               L"[%s], %s; no such cache children, pcId:0x%I64X, type:%d",
                               L"pc cache",L"PcCache::FetchGameSyncPcData",uVar10,
                               (int)*(char *)((longlong)iVar16 +
                                             *(longlong *)(&DAT_7ff6742173f0 + lVar15)));
              return 0;
            }
            uVar6 = FUN_7ff6740cc510(param_2);
            if (uVar6 < 2) {
              FUN_7ff674132240(param_2 + 8,param_2 + 0x48);
            }
            cVar5 = (**(code **)(*plVar12 + 0x10))(plVar12);
            sVar7 = FUN_7ff674097190(param_2,1,(int)cVar5);
            if (sVar7 == 0) {
              cVar5 = (**(code **)(*plVar12 + 0x10))(plVar12);
              FUN_7ff674131d20(0,L"PcCache.cpp",0x2fe,
                               L"[%s], %s; failed to compose packet, pcId:0x%I64X, type:%d",
                               L"pc cache",L"PcCache::FetchGameSyncPcData",uVar10,(int)cVar5);
              return 0;
            }
            FUN_7ff6740cc460(param_2);
            cVar5 = (**(code **)(*plVar12 + 0x18))(plVar12);
            if (cVar5 == '\0') {
              puVar1 = (undefined8 *)plVar12[2];
              puVar2 = (undefined8 *)*puVar1;
              while (puVar2 != puVar1) {
                plVar13 = (longlong *)puVar2[4];
                lVar11 = (**(code **)(*plVar13 + 0x48))(plVar13);
                if (*(longlong *)(lVar11 + 0x18) == 0) {
                  iVar8 = 0;
                }
                else {
                  lVar11 = (**(code **)(*plVar13 + 0x48))(plVar13);
                  iVar8 = (int)*(short *)(*(longlong *)(lVar11 + 0x18) + 10);
                }
                uVar6 = FUN_7ff6740cc510(param_2);
                if ((ulonglong)uVar6 <= (longlong)iVar8 + 10U) {
                  FUN_7ff674132240(param_2 + 8,param_2 + 0x48);
                }
                uVar14 = (**(code **)(*(longlong *)puVar2[4] + 0x30))();
                sVar7 = FUN_7ff674097190(param_2,1,uVar14);
                if (sVar7 == 0) {
                  uVar14 = (**(code **)(*(longlong *)puVar2[4] + 0x30))();
                  cVar5 = (**(code **)(*plVar12 + 0x10))(plVar12);
                  FUN_7ff674131d20(0,L"PcCache.cpp",0x327,
                                   L"[%s], %s; failed to compose packet, pcId:0x%I64X, type:%d, key:0x%I64X"
                                   ,L"pc cache",L"PcCache::FetchGameSyncPcData",uVar10,(int)cVar5,
                                   uVar14);
                  return 0;
                }
                cVar5 = FUN_7ff674132730(param_2 + 8,param_2 + 0x48,&local_58);
                lVar11 = *(longlong *)puVar2[4];
                if (cVar5 == '\0') {
                  uVar14 = (**(code **)(lVar11 + 0x30))();
                  cVar5 = (**(code **)(*plVar12 + 0x10))(plVar12);
                  FUN_7ff674131d20(0,L"PcCache.cpp",0x32c,
                                   L"[%s], %s; failed to reserve packet, pcId:0x%I64X, type:%d, key:0x%I64X"
                                   ,L"pc cache",L"PcCache::FetchGameSyncPcData",uVar10,(int)cVar5,
                                   uVar14);
                  return 0;
                }
                cVar5 = (**(code **)(lVar11 + 0x28))((longlong *)puVar2[4],local_50,local_58);
                if (cVar5 == '\0') {
                  uVar14 = (**(code **)(*(longlong *)puVar2[4] + 0x30))();
                  cVar5 = (**(code **)(*plVar12 + 0x10))(plVar12);
                  FUN_7ff674131d20(0,L"PcCache.cpp",0x330,
                                   L"[%s], %s; failed to fetch child property data, pcId:0x%I64X, type:%d, key:0x%I64X"
                                   ,L"pc cache",L"PcCache::FetchGameSyncPcData",uVar10,(int)cVar5,
                                   uVar14);
                  return 0;
                }
                FUN_7ff674132920(param_2 + 8,param_2 + 0x48,&local_58);
                FUN_7ff6740cc4b0(param_2);
                if (*(char *)((longlong)puVar2 + 0x29) == '\0') {
                  puVar3 = (undefined8 *)puVar2[2];
                  if (*(char *)((longlong)puVar3 + 0x29) == '\0') {
                    cVar5 = *(char *)((longlong)*puVar3 + 0x29);
                    puVar2 = puVar3;
                    puVar3 = (undefined8 *)*puVar3;
                    while (cVar5 == '\0') {
                      cVar5 = *(char *)((longlong)*puVar3 + 0x29);
                      puVar2 = puVar3;
                      puVar3 = (undefined8 *)*puVar3;
                    }
                  }
                  else {
                    cVar5 = *(char *)((longlong)puVar2[1] + 0x29);
                    puVar4 = (undefined8 *)puVar2[1];
                    puVar3 = puVar2;
                    while ((puVar2 = puVar4, cVar5 == '\0' && (puVar3 == (undefined8 *)puVar2[2])))
                    {
                      cVar5 = *(char *)((longlong)puVar2[1] + 0x29);
                      puVar4 = (undefined8 *)puVar2[1];
                      puVar3 = puVar2;
                    }
                  }
                }
              }
            }
            else {
              plVar13 = (longlong *)(**(code **)(*plVar12 + 0x38))(plVar12,uVar10);
              iVar8 = FUN_7ff674129450(plVar13);
              uVar6 = FUN_7ff6740cc510(param_2);
              if ((ulonglong)uVar6 <= (longlong)iVar8 + 10U) {
                FUN_7ff674132240(param_2 + 8,param_2 + 0x48);
              }
              uVar14 = (**(code **)(*plVar13 + 0x30))(plVar13);
              sVar7 = FUN_7ff674097190(param_2,1,uVar14);
              if (sVar7 == 0) {
                uVar14 = (**(code **)(*plVar13 + 0x30))(plVar13);
                cVar5 = (**(code **)(*plVar12 + 0x10))(plVar12);
                FUN_7ff674131d20(0,L"PcCache.cpp",0x30d,
                                 L"[%s], %s; failed to compose packet, pcId:0x%I64X, type:%d, key:0x%I64X"
                                 ,L"pc cache",L"PcCache::FetchGameSyncPcData",uVar10,(int)cVar5,
                                 uVar14);
                return 0;
              }
              cVar5 = FUN_7ff674132730(param_2 + 8,param_2 + 0x48,&local_58);
              if (cVar5 == '\0') {
                uVar14 = (**(code **)(*plVar13 + 0x30))(plVar13);
                cVar5 = (**(code **)(*plVar12 + 0x10))(plVar12);
                FUN_7ff674131d20(0,L"PcCache.cpp",0x312,
                                 L"[%s], %s; failed to reserve packet, pcId:0x%I64X, type:%d, key:0x%I64X"
                                 ,L"pc cache",L"PcCache::FetchGameSyncPcData",uVar10,(int)cVar5,
                                 uVar14);
                return 0;
              }
              cVar5 = (**(code **)(*plVar13 + 0x28))(plVar13,local_50,local_58);
              if (cVar5 == '\0') {
                uVar14 = (**(code **)(*plVar13 + 0x30))(plVar13);
                cVar5 = (**(code **)(*plVar12 + 0x10))(plVar12);
                FUN_7ff674131d20(0,L"PcCache.cpp",0x316,
                                 L"[%s], %s; failed to fetch child property data, pcId:0x%I64X, type:%d, key:0x%I64X"
                                 ,L"pc cache",L"PcCache::FetchGameSyncPcData",uVar10,(int)cVar5,
                                 uVar14);
                return 0;
              }
              FUN_7ff674132920(param_2 + 8,param_2 + 0x48,&local_58);
              FUN_7ff6740cc4b0(param_2);
            }
            FUN_7ff67413a4d0(param_2 + 0x48);
            FUN_7ff6740cc4b0(param_2);
            local_res18 = local_res18 + 1;
            iVar16 = iVar16 + 1;
          } while (iVar16 < *(int *)(&DAT_7ff6742173f8 + lVar15));
        }
        FUN_7ff67413a4d0(param_2 + 0x48);
        return 1;
      }
    }
    FUN_7ff674131d20(0,L"PcCache.cpp",0x2e8,
                     L"[%s], %s; failed to get money diff syncbuffer data offset, pcId:0x%I64X",
                     L"pc cache",L"PcCache::FetchGameSyncPcData",uVar10);
  }
  return 0;
}



// ===== sub_AE210  PcCache__loadChildren  size=454 =====

undefined8 PcCache__loadChildren(longlong *param_1,longlong *param_2)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  longlong *plVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  int local_res8 [2];
  
  lVar1 = *param_1;
  local_res8[0] = 0;
  uVar3 = (**(code **)(*param_2 + 0x50))(param_2);
  plVar4 = (longlong *)(**(code **)(lVar1 + 0x88))(param_1,uVar3);
  cVar2 = FUN_7ff674137a40(param_1 + 0x10,plVar4,param_2,local_res8);
  if (cVar2 == '\0') {
    uVar5 = (**(code **)(*param_2 + 0x60))(param_2);
    uVar3 = (**(code **)(*param_2 + 0x50))(param_2);
    uVar6 = (**(code **)(*param_1 + 0x30))(param_1);
    FUN_7ff674131d20(0,L"PcCache.cpp",0x3a7,
                     L"[%s], %s; failed to load data, pcId:0x%I64X, type:%d, typeName:%s",
                     L"pc cache",L"PcCache::loadChildren",uVar6,uVar3,uVar5);
    uVar5 = 0;
  }
  else {
    cVar2 = (**(code **)(*plVar4 + 0x18))(plVar4);
    if ((cVar2 == '\0') || (local_res8[0] != 0)) {
      uVar5 = (**(code **)(*param_2 + 0x60))(param_2);
      uVar3 = (**(code **)(*param_2 + 0x50))(param_2);
      uVar6 = (**(code **)(*param_1 + 0x30))(param_1);
      FUN_7ff674131d20(1,L"PcCache.cpp",0x3b0,
                       L"[%s], %s; succeeded to load data, pcId:0x%I64X, type:%d, typeName:%s, count:%d"
                       ,L"pc cache",L"PcCache::loadChildren",uVar6,uVar3,uVar5,local_res8[0]);
      uVar5 = 1;
    }
    else {
      uVar5 = (**(code **)(*param_2 + 0x60))(param_2);
      uVar3 = (**(code **)(*param_2 + 0x50))(param_2);
      uVar6 = (**(code **)(*param_1 + 0x30))(param_1);
      FUN_7ff674131d20(0,L"PcCache.cpp",0x3ac,
                       L"[%s], %s; no such single child, pcId:0x%I64X, type:%d, typeName:%s, count:%d"
                       ,L"pc cache",L"PcCache::loadChildren",uVar6,uVar3,uVar5,0);
      uVar5 = 0;
    }
  }
  return uVar5;
}



// ===== sub_AED70  PcCache__loadNonPropertyData  size=198 =====

undefined8 PcCache__loadNonPropertyData(longlong *param_1)

{
  char cVar1;
  undefined8 uVar2;
  undefined4 local_res8 [8];
  undefined8 in_stack_ffffffffffffffe8;
  undefined4 uVar3;
  
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffe8 >> 0x20);
  local_res8[0] = 0;
  uVar2 = (**(code **)(*param_1 + 0x30))();
  cVar1 = FUN_7ff6740a0330(local_res8,uVar2,param_1[0x24]);
  if (cVar1 == '\0') {
    uVar2 = (**(code **)(*param_1 + 0x30))();
    FUN_7ff674131d20(0,L"PcCache.cpp",0x4aa,
                     L"[%s], %s; failed to load post list, dbRetValue:%d, pcId:0x%I64X",L"pc cache",
                     L"PcCache::loadNonPropertyData",CONCAT44(uVar3,local_res8[0]),uVar2);
    return 1;
  }
  uVar2 = (**(code **)(*param_1 + 0x30))(param_1);
  FUN_7ff674131d20(1,L"PcCache.cpp",0x4ae,L"[%s], %s; succeeded to load post list, pcId:0x%I64X",
                   L"pc cache",L"PcCache::loadNonPropertyData",uVar2);
  return 1;
}


