/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Creature.h"
#include "Opcodes.h"
#include "Playerbots.h"
#include "TotCActions.h"
#include "TotCShared.h"
#include "WorldPacket.h"
#include "WorldSession.h"

using namespace TrialOfTheCrusader;

bool TotCTwinsTakeEssenceAction::Execute(Event /*event*/)
{
    TwinsState const& state = AI_VALUE_REF(TwinsState, "totc twins state");
    Unit* portal = state.portal.IsEmpty() ? nullptr : botAI->GetUnit(state.portal);
    if (!portal)
        return false;

    if (bot->GetExactDist2d(portal) > ESSENCE_PORTAL_RANGE)
        return MoveTo(bot->GetMapId(), portal->GetPositionX(), portal->GetPositionY(), portal->GetPositionZ(), false,
                      false, false, false, MovementPriority::MOVEMENT_FORCED);

    // The portal swaps the essence on the gossip hello itself; there is no menu to pick from.
    WorldPacket packet(CMSG_GOSSIP_HELLO);
    packet << portal->GetGUID();
    bot->GetSession()->HandleGossipHelloOpcode(packet);
    return true;
}

bool TotCTwinsTankAction::Execute(Event /*event*/)
{
    Creature* twin = GetAssignedTwin(botAI);
    if (!twin)
        return false;

    bool const taunted = twin->GetVictim() && CastTaunt(botAI, twin);
    if (bot->GetTarget() == twin->GetGUID())
        return taunted;

    return Attack(twin) || taunted;
}

bool TotCTwinsTankPositionAction::Execute(Event /*event*/)
{
    Creature* twin = GetAssignedTwin(botAI);
    if (!twin)
        return false;

    // Both twins are held side by side: they share health, so cleaves count twice.
    Position const& camp = twin->GetEntry() == NPC_FJOLA_LIGHTBANE ? TWINS_CAMP_FJOLA : TWINS_CAMP_EYDIS;
    return MoveTo(bot->GetMapId(), camp.GetPositionX(), camp.GetPositionY(), camp.GetPositionZ(), false, false, false,
                  false, MovementPriority::MOVEMENT_COMBAT);
}

bool TotCAttackTwinAction::Execute(Event /*event*/)
{
    Creature* twin = GetLiveCreature(botAI, AI_VALUE_REF(TwinsState, "totc twins state").damageTarget);
    if (!twin)
        return false;

    return Attack(twin);
}
