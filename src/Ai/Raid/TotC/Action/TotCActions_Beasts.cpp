/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Creature.h"
#include "Playerbots.h"
#include "TotCActions.h"
#include "TotCShared.h"
#include <cmath>

using namespace TrialOfTheCrusader;

namespace
{
constexpr float KEEP_RANGE_ANGLE_OFFSETS[] = {0.0f, 0.5f, -0.5f, 1.0f, -1.0f, 1.5f, -1.5f};

BeastsState const& GetBeastsState(PlayerbotAI* botAI)
{
    return botAI->GetAiObjectContext()->GetValue<BeastsState>("totc beasts state")->RefGet();
}

bool IsInsideArena(float x, float y)
{
    return ARENA_CENTER.GetExactDist2d(x, y) <= ARENA_SAFE_RADIUS;
}
}

bool TotCGormokTauntAction::Execute(Event /*event*/)
{
    Creature* gormok = GetLiveCreature(botAI, GetBeastsState(botAI).gormok);
    if (!gormok)
        return false;

    bool const taunted = CastTaunt(botAI, gormok);
    if (bot->GetTarget() == gormok->GetGUID())
        return taunted;

    return Attack(gormok) || taunted;
}

bool TotCAttackSnoboldAction::Execute(Event /*event*/)
{
    Unit* snobold = botAI->GetUnit(AI_VALUE(ObjectGuid, "totc snobold target"));
    if (!snobold || !snobold->IsAlive())
        return false;

    return Attack(snobold);
}

bool TotCGormokKeepRangeAction::Execute(Event /*event*/)
{
    Creature* gormok = GetLiveCreature(botAI, GetBeastsState(botAI).gormok);
    if (!gormok)
        return false;

    float const away = gormok->GetAngle(bot);
    for (float const offset : KEEP_RANGE_ANGLE_OFFSETS)
    {
        float const x = gormok->GetPositionX() + GORMOK_RANGED_DISTANCE * std::cos(away + offset);
        float const y = gormok->GetPositionY() + GORMOK_RANGED_DISTANCE * std::sin(away + offset);
        if (!IsInsideArena(x, y))
            continue;

        float z = bot->GetPositionZ();
        bot->UpdateAllowedPositionZ(x, y, z);
        return MoveTo(bot->GetMapId(), x, y, z, false, false, false, false, MovementPriority::MOVEMENT_COMBAT);
    }

    return false;
}

bool TotCMoveToCleanseAction::Execute(Event /*event*/)
{
    Unit* partner = botAI->GetUnit(AI_VALUE(ObjectGuid, "totc cleanse partner"));
    if (!partner || !partner->IsAlive())
        return false;

    return MoveTo(partner, CLEANSE_APPROACH, MovementPriority::MOVEMENT_FORCED);
}

bool TotCBileMoveAwayAction::Execute(Event /*event*/)
{
    return MoveFromGroup(BILE_SPREAD_DISTANCE);
}

bool TotCWormTankAction::Execute(Event /*event*/)
{
    Creature* worm = GetAssignedWorm(botAI);
    if (!worm || IsWormSubmerged(worm))
        return false;

    // Every emerge wipes the worm's threat list, so it has to be picked up again.
    bool const taunted = worm->GetVictim() && CastTaunt(botAI, worm);
    if (bot->GetTarget() == worm->GetGUID())
        return taunted;

    return Attack(worm) || taunted;
}

bool TotCWormAvoidFrontAction::Execute(Event /*event*/)
{
    BeastsState const& state = GetBeastsState(botAI);
    for (ObjectGuid const guid : {state.acidmaw, state.dreadscale})
    {
        Creature* worm = GetLiveCreature(botAI, guid);
        if (!worm || IsWormSubmerged(worm) || !IsWormMobile(worm))
            continue;

        float const distance = bot->GetExactDist2d(worm);
        if (distance >= WORM_FRONT_RANGE || !worm->HasInArc(WORM_FRONT_ARC, bot))
            continue;

        // Take the flank on the side the bot already leans towards.
        float const relative = Position::NormalizeOrientation(worm->GetAngle(bot) - worm->GetOrientation());
        float const side = relative < static_cast<float>(M_PI) ? 1.0f : -1.0f;
        for (float const flank : {side * WORM_FLANK_ANGLE, -side * WORM_FLANK_ANGLE})
        {
            float const angle = worm->GetOrientation() + flank;
            float const x = worm->GetPositionX() + distance * std::cos(angle);
            float const y = worm->GetPositionY() + distance * std::sin(angle);
            if (!IsInsideArena(x, y))
                continue;

            float z = bot->GetPositionZ();
            bot->UpdateAllowedPositionZ(x, y, z);
            return MoveTo(bot->GetMapId(), x, y, z, false, false, false, false, MovementPriority::MOVEMENT_COMBAT);
        }
    }

    return false;
}

bool TotCAttackWormAction::Execute(Event /*event*/)
{
    Creature* worm = GetPriorityWorm(botAI);
    if (!worm)
        return false;

    return Attack(worm);
}

bool TotCIcehowlDodgeAction::Execute(Event /*event*/)
{
    ChargeLine line;
    if (!GetChargeLine(botAI, line))
        return false;

    float const offset = GetChargeLaneOffset(bot, line);
    float const side = offset >= 0.0f ? 1.0f : -1.0f;

    // Foot of the bot on the line, then straight out of the lane on either side.
    float const along = (bot->GetPositionX() - line.x) * line.dirX + (bot->GetPositionY() - line.y) * line.dirY;
    float const footX = line.x + along * line.dirX;
    float const footY = line.y + along * line.dirY;

    float x = 0.0f;
    float y = 0.0f;
    bool found = false;
    for (float const direction : {side, -side})
    {
        x = footX + direction * CHARGE_DODGE_DISTANCE * line.dirY;
        y = footY - direction * CHARGE_DODGE_DISTANCE * line.dirX;
        if (IsInsideArena(x, y))
        {
            found = true;
            break;
        }
    }

    // Near the wall neither side fits: the lane runs through the middle, so step out from there instead.
    if (!found)
    {
        x = ARENA_CENTER.GetPositionX() + side * CHARGE_DODGE_DISTANCE * line.dirY;
        y = ARENA_CENTER.GetPositionY() - side * CHARGE_DODGE_DISTANCE * line.dirX;
    }

    float z = bot->GetPositionZ();
    bot->UpdateAllowedPositionZ(x, y, z);
    return MoveTo(bot->GetMapId(), x, y, z, false, false, false, false, MovementPriority::MOVEMENT_FORCED);
}
