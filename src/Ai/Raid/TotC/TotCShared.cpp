/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TotCShared.h"
#include "AreaDefines.h"
#include "Creature.h"
#include "Group.h"
#include "InstanceScript.h"
#include "Player.h"
#include "Playerbots.h"
#include "RtiTargetValue.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace TrialOfTheCrusader
{
namespace
{
bool CastFirstAvailable(PlayerbotAI* botAI, Unit* target, std::initializer_list<char const*> spells)
{
    for (char const* spell : spells)
    {
        if (botAI->CanCastSpell(spell, target) && botAI->CastSpell(spell, target))
            return true;
    }

    return false;
}
}

int32 GetActiveEncounter(Player* bot)
{
    if (!bot || bot->GetMapId() != MAP_TRIAL_OF_THE_CRUSADER)
        return ENCOUNTER_NONE;

    InstanceScript* instance = bot->GetInstanceScript();
    if (!instance)
        return ENCOUNTER_NONE;

    for (uint32 encounter = 0; encounter < MAX_ENCOUNTERS; ++encounter)
    {
        if (instance->GetBossState(encounter) == IN_PROGRESS)
            return static_cast<int32>(encounter);
    }

    return ENCOUNTER_NONE;
}

bool IsTwinsPull(Player* bot)
{
    if (!bot || bot->GetMapId() != MAP_TRIAL_OF_THE_CRUSADER)
        return false;

    // The twins and their portals stand in the arena from the Champions' death until the pull.
    InstanceScript* instance = bot->GetInstanceScript();
    return instance && instance->GetBossState(DATA_CHAMPIONS) == DONE && instance->GetBossState(DATA_TWINS) != DONE &&
           instance->GetBossState(DATA_TWINS) != IN_PROGRESS;
}

uint32 DifficultySpell(Unit const* unit, uint32 spellId)
{
    return sSpellMgr->GetSpellIdForDifficulty(spellId, unit);
}

bool HasDifficultyAura(Unit const* unit, uint32 spellId)
{
    return unit && unit->HasAura(DifficultySpell(unit, spellId));
}

bool IsCastingDifficultySpell(Unit const* unit, uint32 spellId)
{
    if (!unit)
        return false;

    uint32 const difficultySpell = DifficultySpell(unit, spellId);
    for (CurrentSpellTypes type : {CURRENT_GENERIC_SPELL, CURRENT_CHANNELED_SPELL})
    {
        Spell const* spell = unit->GetCurrentSpell(type);
        if (spell && spell->GetSpellInfo()->Id == difficultySpell)
            return true;
    }

    return false;
}

bool IsInsideArena(float x, float y)
{
    return ARENA_CENTER.GetExactDist2d(x, y) <= ARENA_SAFE_RADIUS;
}

bool IsHoldingTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!PlayerbotAI::IsTank(bot))
        return false;

    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    return target && target->GetVictim() == bot;
}

bool HasLiveSkullMark(PlayerbotAI* botAI)
{
    Group* group = botAI->GetBot()->GetGroup();
    if (!group)
        return false;

    Unit* skull = botAI->GetUnit(group->GetTargetIcon(RtiTargetValue::skullIndex));
    return skull && skull->IsAlive();
}

Creature* GetLiveCreature(PlayerbotAI* botAI, ObjectGuid guid)
{
    if (guid.IsEmpty())
        return nullptr;

    Unit* unit = botAI->GetUnit(guid);
    if (!unit || !unit->IsAlive())
        return nullptr;

    return unit->ToCreature();
}

bool IsWormSubmerged(Unit const* worm)
{
    return worm->HasAura(SPELL_SUBMERGE_STATIONARY) || worm->HasAura(SPELL_SUBMERGE_MOBILE) ||
           worm->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
}

bool IsWormMobile(Unit const* worm)
{
    uint32 const display = worm->GetDisplayId();
    return display == DISPLAY_ACIDMAW_MOBILE || display == DISPLAY_DREADSCALE_MOBILE;
}

Creature* GetAssignedBeast(PlayerbotAI* botAI)
{
    BeastsState const& state =
        botAI->GetAiObjectContext()->GetValue<BeastsState>("totc beasts state")->RefGet();
    Creature* dreadscale = GetLiveCreature(botAI, state.dreadscale);
    Creature* acidmaw = GetLiveCreature(botAI, state.acidmaw);
    bool const mainTank = PlayerbotAI::IsMainTank(botAI->GetBot());

    // Heroic sends Icehowl in on a timer, worms dead or not. He hits far harder than a stationary worm
    // spits, so the main tank takes him and the other tank keeps the worm that moves.
    Creature* icehowl = GetLiveCreature(botAI, state.icehowl);
    if (icehowl && (dreadscale || acidmaw) && !icehowl->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE))
    {
        if (mainTank)
            return icehowl;

        if (dreadscale && acidmaw)
            return IsWormMobile(acidmaw) ? acidmaw : dreadscale;
    }

    if (mainTank)
        return dreadscale ? dreadscale : acidmaw;

    return acidmaw ? acidmaw : dreadscale;
}

Creature* GetPriorityWorm(PlayerbotAI* botAI)
{
    BeastsState const& state =
        botAI->GetAiObjectContext()->GetValue<BeastsState>("totc beasts state")->RefGet();
    Creature* acidmaw = GetLiveCreature(botAI, state.acidmaw);
    if (acidmaw && IsWormSubmerged(acidmaw))
        acidmaw = nullptr;

    Creature* dreadscale = GetLiveCreature(botAI, state.dreadscale);
    if (dreadscale && IsWormSubmerged(dreadscale))
        dreadscale = nullptr;

    if (!acidmaw || !dreadscale)
        return acidmaw ? acidmaw : dreadscale;

    Player* bot = botAI->GetBot();
    if (!bot->GetMap()->IsHeroic())
        return acidmaw;

    // The survivor enrages, which heroic tanks do not live through for long: both worms are brought down
    // together. Acidmaw still dies first, as only Dreadscale's Burning Bile removes her Paralytic Toxin, so
    // Dreadscale is hit only while Acidmaw is a margin ahead. Half the margin is given back before the bot
    // returns, so it does not swap every tick.
    float const lead = dreadscale->GetHealthPct() - acidmaw->GetHealthPct();
    if (bot->GetTarget() == dreadscale->GetGUID())
        return lead > WORM_BALANCE_MARGIN / 2.0f ? dreadscale : acidmaw;

    return lead > WORM_BALANCE_MARGIN ? dreadscale : acidmaw;
}

uint32 GetImpaleStacks(Unit const* unit)
{
    return unit->GetAuraCount(DifficultySpell(unit, SPELL_IMPALE));
}

bool GetChargeLine(PlayerbotAI* botAI, ChargeLine& line)
{
    BeastsState const& state =
        botAI->GetAiObjectContext()->GetValue<BeastsState>("totc beasts state")->RefGet();
    if (state.chargeStalker.IsEmpty())
        return false;

    // Icehowl stays passive from the jump to the middle until the charge resolves.
    Creature* icehowl = GetLiveCreature(botAI, state.icehowl);
    if (!icehowl || !icehowl->HasReactState(REACT_PASSIVE))
        return false;

    Unit* stalker = botAI->GetUnit(state.chargeStalker);
    if (!stalker)
        return false;

    float dirX = stalker->GetPositionX() - ARENA_CENTER.GetPositionX();
    float dirY = stalker->GetPositionY() - ARENA_CENTER.GetPositionY();
    float length = std::sqrt(dirX * dirX + dirY * dirY);
    if (length < 1.0f)
    {
        dirX = stalker->GetPositionX() - icehowl->GetPositionX();
        dirY = stalker->GetPositionY() - icehowl->GetPositionY();
        length = std::sqrt(dirX * dirX + dirY * dirY);
        if (length < 1.0f)
            return false;
    }

    line.x = stalker->GetPositionX();
    line.y = stalker->GetPositionY();
    line.dirX = dirX / length;
    line.dirY = dirY / length;
    return true;
}

float GetChargeLaneOffset(Player* bot, ChargeLine const& line)
{
    // Signed distance to the line: the sign tells which side of the lane the bot stands on.
    return (bot->GetPositionX() - line.x) * line.dirY - (bot->GetPositionY() - line.y) * line.dirX;
}

bool HasLegionFlame(Unit const* unit)
{
    return HasDifficultyAura(unit, SPELL_LEGION_FLAME) || HasDifficultyAura(unit, SPELL_LEGION_FLAME_PERIODIC);
}

Position const* GetNearestPatch(AnubarakState const& state, Position const& from)
{
    Position const* best = nullptr;
    for (Position const& patch : state.patches)
    {
        if (!best || from.GetExactDist2d(patch) < from.GetExactDist2d(*best))
            best = &patch;
    }

    return best;
}

bool NeedsEssenceSwap(PlayerbotAI* botAI)
{
    TwinsState const& state = botAI->GetAiObjectContext()->GetValue<TwinsState>("totc twins state")->RefGet();
    return state.wantedEssence && !state.portal.IsEmpty() &&
           !HasDifficultyAura(botAI->GetBot(), state.wantedEssence);
}

Creature* GetAssignedTwin(PlayerbotAI* botAI)
{
    TwinsState const& state = botAI->GetAiObjectContext()->GetValue<TwinsState>("totc twins state")->RefGet();
    return GetLiveCreature(botAI, PlayerbotAI::IsMainTank(botAI->GetBot()) ? state.fjola : state.eydis);
}

Position GetChampionKiteSpot(uint32 slot)
{
    float const angle = CHAMPION_KITE_ANGLE + (slot ? -CHAMPION_KITE_HALF_SPREAD : CHAMPION_KITE_HALF_SPREAD);
    return {ARENA_CENTER.GetPositionX() + CHAMPION_KITE_RADIUS * std::cos(angle),
            ARENA_CENTER.GetPositionY() + CHAMPION_KITE_RADIUS * std::sin(angle), ARENA_CENTER.GetPositionZ()};
}

bool CastTaunt(PlayerbotAI* botAI, Unit* target)
{
    switch (botAI->GetBot()->getClass())
    {
        case CLASS_WARRIOR:
            return CastFirstAvailable(botAI, target, {"taunt"});
        case CLASS_PALADIN:
            return CastFirstAvailable(botAI, target, {"hand of reckoning"});
        case CLASS_DEATH_KNIGHT:
            return CastFirstAvailable(botAI, target, {"dark command"});
        case CLASS_DRUID:
            return CastFirstAvailable(botAI, target, {"growl"});
        default:
            break;
    }

    return false;
}

bool CastInterrupt(PlayerbotAI* botAI, Unit* target)
{
    switch (botAI->GetBot()->getClass())
    {
        case CLASS_WARRIOR:
            return CastFirstAvailable(botAI, target, {"pummel", "shield bash"});
        case CLASS_ROGUE:
            return CastFirstAvailable(botAI, target, {"kick"});
        case CLASS_MAGE:
            return CastFirstAvailable(botAI, target, {"counterspell"});
        case CLASS_SHAMAN:
            return CastFirstAvailable(botAI, target, {"wind shear"});
        case CLASS_DEATH_KNIGHT:
            return CastFirstAvailable(botAI, target, {"mind freeze", "strangulate"});
        case CLASS_PALADIN:
            return CastFirstAvailable(botAI, target, {"hammer of justice", "avenger's shield"});
        case CLASS_PRIEST:
            return CastFirstAvailable(botAI, target, {"silence"});
        case CLASS_HUNTER:
            return CastFirstAvailable(botAI, target, {"silencing shot"});
        case CLASS_DRUID:
            return CastFirstAvailable(botAI, target, {"bash", "maim", "feral charge - bear"});
        default:
            break;
    }

    return false;
}

bool CastOffensiveDispel(PlayerbotAI* botAI, Unit* target)
{
    switch (botAI->GetBot()->getClass())
    {
        case CLASS_SHAMAN:
            return CastFirstAvailable(botAI, target, {"purge"});
        case CLASS_PRIEST:
            return CastFirstAvailable(botAI, target, {"dispel magic"});
        case CLASS_MAGE:
            return CastFirstAvailable(botAI, target, {"spellsteal"});
        case CLASS_HUNTER:
            return CastFirstAvailable(botAI, target, {"tranquilizing shot"});
        default:
            break;
    }

    return false;
}

bool CastDirectHeal(PlayerbotAI* botAI, Unit* target)
{
    switch (botAI->GetBot()->getClass())
    {
        case CLASS_PRIEST:
            return CastFirstAvailable(botAI, target, {"penance", "flash heal", "greater heal"});
        case CLASS_PALADIN:
            return CastFirstAvailable(botAI, target, {"holy shock", "flash of light", "holy light"});
        case CLASS_SHAMAN:
            return CastFirstAvailable(botAI, target, {"riptide", "lesser healing wave", "healing wave"});
        case CLASS_DRUID:
            return CastFirstAvailable(botAI, target, {"swiftmend", "nourish", "regrowth"});
        default:
            break;
    }

    return false;
}
}
