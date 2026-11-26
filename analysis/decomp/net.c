// #### module: net   (11 functions) ####

// ===== sub_6AD80  EconomyChannel__GetWid  size=218 =====

undefined2 EconomyChannel__GetWid(longlong param_1)

{
  longlong lVar1;
  undefined2 uVar2;
  
  uVar2 = 0;
  if (param_1 == 0) {
    FUN_7ff674131d20(0,L"EconomyChannel.cpp",0x2a,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"economy channel",
                     L"EconomyChannel::GetWid",0);
    FUN_7ff674131110(L"EconomyChannel.cpp",0x2a,
                     L"== CRASH == [%s], %s; invalid parameter, session:0x%p",L"economy channel",
                     L"EconomyChannel::GetWid",0);
    return 0;
  }
  if ((*(longlong *)(param_1 + 0xc0) != 0) && (*(char *)(param_1 + 0xd0) == '\0')) {
    FUN_7ff674081130(*(longlong *)(param_1 + 0xc0),L"source\\Session.cpp",0x407);
    lVar1 = *(longlong *)(param_1 + 0xc0);
    if (lVar1 != 0) {
      uVar2 = *(undefined2 *)(lVar1 + 0x28);
      FUN_7ff674081210(lVar1,L"source\\Session.cpp",0x40f);
    }
  }
  return uVar2;
}



// ===== sub_6AEB0  EconomyChannelManager__initChannelManager  size=395 =====

undefined8 EconomyChannelManager__initChannelManager(int *param_1)

{
  int iVar1;
  int *piVar2;
  undefined8 uVar3;
  int *piVar4;
  
  if ((*(longlong *)(param_1 + 2) == 0) && (*(longlong *)(param_1 + 4) == 0)) {
    iVar1 = *param_1;
    piVar2 = (int *)(**(code **)(*DAT_7ff67421fd50 + 0x18))
                              (DAT_7ff67421fd50,(longlong)iVar1 * 0x28 + 8,L"EconomyChannel.cpp",
                               0x61);
    piVar4 = (int *)0x0;
    if (piVar2 == (int *)0x0) {
      piVar2 = (int *)0x0;
    }
    else {
      *piVar2 = iVar1;
      piVar2 = piVar2 + 2;
      _eh_vector_constructor_iterator_(piVar2,0x28,iVar1,FUN_7ff6740ea450,FUN_7ff6740ea470);
    }
    *(int **)(param_1 + 2) = piVar2;
    iVar1 = *param_1;
    piVar2 = (int *)(**(code **)(*DAT_7ff67421fd50 + 0x18))
                              (DAT_7ff67421fd50,(longlong)iVar1 * 0x20 + 8,L"EconomyChannel.cpp",
                               0x62);
    if (piVar2 != (int *)0x0) {
      *piVar2 = iVar1;
      piVar4 = piVar2 + 2;
      _eh_vector_constructor_iterator_(piVar4,0x20,iVar1,FUN_7ff6740ebce0,FUN_7ff6740eae60);
    }
    *(int **)(param_1 + 4) = piVar4;
    uVar3 = 1;
  }
  else {
    FUN_7ff674131d20(0,L"EconomyChannel.cpp",0x5d,
                     L"== CRASH == [%s], %s; economy channel manager is already initialized, lockList:0x%p, containerList:0x%p"
                     ,L"economy channel",L"EconomyChannelManager::initChannelManager",
                     *(longlong *)(param_1 + 2),*(undefined8 *)(param_1 + 4),0xfffffffffffffffe);
    FUN_7ff674131110(L"EconomyChannel.cpp",0x5d,
                     L"== CRASH == [%s], %s; economy channel manager is already initialized, lockList:0x%p, containerList:0x%p"
                     ,L"economy channel",L"EconomyChannelManager::initChannelManager",
                     *(undefined8 *)(param_1 + 2),*(undefined8 *)(param_1 + 4));
    uVar3 = 0;
  }
  return uVar3;
}



// ===== sub_6B040  EconomyChannelManager__GetEconomyChannel  size=621 =====

longlong EconomyChannelManager__GetEconomyChannel(int *param_1,short param_2)

{
  char cVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined8 **ppuVar4;
  undefined8 *puVar5;
  longlong lVar6;
  longlong lVar7;
  longlong lVar8;
  int iVar9;
  undefined8 *local_res18;
  undefined8 *local_res20;
  undefined4 uVar10;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar11;
  
  uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  if (param_2 < 1) {
    uVar10 = 0x7ff6;
    FUN_7ff674131d20(0,L"EconomyChannel.cpp",0x6a,L"== CRASH == [%s], %s; invalid parameter, wid:%d"
                     ,L"economy channel",L"EconomyChannelManager::GetEconomyChannel",
                     CONCAT44(uVar11,(int)param_2));
    FUN_7ff674131110(L"EconomyChannel.cpp",0x6a,L"== CRASH == [%s], %s; invalid parameter, wid:%d",
                     L"economy channel",L"EconomyChannelManager::GetEconomyChannel",
                     CONCAT44(uVar10,(int)param_2));
    return 0;
  }
  lVar2 = *(longlong *)(param_1 + 2);
  if ((lVar2 == 0) || (*(longlong *)(param_1 + 4) == 0)) {
    FUN_7ff674131d20(0,L"EconomyChannel.cpp",0x6e,
                     L"== CRASH == [%s], %s; invalid world channel manager, lockList:0x%p, containerList:0x%p"
                     ,L"economy channel",L"EconomyChannelManager::GetEconomyChannel",lVar2,
                     *(undefined8 *)(param_1 + 4));
    FUN_7ff674131110(L"EconomyChannel.cpp",0x6e,
                     L"== CRASH == [%s], %s; invalid world channel manager, lockList:0x%p, containerList:0x%p"
                     ,L"economy channel",L"EconomyChannelManager::GetEconomyChannel",
                     *(undefined8 *)(param_1 + 2),*(undefined8 *)(param_1 + 4));
    return 0;
  }
  iVar9 = (int)param_2;
  lVar8 = 0;
  lVar6 = (longlong)(iVar9 % *param_1);
  (*(code *)0x7ffddd12d780)(lVar2 + lVar6 * 0x28);
  lVar2 = *(longlong *)(param_1 + 4);
  lVar7 = lVar6 * 0x20;
  local_res18 = *(undefined8 **)(lVar2 + 8 + lVar7);
  puVar5 = (undefined8 *)local_res18[1];
  cVar1 = *(char *)((longlong)puVar5 + 0x29);
  while (cVar1 == '\0') {
    if (*(short *)(puVar5 + 3) < param_2) {
      puVar3 = (undefined8 *)puVar5[2];
      puVar5 = local_res18;
    }
    else {
      puVar3 = (undefined8 *)*puVar5;
    }
    local_res18 = puVar5;
    puVar5 = puVar3;
    cVar1 = *(char *)((longlong)puVar3 + 0x29);
  }
  puVar5 = *(undefined8 **)(lVar2 + 8 + lVar7);
  if ((local_res18 == puVar5) || (param_2 < *(short *)(local_res18 + 3))) {
    local_res20 = puVar5;
    ppuVar4 = &local_res20;
  }
  else {
    ppuVar4 = &local_res18;
  }
  if (*ppuVar4 != *(undefined8 **)(lVar2 + 8 + lVar7)) {
    lVar8 = (*ppuVar4)[4];
    if (lVar8 == 0) {
      (*(code *)0x7ffddd12d880)(*(longlong *)(param_1 + 2) + lVar6 * 0x28);
      uVar10 = 0x7ff6;
      FUN_7ff674131d20(0,L"EconomyChannel.cpp",0x7b,
                       L"== CRASH == [%s], %s; world channel is null, wid:%d, economyChannel:0x%p",
                       L"economy channel",L"EconomyChannelManager::GetEconomyChannel",
                       CONCAT44(uVar11,iVar9),0);
      FUN_7ff674131110(L"EconomyChannel.cpp",0x7b,
                       L"== CRASH == [%s], %s; world channel is null, wid:%d, economyChannel:0x%p",
                       L"economy channel",L"EconomyChannelManager::GetEconomyChannel",
                       CONCAT44(uVar10,iVar9),0);
      return 0;
    }
    FUN_7ff674081130(lVar8,L"EconomyChannel.cpp",0x7e);
  }
  (*(code *)0x7ffddd12d880)(*(longlong *)(param_1 + 2) + lVar6 * 0x28);
  return lVar8;
}



// ===== sub_6B2B0  EconomyChannelManager__AddEconomyChannel  size=610 =====

bool EconomyChannelManager__AddEconomyChannel(int *param_1,longlong param_2)

{
  short sVar1;
  undefined8 uVar2;
  longlong lVar3;
  longlong lVar4;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar5;
  short local_38 [4];
  longlong local_30;
  undefined1 local_28 [8];
  char local_20;
  
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  if (param_2 == 0) {
    FUN_7ff674131d20(0,L"EconomyChannel.cpp",0x88,
                     L"== CRASH == [%s], %s; invalid parameter, worldChannel:0x%p",
                     L"economy channel",L"EconomyChannelManager::AddEconomyChannel",0);
    FUN_7ff674131110(L"EconomyChannel.cpp",0x88,
                     L"== CRASH == [%s], %s; invalid parameter, worldChannel:0x%p",
                     L"economy channel",L"EconomyChannelManager::AddEconomyChannel",0);
    return false;
  }
  lVar4 = *(longlong *)(param_1 + 2);
  if ((lVar4 == 0) || (*(longlong *)(param_1 + 4) == 0)) {
    FUN_7ff674131d20(0,L"EconomyChannel.cpp",0x8c,
                     L"== CRASH == [%s], %s; invalid world channel manager, lockList:0x%p, containerList:0x%p"
                     ,L"economy channel",L"EconomyChannelManager::AddEconomyChannel",lVar4,
                     *(undefined8 *)(param_1 + 4));
    FUN_7ff674131110(L"EconomyChannel.cpp",0x8c,
                     L"== CRASH == [%s], %s; invalid world channel manager, lockList:0x%p, containerList:0x%p"
                     ,L"economy channel",L"EconomyChannelManager::AddEconomyChannel",
                     *(undefined8 *)(param_1 + 2),*(undefined8 *)(param_1 + 4));
    return false;
  }
  sVar1 = *(short *)(param_2 + 0x28);
  if (sVar1 < 1) {
    FUN_7ff674131d20(0,L"EconomyChannel.cpp",0x92,L"[%s], %s; invalid world Id, wid:%d",
                     L"economy channel",L"EconomyChannelManager::AddEconomyChannel",
                     CONCAT44(uVar5,(int)sVar1));
    return false;
  }
  lVar3 = (longlong)((int)sVar1 % *param_1);
  (*(code *)0x7ffddd12d780)(lVar4 + lVar3 * 0x28);
  lVar4 = lVar3 * 0x20 + *(longlong *)(param_1 + 4);
  local_38[0] = sVar1;
  local_30 = param_2;
  uVar2 = FUN_7ff6740ec4a0(lVar4,local_38);
  FUN_7ff6740ec370(lVar4,local_28,uVar2);
  if (local_20 != '\0') {
    FUN_7ff674081130(param_2,L"EconomyChannel.cpp",0xa1);
    LOCK();
    param_1[6] = param_1[6] + 1;
    UNLOCK();
    (*(code *)0x7ffddd12d880)(*(longlong *)(param_1 + 2) + lVar3 * 0x28);
  }
  else {
    (*(code *)0x7ffddd12d880)(*(longlong *)(param_1 + 2) + lVar3 * 0x28);
    FUN_7ff674131d20(0,L"EconomyChannel.cpp",0x9d,L"[%s], %s; failed to add world channel, wid:%d",
                     L"economy channel",L"EconomyChannelManager::AddEconomyChannel",
                     CONCAT44(uVar5,(int)sVar1));
  }
  return local_20 != '\0';
}



// ===== sub_6B520  EconomyChannelManager__RemoveEconomyChannel  size=711 =====

undefined8 EconomyChannelManager__RemoveEconomyChannel(int *param_1,short param_2)

{
  char cVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  longlong lVar6;
  undefined8 **ppuVar7;
  int iVar8;
  undefined8 *local_res18;
  undefined8 *local_res20;
  undefined4 uVar9;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar10;
  undefined1 local_28 [16];
  
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  if (param_2 < 1) {
    uVar9 = 0x7ff6;
    FUN_7ff674131d20(0,L"EconomyChannel.cpp",0xad,L"== CRASH == [%s], %s; invalid parameter, wid:%d"
                     ,L"economy channel",L"EconomyChannelManager::RemoveEconomyChannel",
                     CONCAT44(uVar10,(int)param_2));
    FUN_7ff674131110(L"EconomyChannel.cpp",0xad,L"== CRASH == [%s], %s; invalid parameter, wid:%d",
                     L"economy channel",L"EconomyChannelManager::RemoveEconomyChannel",
                     CONCAT44(uVar9,(int)param_2));
    return 0;
  }
  lVar2 = *(longlong *)(param_1 + 2);
  if ((lVar2 == 0) || (*(longlong *)(param_1 + 4) == 0)) {
    FUN_7ff674131d20(0,L"EconomyChannel.cpp",0xb1,
                     L"== CRASH == [%s], %s; invalid world channel manager, lockList:0x%p, containerList:0x%p"
                     ,L"economy channel",L"EconomyChannelManager::RemoveEconomyChannel",lVar2,
                     *(undefined8 *)(param_1 + 4));
    FUN_7ff674131110(L"EconomyChannel.cpp",0xb1,
                     L"== CRASH == [%s], %s; invalid world channel manager, lockList:0x%p, containerList:0x%p"
                     ,L"economy channel",L"EconomyChannelManager::RemoveEconomyChannel",
                     *(undefined8 *)(param_1 + 2),*(undefined8 *)(param_1 + 4));
    return 0;
  }
  iVar8 = (int)param_2;
  lVar6 = (longlong)(iVar8 % *param_1);
  (*(code *)0x7ffddd12d780)(lVar2 + lVar6 * 0x28);
  puVar3 = *(undefined8 **)(lVar6 * 0x20 + 8 + *(longlong *)(param_1 + 4));
  cVar1 = *(char *)((longlong)puVar3[1] + 0x29);
  local_res18 = puVar3;
  puVar5 = (undefined8 *)puVar3[1];
  while (cVar1 == '\0') {
    if (*(short *)(puVar5 + 3) < param_2) {
      puVar4 = (undefined8 *)puVar5[2];
      puVar5 = local_res18;
    }
    else {
      puVar4 = (undefined8 *)*puVar5;
    }
    local_res18 = puVar5;
    puVar5 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x29);
  }
  if ((local_res18 == puVar3) || (param_2 < *(short *)(local_res18 + 3))) {
    local_res20 = puVar3;
    ppuVar7 = &local_res20;
  }
  else {
    ppuVar7 = &local_res18;
  }
  if (*ppuVar7 == puVar3) {
    (*(code *)0x7ffddd12d880)(*(longlong *)(param_1 + 2) + lVar6 * 0x28);
    FUN_7ff674131d20(0,L"EconomyChannel.cpp",0xbb,L"[%s], %s; no such world channel, wid:%d",
                     L"economy channel",L"EconomyChannelManager::RemoveEconomyChannel",
                     CONCAT44(uVar10,iVar8));
  }
  else {
    lVar2 = (*ppuVar7)[4];
    if (lVar2 != 0) {
      FUN_7ff6740ebd40(lVar6 * 0x20 + *(longlong *)(param_1 + 4),local_28);
      FUN_7ff674081210(lVar2,L"EconomyChannel.cpp",199);
      LOCK();
      param_1[6] = param_1[6] + -1;
      UNLOCK();
      (*(code *)0x7ffddd12d880)(*(longlong *)(param_1 + 2) + lVar6 * 0x28);
      return 1;
    }
    (*(code *)0x7ffddd12d880)(*(longlong *)(param_1 + 2) + lVar6 * 0x28);
    uVar9 = 0x7ff6;
    FUN_7ff674131d20(0,L"EconomyChannel.cpp",0xc2,
                     L"== CRASH == [%s], %s; world channel is null, wid:%d, worldChannel:0x%p",
                     L"economy channel",L"EconomyChannelManager::RemoveEconomyChannel",
                     CONCAT44(uVar10,iVar8),0);
    FUN_7ff674131110(L"EconomyChannel.cpp",0xc2,
                     L"== CRASH == [%s], %s; world channel is null, wid:%d, worldChannel:0x%p",
                     L"economy channel",L"EconomyChannelManager::RemoveEconomyChannel",
                     CONCAT44(uVar9,iVar8),0);
  }
  return 0;
}



// ===== sub_6B7F0  EconomySessionHandler__OnAccept  size=90 =====

undefined8 EconomySessionHandler__OnAccept(undefined8 param_1,longlong param_2)

{
  undefined8 uVar1;
  
  uVar1 = *(undefined8 *)(param_2 + 0x68);
  FUN_7ff674131d20(3,L"EconomyChannel.cpp",0xd5,
                   L"[%s], %s; accepted economy session, sessionId:0x%I64X, portId:%u, sessionIndex:%u"
                   ,L"economy channel",L"EconomySessionHandler::OnAccept",uVar1,
                   (int)((ulonglong)uVar1 >> 0x20),(int)uVar1);
  return 1;
}



// ===== sub_6B850  EconomySessionHandler__OnConnect  size=87 =====

ulonglong EconomySessionHandler__OnConnect(undefined8 param_1,longlong param_2)

{
  undefined8 uVar1;
  ulonglong uVar2;
  
  uVar1 = *(undefined8 *)(param_2 + 0x68);
  uVar2 = FUN_7ff674131d20(0,L"EconomyChannel.cpp",0xdb,
                           L"[%s], %s; cannot use EconomySessionHandler::OnConnect handler, sessionId:0x%I64X, portId:%u, sessionIndex:%u"
                           ,L"economy channel",L"EconomySessionHandler::OnConnect",uVar1,
                           (int)((ulonglong)uVar1 >> 0x20),(int)uVar1);
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_6B8B0  EconomySessionHandler__OnClose  size=332 =====

void EconomySessionHandler__OnClose(undefined8 param_1,longlong param_2)

{
  longlong *plVar1;
  undefined8 uVar2;
  longlong lVar3;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar4;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar5;
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  if ((*(longlong *)(param_2 + 0xc0) != 0) && (*(char *)(param_2 + 0xd0) == '\0')) {
    FUN_7ff674081130(*(longlong *)(param_2 + 0xc0),L"source\\Session.cpp",0x407);
    plVar1 = *(longlong **)(param_2 + 0xc0);
    if (plVar1 != (longlong *)0x0) {
      lVar3 = plVar1[5];
      EconomyChannelManager__RemoveEconomyChannel
                (*(undefined8 *)(DAT_7ff6742205a0 + 0x898),(short)lVar3);
      (**(code **)(*plVar1 + 0x28))(plVar1,param_2,0);
      FUN_7ff674081210(plVar1,L"EconomyChannel.cpp",0xe7);
      uVar2 = *(undefined8 *)(param_2 + 0x68);
      FUN_7ff674131d20(3,L"EconomyChannel.cpp",0xe9,
                       L"[%s], %s; closed connection with economy session, wid:%d, sessionId:0x%I64X, portId:%u, sessionIndex:%u"
                       ,L"economy channel",L"EconomySessionHandler::OnClose",
                       CONCAT44(uVar4,(int)(short)lVar3),uVar2,(int)((ulonglong)uVar2 >> 0x20),
                       (int)uVar2);
      return;
    }
  }
  uVar2 = *(undefined8 *)(param_2 + 0x68);
  FUN_7ff674131d20(3,L"EconomyChannel.cpp",0xec,
                   L"[%s], %s; closed connection with unknown economy session, sessionId:0x%I64X, portId:%u, sessionIndex:%u"
                   ,L"economy channel",L"EconomySessionHandler::OnClose",uVar2,
                   CONCAT44(uVar5,(int)((ulonglong)uVar2 >> 0x20)),(int)uVar2);
  return;
}



// ===== sub_6BA00  EconomySessionHandler__PacketHandler  size=721 =====

ulonglong EconomySessionHandler__PacketHandler(undefined8 param_1,longlong param_2,longlong param_3)

{
  short sVar1;
  undefined8 uVar2;
  byte bVar3;
  ulonglong uVar4;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  longlong lVar8;
  short *psVar9;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar10;
  
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  psVar9 = (short *)(*(longlong *)(param_3 + 8) + 2);
  if (psVar9 == (short *)0x0) {
    uVar4 = *(ulonglong *)(param_2 + 0x68);
    uVar4 = FUN_7ff674131d20(0,L"EconomyChannel.cpp",0xf4,
                             L"[%s], %s; invalid packet; command is null, cmd:0x%p, sessionId:0x%I64X, portId:%u, sessionIndex:%u"
                             ,L"economy channel",L"EconomySessionHandler::PacketHandler",0,uVar4,
                             uVar4 >> 0x20,(int)uVar4);
    return uVar4 & 0xffffffffffffff00;
  }
  if ((*(longlong *)(param_2 + 0xc0) == 0) || (*(char *)(param_2 + 0xd0) != '\0')) {
    lVar8 = 0;
  }
  else {
    FUN_7ff674081130(*(longlong *)(param_2 + 0xc0),L"source\\Session.cpp",0x407);
    lVar8 = *(longlong *)(param_2 + 0xc0);
  }
  bVar3 = 0;
  if (lVar8 == 0) {
    if ((*psVar9 == 1) && (DAT_7ff674218f18 != (code *)0x0)) {
      bVar3 = (*DAT_7ff674218f18)(param_2,param_3);
    }
    else {
      uVar4 = *(ulonglong *)(param_2 + 0x68);
      FUN_7ff674131d20(0,L"EconomyChannel.cpp",0x105,
                       L"[%s], %s; invalid packet command of not authorized economy session, command:%d, sessionId:0x%I64X, portId:%u, sessionIndex:%u"
                       ,L"economy channel",L"EconomySessionHandler::PacketHandler",(int)*psVar9,
                       uVar4,uVar4 >> 0x20,(int)uVar4);
    }
  }
  else {
    sVar1 = *psVar9;
    if (((sVar1 < 1) || (9 < sVar1)) ||
       (*(code **)(&DAT_7ff674218f10 + (longlong)sVar1 * 8) == (code *)0x0)) {
      uVar2 = *(undefined8 *)(param_2 + 0x68);
      FUN_7ff674131d20(0,L"EconomyChannel.cpp",0x11e,
                       L"[%s], %s; invalid packet command of economy session, command:%d, wid:%d, sessionId:0x%I64X, portId:%u, sessionIndex:%u"
                       ,L"economy channel",L"EconomySessionHandler::PacketHandler",(int)sVar1,
                       (int)*(short *)(lVar8 + 0x28),uVar2,(int)((ulonglong)uVar2 >> 0x20),
                       (int)uVar2);
    }
    else if (*(char *)(*(longlong *)(DAT_7ff6742205a0 + 0x728) + 0x51) == '\0') {
      bVar3 = (**(code **)(&DAT_7ff674218f10 + (longlong)sVar1 * 8))(param_2,param_3);
    }
    else {
      lVar5 = (*(code *)0x7ffddb7f2b00)();
      lVar7 = *(longlong *)(DAT_7ff674220a18 + 0x38);
      bVar3 = (**(code **)(&DAT_7ff674218f10 + (longlong)*psVar9 * 8))(param_2,param_3);
      lVar6 = (*(code *)0x7ffddb7f2b00)();
      lVar7 = (lVar6 - *(longlong *)(DAT_7ff674220a18 + 0x38)) - (lVar5 - lVar7);
      if ((longlong)(ulonglong)*(uint *)(*(longlong *)(DAT_7ff6742205a0 + 0x728) + 0x54) < lVar7) {
        FUN_7ff674131d20(1,L"EconomyChannel.cpp",0x115,
                         L"[PacketHandleDelayLog], cache economy packet handle delay, command:%d, delayTime:%I64d"
                         ,CONCAT44(uVar10,(int)*psVar9),lVar7);
      }
    }
    FUN_7ff674081210(lVar8,L"EconomyChannel.cpp",0x121);
  }
  return (ulonglong)bVar3;
}



// ===== sub_709C0  GamedChannel__PacketHandler  size=351 =====

undefined8 GamedChannel__PacketHandler(undefined8 param_1,longlong param_2,longlong param_3)

{
  short sVar1;
  longlong lVar2;
  char cVar3;
  longlong lVar4;
  longlong lVar5;
  longlong lVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  wchar_t *pwVar9;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar10;
  
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  lVar2 = *(longlong *)(param_3 + 8);
  sVar1 = *(short *)(lVar2 + 2);
  if (*(code **)(&DAT_7ff674217850 + (longlong)sVar1 * 8) == (code *)0x0) {
    uVar7 = *(undefined8 *)(param_2 + 0x68);
    pwVar9 = L"[%s], %s; invalid command, command:%d, id:0x%I64X";
    uVar8 = 0x6f;
  }
  else {
    if (*(char *)(*(longlong *)(DAT_7ff6742205a0 + 0x728) + 0x51) == '\0') {
      cVar3 = (**(code **)(&DAT_7ff674217850 + (longlong)sVar1 * 8))(param_2,param_3);
      if (cVar3 != '\0') {
        return 1;
      }
      uVar8 = 0x85;
    }
    else {
      lVar4 = (*(code *)0x7ffddb7f2b00)();
      lVar6 = *(longlong *)(DAT_7ff674220a18 + 0x38);
      cVar3 = (**(code **)(&DAT_7ff674217850 + (longlong)*(short *)(lVar2 + 2) * 8))
                        (param_2,param_3);
      lVar5 = (*(code *)0x7ffddb7f2b00)();
      lVar6 = (lVar5 - *(longlong *)(DAT_7ff674220a18 + 0x38)) - (lVar4 - lVar6);
      if ((longlong)(ulonglong)*(uint *)(*(longlong *)(DAT_7ff6742205a0 + 0x728) + 0x54) < lVar6) {
        FUN_7ff674131d20(1,L"GamedChannel.cpp",0x7b,
                         L"[PacketHandleDelayLog], cache game packet handle delay, command:%d, delayTime:%I64d"
                         ,CONCAT44(uVar10,(int)*(short *)(lVar2 + 2)),lVar6);
      }
      if (cVar3 != '\0') {
        return 1;
      }
      uVar8 = 0x7f;
    }
    uVar7 = *(undefined8 *)(param_2 + 0x68);
    sVar1 = *(short *)(lVar2 + 2);
    pwVar9 = L"[%s], %s; process failed, command:%d, id:0x%I64X";
  }
  FUN_7ff674131d20(0,L"GamedChannel.cpp",uVar8,pwVar9,L"gamed channel",
                   L"GamedChannel::PacketHandler",(int)sVar1,uVar7);
  return 1;
}



// ===== sub_70C50  GamedChannel__onCloseAll  size=313 =====

undefined8 GamedChannel__onCloseAll(void)

{
  longlong lVar1;
  longlong *plVar2;
  longlong lVar3;
  undefined8 *puVar4;
  
  FUN_7ff674140740(1);
  lVar3 = DAT_7ff674220a18;
  if (DAT_7ff674220a18 != 0) {
    lVar1 = *(longlong *)(DAT_7ff674220a18 + 0x10);
    *(undefined4 *)(DAT_7ff674220a18 + 0x20) = 6;
    if (lVar1 != 0) {
      (*(code *)0x7ffddd12d780)(lVar1 + 0x30);
      *(undefined4 *)(lVar1 + 0x58) = 6;
      (*(code *)0x7ffddd12d880)(lVar1 + 0x30);
    }
    plVar2 = *(longlong **)(lVar3 + 8);
    if (plVar2 != (longlong *)0x0) {
      (**(code **)(*plVar2 + 0x40))(plVar2,6);
    }
  }
  FUN_7ff674121ed0(*(undefined8 *)(DAT_7ff6742205a0 + 0x8a0));
  FUN_7ff674131d20(0,L"GamedChannel.cpp",0xc0,L"[%s], %s; all gamed session closed",L"gamed channel"
                   ,L"GamedChannel::onCloseAll");
  puVar4 = (undefined8 *)
           (**(code **)(*DAT_7ff67421fd50 + 0x18))(DAT_7ff67421fd50,0x40,L"GamedChannel.cpp",0xc3);
  if (puVar4 == (undefined8 *)0x0) {
    puVar4 = (undefined8 *)0x0;
  }
  else {
    *(undefined4 *)((longlong)puVar4 + 0xc) = 1;
    *(undefined4 *)(puVar4 + 1) = 10;
    puVar4[2] = 0;
    *(undefined4 *)(puVar4 + 3) = 0;
    *(undefined1 *)((longlong)puVar4 + 0x34) = 0;
    *puVar4 = &DAT_7ff6741a4c60;
    puVar4[5] = 0;
    puVar4[4] = 0;
    *(undefined4 *)(puVar4 + 6) = 0xffffffff;
    *(undefined4 *)(puVar4 + 7) = 0;
  }
  FUN_7ff674149c80(*(undefined8 *)(DAT_7ff6742205a0 + 0x718),puVar4);
  return 1;
}


