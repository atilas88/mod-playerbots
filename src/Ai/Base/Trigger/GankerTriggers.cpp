/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#include "GankerTriggers.h"

#include "GameTime.h"
#include "Map.h"
#include "Player.h"
#include "Playerbots.h"

namespace
{
// Game time in seconds. The ganker timer values hold times on this clock.
uint32 NowSeconds() { return static_cast<uint32>(GameTime::GetGameTime().count()); }
}  // namespace

bool GankerTargetLostTrigger::IsActive()
{
    ObjectGuid guid = AI_VALUE(ObjectGuid, "ganker target guid");
    if (guid.IsEmpty())
        return false;

    uint32 campUntil = AI_VALUE(uint32, "ganker camp until");
    if (campUntil && NowSeconds() <= campUntil)
        return false;

    Unit* target = AI_VALUE(Unit*, "ganker target unit");
    if (!target)
        return true;

    Player* victim = target->ToPlayer();
    if (!victim)
        return true;

    if (!victim->IsInWorld() || victim->GetMapId() != bot->GetMapId())
        return true;

    if (bot->GetDistance(victim) > sPlayerbotAIConfig.GankerMaxPursueDistanceYards)
        return true;

    if (!victim->IsPvP() && !bot->IsInCombatWith(victim))
        return true;

    if (sPlayerbotAIConfig.IsPvpProhibited(victim->GetZoneId(), victim->GetAreaId()))
        return true;

    if (victim->InBattleground() || (victim->GetMap() && victim->GetMap()->IsDungeon()))
        return true;

    return false;
}

bool GankerTargetDeadTrigger::IsActive()
{
    ObjectGuid guid = AI_VALUE(ObjectGuid, "ganker target guid");
    if (guid.IsEmpty())
        return false;

    if (AI_VALUE(uint32, "ganker camp until") != 0)
        return false;

    Unit* target = AI_VALUE(Unit*, "ganker target unit");
    if (!target)
        return false;

    Player* victim = target->ToPlayer();
    if (!victim || !victim->IsInWorld())
        return false;

    if (victim->IsAlive())
        return false;

    if (victim->GetMapId() != bot->GetMapId())
        return false;

    if (bot->GetDistance(victim) > sPlayerbotAIConfig.GankerMaxPursueDistanceYards)
        return false;

    if (victim->InBattleground() || (victim->GetMap() && victim->GetMap()->IsDungeon()))
        return false;

    if (sPlayerbotAIConfig.IsPvpProhibited(victim->GetZoneId(), victim->GetAreaId()))
        return false;

    return true;
}

bool GankerCampExpiredTrigger::IsActive()
{
    uint32 until = AI_VALUE(uint32, "ganker camp until");
    if (!until)
        return false;

    return NowSeconds() > until;
}

bool GankerSelfDeadTrigger::IsActive()
{
    ObjectGuid guid = AI_VALUE(ObjectGuid, "ganker target guid");
    if (guid.IsEmpty())
        return false;

    if (bot->IsAlive())
        return false;

    if (AI_VALUE(uint32, "ganker revive at") != 0)
        return false;

    if (AI_VALUE(uint32, "ganker death count") >= sPlayerbotAIConfig.GankerMaxDeathsBeforeRetreat)
        return false;

    return true;
}

bool GankerReviveReadyTrigger::IsActive()
{
    ObjectGuid guid = AI_VALUE(ObjectGuid, "ganker target guid");
    if (guid.IsEmpty())
        return false;

    if (bot->IsAlive())
        return false;

    uint32 reviveAt = AI_VALUE(uint32, "ganker revive at");
    if (!reviveAt)
        return false;

    return NowSeconds() >= reviveAt;
}

bool GankerShouldRetreatTrigger::IsActive()
{
    ObjectGuid guid = AI_VALUE(ObjectGuid, "ganker target guid");
    if (guid.IsEmpty())
        return false;

    if (bot->IsAlive())
        return false;

    return AI_VALUE(uint32, "ganker death count") >= sPlayerbotAIConfig.GankerMaxDeathsBeforeRetreat;
}

bool GankerTargetOutOfRangeTrigger::IsActive()
{
    Unit* target = AI_VALUE(Unit*, "ganker target unit");
    if (!target || !target->IsAlive())
        return false;

    if (bot->IsInCombat())
        return false;

    return bot->GetDistance(target) > sPlayerbotAIConfig.GankerEngagementRadiusYards;
}
