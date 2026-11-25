/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TotCMultipliers.h"
#include "ChooseTargetActions.h"
#include "Creature.h"
#include "DKActions.h"
#include "DruidBearActions.h"
#include "GenericSpellActions.h"
#include "MovementActions.h"
#include "PaladinActions.h"
#include "Playerbots.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TotCActions.h"
#include "TotCShared.h"
#include "WarriorActions.h"

using namespace TrialOfTheCrusader;

float TotCGormokTankSwapMultiplier::GetValue(Action* action)
{
    if (!dynamic_cast<CastTauntAction*>(action) && !dynamic_cast<CastDarkCommandAction*>(action) &&
        !dynamic_cast<CastHandOfReckoningAction*>(action) && !dynamic_cast<CastGrowlAction*>(action))
        return 1.0f;

    if (GetActiveEncounter(bot) != static_cast<int32>(DATA_BEASTS))
        return 1.0f;

    // A tank still bleeding from Impale must not take Gormok back.
    return GetImpaleStacks(bot) ? 0.0f : 1.0f;
}

float TotCIcehowlChargeMultiplier::GetValue(Action* action)
{
    if (!dynamic_cast<MovementAction*>(action) || dynamic_cast<TotCIcehowlDodgeAction*>(action))
        return 1.0f;

    // Chasing Icehowl or returning to a spot would walk the bot back into the lane.
    ChargeLine line;
    return GetChargeLine(botAI, line) ? 0.0f : 1.0f;
}

float TotCLegionFlameMultiplier::GetValue(Action* action)
{
    if (!dynamic_cast<MovementAction*>(action) || dynamic_cast<TotCLegionFlameRunAction*>(action))
        return 1.0f;

    // Any other movement would lay the flame patches across the raid.
    return HasLegionFlame(bot) ? 0.0f : 1.0f;
}

float TotCMistressKissMultiplier::GetValue(Action* action)
{
    CastSpellAction* spellAction = dynamic_cast<CastSpellAction*>(action);
    bool const incinerateHeal = dynamic_cast<TotCHealIncinerateAction*>(action) != nullptr;
    if (!spellAction && !incinerateHeal)
        return 1.0f;

    if (!HasDifficultyAura(bot, SPELL_MISTRESS_KISS_DEBUFF))
        return 1.0f;

    if (incinerateHeal)
        return 0.0f;

    // The kiss punishes the next spell with a cast time; instants are safe.
    uint32 const spellId = AI_VALUE2(uint32, "spell id", spellAction->getSpell());
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
    if (!spellInfo)
        return 1.0f;

    return spellInfo->IsChanneled() || spellInfo->CalcCastTime(bot) > 0 ? 0.0f : 1.0f;
}

float TotCAnubPursuedMultiplier::GetValue(Action* action)
{
    // Shooting a sphere down is not movement, and the pursued bot may be the only one assigned to do it.
    if (!dynamic_cast<MovementAction*>(action) || dynamic_cast<TotCAnubRunToPermafrostAction*>(action) ||
        dynamic_cast<TotCAnubDropSphereAction*>(action))
        return 1.0f;

    // Chasing a target would take the bot, and the spike behind it, off the Permafrost.
    return bot->HasAura(SPELL_PURSUED_BY_ANUBARAK) ? 0.0f : 1.0f;
}

float TotCAnubTargetMultiplier::GetValue(Action* action)
{
    bool const dropTarget = dynamic_cast<DropTargetAction*>(action);
    if (!dropTarget && !dynamic_cast<DpsAssistAction*>(action) && !dynamic_cast<DpsAoeAction*>(action))
        return 1.0f;

    ObjectGuid const target = bot->GetTarget();
    if (target.IsEmpty())
        return 1.0f;

    // The generic target values never pick a Frost Sphere and seldom the Burrower: left alone, they would
    // take the bot off its assigned target on the very next tick, before it gets to cast anything.
    // A Frost Sphere is a critter, which "invalid target" rejects until the first hit puts it in combat.
    AnubarakState const& state = AI_VALUE_REF(AnubarakState, "totc anubarak state");
    if (target == state.sphereToDrop)
        return 0.0f;

    if (dropTarget)
        return 1.0f;

    return target == state.burrower && !HasLiveSkullMark(botAI) ? 0.0f : 1.0f;
}

float TotCLeechingSwarmMultiplier::GetValue(Action* action)
{
    if (!dynamic_cast<CastHealingSpellAction*>(action))
        return 1.0f;

    if (!AI_VALUE_REF(AnubarakState, "totc anubarak state").phase3)
        return 1.0f;

    // Leeching Swarm drains a share of current health and heals the boss with it: low health starves it.
    bool const heroic = bot->GetMap()->IsHeroic();
    if (heroic && dynamic_cast<CastAoeHealSpellAction*>(action))
        return 0.0f;

    Unit* target = action->GetTarget();
    if (!target)
        return 1.0f;

    float ceiling = heroic ? LEECHING_SWARM_HEAL_CEILING_HEROIC : LEECHING_SWARM_HEAL_CEILING;
    Player* player = target->ToPlayer();
    if ((player && PlayerbotAI::IsTank(player)) || HasDifficultyAura(target, SPELL_PENETRATING_COLD))
        ceiling = LEECHING_SWARM_PRIORITY_CEILING;

    return target->GetHealthPct() > ceiling ? 0.0f : 1.0f;
}

float TotCTwinsEssenceMultiplier::GetValue(Action* action)
{
    if (!dynamic_cast<MovementAction*>(action) || dynamic_cast<TotCTwinsTakeEssenceAction*>(action))
        return 1.0f;

    // Before the pull the bot is free to follow; in combat the wrong essence is what kills it.
    if (GetActiveEncounter(bot) != static_cast<int32>(DATA_TWINS))
        return 1.0f;

    return NeedsEssenceSwap(botAI) ? 0.0f : 1.0f;
}

float TotCChampionsKiteMultiplier::GetValue(Action* action)
{
    if (!dynamic_cast<MovementAction*>(action) || dynamic_cast<TotCChampionsKiteAction*>(action) ||
        dynamic_cast<TotCChampionsPickUpAction*>(action) || dynamic_cast<TotCAvoidHazardAction*>(action))
        return 1.0f;

    // A tank that already has its champion stays on the kite spot instead of walking it back to the raid.
    Creature* champion = GetLiveCreature(botAI, AI_VALUE_REF(ChampionsState, "totc champions state").kiteTarget);
    return champion && champion->GetVictim() == bot ? 0.0f : 1.0f;
}
