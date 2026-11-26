/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Group.h"
#include "Playerbots.h"
#include "SpellAuras.h"
#include "TotCShared.h"
#include "TotCValueContext.h"
#include "Unit.h"
#include "Vehicle.h"
#include <algorithm>

using namespace TrialOfTheCrusader;

namespace
{
struct InterruptSpell
{
    uint32 encounter;
    uint32 spellId;
    uint32 shieldAura;  // the cast cannot be interrupted while the caster holds this aura
    uint8 priority;
};

struct DispelAura
{
    uint32 encounter;
    uint32 spellId;
    uint8 priority;
};

constexpr uint8 PRIORITY_LOW = 1;
constexpr uint8 PRIORITY_MEDIUM = 2;
constexpr uint8 PRIORITY_HIGH = 3;

constexpr InterruptSpell INTERRUPT_SPELLS[] = {
    {DATA_JARAXXUS, SPELL_FEL_FIREBALL, 0, PRIORITY_HIGH},
    {DATA_ANUBARAK, SPELL_SHADOW_STRIKE, 0, PRIORITY_HIGH},
    {DATA_TWINS, SPELL_LIGHT_TWINS_PACT, SPELL_SHIELD_OF_LIGHTS, PRIORITY_HIGH},
    {DATA_TWINS, SPELL_DARK_TWINS_PACT, SPELL_SHIELD_OF_DARKNESS, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_TRANQUILITY, 0, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_NOURISH, 0, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_REGROWTH, 0, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_HEALING_WAVE, 0, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_FLASH_OF_LIGHT, 0, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_HOLY_LIGHT, 0, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_FLASH_HEAL, 0, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_POLYMORPH, 0, PRIORITY_MEDIUM},
    {DATA_CHAMPIONS, SPELL_CHAMPION_FEAR, 0, PRIORITY_MEDIUM},
    {DATA_CHAMPIONS, SPELL_CHAMPION_HEX, 0, PRIORITY_MEDIUM},
    {DATA_CHAMPIONS, SPELL_CHAMPION_CYCLONE, 0, PRIORITY_MEDIUM},
    {DATA_CHAMPIONS, SPELL_CHAMPION_MANA_BURN, 0, PRIORITY_LOW},
    {DATA_CHAMPIONS, SPELL_CHAMPION_HELLFIRE, 0, PRIORITY_LOW},
};

constexpr DispelAura DISPEL_AURAS[] = {
    {DATA_JARAXXUS, SPELL_NETHER_POWER, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_BLOODLUST, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_HEROISM, PRIORITY_HIGH},
    {DATA_CHAMPIONS, SPELL_CHAMPION_HAND_OF_PROTECTION, PRIORITY_MEDIUM},
    {DATA_CHAMPIONS, SPELL_CHAMPION_AVENGING_WRATH, PRIORITY_MEDIUM},
    {DATA_CHAMPIONS, SPELL_CHAMPION_HAND_OF_FREEDOM, PRIORITY_LOW},
    {DATA_CHAMPIONS, SPELL_CHAMPION_POWER_WORD_SHIELD, PRIORITY_LOW},
    {DATA_CHAMPIONS, SPELL_CHAMPION_EARTH_SHIELD, PRIORITY_LOW},
};

struct ChampionInfo
{
    uint32 allianceEntry;
    uint32 hordeEntry;
    uint8 rank;  // kill order, lowest first
};

constexpr uint8 CHAMPION_RANK_DANGEROUS = 12;

// Healers, then ranged, then the two melee that do not hit hard. Warrior, Retribution Paladin and Death
// Knight are kited by the tanks and die last.
constexpr ChampionInfo CHAMPIONS[] = {
    {34470, 34444, 1},  // Restoration Shaman: Heroism/Bloodlust and Hex
    {34466, 34447, 2},  // Discipline Priest
    {34469, 34459, 3},  // Restoration Druid
    {34465, 34445, 4},  // Holy Paladin: Divine Shield forces a swap anyway
    {34468, 34449, 5},  // Mage
    {34474, 34450, 6},  // Warlock
    {34473, 34441, 7},  // Shadow Priest
    {34467, 34448, 8},  // Hunter
    {34460, 34451, 9},  // Balance Druid
    {34472, 34454, 10},  // Rogue
    {34463, 34455, 11},  // Enhancement Shaman
    {34475, 34453, CHAMPION_RANK_DANGEROUS},  // Warrior
    {34471, 34456, CHAMPION_RANK_DANGEROUS},  // Retribution Paladin
    {34461, 34458, CHAMPION_RANK_DANGEROUS},  // Death Knight
};

uint8 GetChampionRank(uint32 entry)
{
    for (ChampionInfo const& info : CHAMPIONS)
    {
        if (info.allianceEntry == entry || info.hordeEntry == entry)
            return info.rank;
    }

    return 0;
}

bool IsChampionImmune(Unit* champion, bool physical)
{
    if (HasDifficultyAura(champion, SPELL_CHAMPION_DIVINE_SHIELD) ||
        HasDifficultyAura(champion, SPELL_CHAMPION_ICE_BLOCK) ||
        HasDifficultyAura(champion, SPELL_CHAMPION_DISPERSION))
        return true;

    if (physical)
        return HasDifficultyAura(champion, SPELL_CHAMPION_DETERRENCE) ||
               HasDifficultyAura(champion, SPELL_CHAMPION_HAND_OF_PROTECTION);

    return HasDifficultyAura(champion, SPELL_CHAMPION_CLOAK_OF_SHADOWS);
}

uint8 GetInterruptPriority(Unit* unit, uint32 encounter)
{
    if (!unit->HasUnitState(UNIT_STATE_CASTING))
        return 0;

    uint8 best = 0;
    for (InterruptSpell const& entry : INTERRUPT_SPELLS)
    {
        if (entry.encounter != encounter || entry.priority <= best)
            continue;

        if (!IsCastingDifficultySpell(unit, entry.spellId))
            continue;

        if (entry.shieldAura && HasDifficultyAura(unit, entry.shieldAura))
            continue;

        best = entry.priority;
    }

    return best;
}

uint8 GetDispelPriority(Unit* unit, uint32 encounter)
{
    uint8 best = 0;
    for (DispelAura const& entry : DISPEL_AURAS)
    {
        if (entry.encounter == encounter && entry.priority > best && HasDifficultyAura(unit, entry.spellId))
            best = entry.priority;
    }

    return best;
}

float GetSlimePoolRadius(Unit* pool)
{
    Aura const* aura = pool->GetAura(SPELL_SLIME_POOL_AURA);
    if (!aura)
        return 0.0f;

    // The core scales the tick radius with the tick number: ((tick / 60) * 0.9 + 0.1) * 2 / 3 of the base.
    float const ticks = static_cast<float>(aura->GetMaxDuration() - aura->GetDuration()) / IN_MILLISECONDS + 1.0f;
    return SLIME_POOL_BASE_RADIUS * ((ticks / 60.0f) * 0.9f + 0.1f) * 2.0f / 3.0f;
}

bool GetHazard(Player* bot, Unit* unit, uint32 encounter, Hazard& hazard)
{
    switch (encounter)
    {
        case DATA_BEASTS:
            if (unit->GetEntry() != NPC_SLIME_POOL)
                return false;
            hazard.radius = GetSlimePoolRadius(unit);
            hazard.margin = SLIME_POOL_MARGIN;
            break;
        case DATA_JARAXXUS:
            if (unit->GetEntry() != NPC_FELFLAME_INFERNAL || !HasDifficultyAura(unit, SPELL_FEL_INFERNO))
                return false;
            hazard.radius = FEL_INFERNO_RADIUS;
            hazard.margin = FEL_INFERNO_MARGIN;
            break;
        case DATA_CHAMPIONS:
            if (!HasDifficultyAura(unit, SPELL_CHAMPION_BLADESTORM) &&
                !IsCastingDifficultySpell(unit, SPELL_CHAMPION_HELLFIRE))
                return false;
            hazard.radius = CHAMPION_AOE_RADIUS;
            hazard.margin = CHAMPION_AOE_MARGIN;
            break;
        case DATA_TWINS:
        {
            uint32 absorbingEssence = 0;
            if (unit->GetEntry() == NPC_CONCENTRATED_LIGHT)
                absorbingEssence = SPELL_LIGHT_ESSENCE;
            else if (unit->GetEntry() == NPC_CONCENTRATED_DARKNESS)
                absorbingEssence = SPELL_DARK_ESSENCE;
            else
                return false;

            if (unit->GetDisplayId() == DISPLAY_INVISIBLE || HasDifficultyAura(bot, absorbingEssence))
                return false;
            hazard.radius = ORB_BURST_RADIUS;
            hazard.margin = ORB_MARGIN;
            break;
        }
        case DATA_ANUBARAK:
            if (unit->GetEntry() != NPC_ANUBARAK_SPIKE || bot->HasAura(SPELL_PURSUED_BY_ANUBARAK))
                return false;
            hazard.radius = SPIKE_RADIUS;
            hazard.margin = SPIKE_MARGIN;
            break;
        default:
            return false;
    }

    if (hazard.radius <= 0.0f)
        return false;

    hazard.position = unit->GetPosition();
    return true;
}
}

std::vector<Hazard> TotCHazardsValue::Calculate()
{
    std::vector<Hazard> hazards;
    int32 const encounter = GetActiveEncounter(bot);
    if (encounter == ENCOUNTER_NONE)
        return hazards;

    for (ObjectGuid const guid : AI_VALUE(GuidVector, "nearest npcs"))
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive())
            continue;

        Hazard hazard;
        if (GetHazard(bot, unit, static_cast<uint32>(encounter), hazard))
            hazards.push_back(hazard);
    }

    return hazards;
}

ObjectGuid TotCInterruptTargetValue::Calculate()
{
    int32 const encounter = GetActiveEncounter(bot);
    if (encounter == ENCOUNTER_NONE)
        return ObjectGuid::Empty;

    Unit* best = nullptr;
    uint8 bestPriority = 0;
    for (ObjectGuid const guid : AI_VALUE(GuidVector, "possible targets"))
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive())
            continue;

        uint8 const priority = GetInterruptPriority(unit, static_cast<uint32>(encounter));
        if (!priority || priority < bestPriority)
            continue;

        if (priority > bestPriority || unit->GetGUID() < best->GetGUID())
        {
            best = unit;
            bestPriority = priority;
        }
    }

    return best ? best->GetGUID() : ObjectGuid::Empty;
}

ObjectGuid TotCDispelTargetValue::Calculate()
{
    int32 const encounter = GetActiveEncounter(bot);
    if (encounter != static_cast<int32>(DATA_JARAXXUS) && encounter != static_cast<int32>(DATA_CHAMPIONS))
        return ObjectGuid::Empty;

    Unit* best = nullptr;
    uint8 bestPriority = 0;
    for (ObjectGuid const guid : AI_VALUE(GuidVector, "possible targets"))
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive())
            continue;

        uint8 const priority = GetDispelPriority(unit, static_cast<uint32>(encounter));
        if (!priority || priority < bestPriority)
            continue;

        if (priority > bestPriority || unit->GetGUID() < best->GetGUID())
        {
            best = unit;
            bestPriority = priority;
        }
    }

    return best ? best->GetGUID() : ObjectGuid::Empty;
}

BeastsState TotCBeastsStateValue::Calculate()
{
    BeastsState state;
    if (GetActiveEncounter(bot) != static_cast<int32>(DATA_BEASTS))
        return state;

    for (ObjectGuid const guid : AI_VALUE(GuidVector, "nearest npcs"))
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive())
            continue;

        switch (unit->GetEntry())
        {
            case NPC_GORMOK:
                state.gormok = guid;
                break;
            case NPC_ACIDMAW:
                state.acidmaw = guid;
                break;
            case NPC_DREADSCALE:
                state.dreadscale = guid;
                break;
            case NPC_ICEHOWL:
                state.icehowl = guid;
                break;
            case NPC_FURIOUS_CHARGE_STALKER:
                state.chargeStalker = guid;
                break;
            default:
                break;
        }
    }

    return state;
}

ObjectGuid TotCSnoboldTargetValue::Calculate()
{
    Group* group = bot->GetGroup();
    if (!group || GetActiveEncounter(bot) != static_cast<int32>(DATA_BEASTS))
        return ObjectGuid::Empty;

    Unit* best = nullptr;
    bool bestOnHealer = false;
    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (!member || !member->IsAlive() || member->GetMap() != bot->GetMap())
            continue;

        // The instance turns every player into a vehicle so a Snobold can ride on their back.
        Vehicle* kit = member->GetVehicleKit();
        if (!kit)
            continue;

        Unit* snobold = kit->GetPassenger(0);
        if (!snobold || !snobold->IsAlive() || snobold->GetEntry() != NPC_SNOBOLD_VASSAL)
            continue;

        bool const onHealer = PlayerbotAI::IsHeal(member);
        if (!best || (onHealer && !bestOnHealer) ||
            (onHealer == bestOnHealer && snobold->GetGUID() < best->GetGUID()))
        {
            best = snobold;
            bestOnHealer = onHealer;
        }
    }

    if (best)
        return best->GetGUID();

    // Snobolds still riding Gormok when he dies drop to the floor and fight on their own.
    for (ObjectGuid const guid : AI_VALUE(GuidVector, "nearest npcs"))
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive() || unit->GetEntry() != NPC_SNOBOLD_VASSAL || unit->GetVehicle() ||
            unit->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE))
            continue;

        if (!best || guid < best->GetGUID())
            best = unit;
    }

    return best ? best->GetGUID() : ObjectGuid::Empty;
}

ObjectGuid TotCCleansePartnerValue::Calculate()
{
    Group* group = bot->GetGroup();
    if (!group || GetActiveEncounter(bot) != static_cast<int32>(DATA_BEASTS))
        return ObjectGuid::Empty;

    bool const hasToxin = HasDifficultyAura(bot, SPELL_PARALYTIC_TOXIN);
    bool const hasBile = bot->HasAura(SPELL_BURNING_BILE);
    if (hasToxin == hasBile)
        return ObjectGuid::Empty;

    Player* best = nullptr;
    float bestScore = 0.0f;
    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (!member || member == bot || !member->IsAlive() || member->GetMap() != bot->GetMap())
            continue;

        float score = 0.0f;
        if (hasToxin)
        {
            if (!member->HasAura(SPELL_BURNING_BILE))
                continue;
            score = bot->GetExactDist2d(member);
        }
        else
        {
            // The toxin paralyses once it has ticked long enough, so the oldest one goes first.
            Aura const* toxin = member->GetAura(DifficultySpell(member, SPELL_PARALYTIC_TOXIN));
            if (!toxin)
                continue;
            score = static_cast<float>(toxin->GetDuration());

            // A tank cannot walk its worm over to be cleansed, and a paralysed tank dies in heroic.
            if (PlayerbotAI::IsTank(member))
                score = 0.0f;
        }

        if (!best || score < bestScore)
        {
            best = member;
            bestScore = score;
        }
    }

    return best ? best->GetGUID() : ObjectGuid::Empty;
}

bool TotCBileCrowdedValue::Calculate()
{
    Group* group = bot->GetGroup();
    if (!group || !bot->HasAura(SPELL_BURNING_BILE) || HasDifficultyAura(bot, SPELL_PARALYTIC_TOXIN))
        return false;

    if (!AI_VALUE(ObjectGuid, "totc cleanse partner").IsEmpty())
        return false;

    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (!member || member == bot || !member->IsAlive() || member->GetMap() != bot->GetMap())
            continue;

        if (bot->GetExactDist2d(member) < BILE_SPREAD_DISTANCE)
            return true;
    }

    return false;
}

JaraxxusState TotCJaraxxusStateValue::Calculate()
{
    JaraxxusState state;
    if (GetActiveEncounter(bot) != static_cast<int32>(DATA_JARAXXUS))
        return state;

    bool const heroic = bot->GetMap()->IsHeroic();
    uint8 bestRank = 0;
    for (ObjectGuid const guid : AI_VALUE(GuidVector, "nearest npcs"))
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive())
            continue;

        uint8 rank = 0;
        bool add = false;
        switch (unit->GetEntry())
        {
            case NPC_JARAXXUS:
                state.boss = guid;
                break;
            case NPC_NETHER_PORTAL:
            case NPC_INFERNAL_VOLCANO:
                // Only heroic leaves them up and attackable; killing one stops its adds.
                if (heroic && bot->IsValidAttackTarget(unit))
                    rank = 3;
                break;
            case NPC_MISTRESS_OF_PAIN:
                rank = 2;
                add = true;
                break;
            case NPC_FELFLAME_INFERNAL:
                rank = 1;
                add = true;
                break;
            default:
                break;
        }

        if (rank > bestRank || (rank && rank == bestRank && guid < state.priority))
        {
            bestRank = rank;
            state.priority = guid;
        }

        if (!add)
            continue;

        Player* victim = unit->GetVictim() ? unit->GetVictim()->ToPlayer() : nullptr;
        if (victim && PlayerbotAI::IsTank(victim))
            continue;

        if (state.looseAdd.IsEmpty() || guid < state.looseAdd)
            state.looseAdd = guid;
    }

    return state;
}

ObjectGuid TotCIncinerateTargetValue::Calculate()
{
    Group* group = bot->GetGroup();
    if (!group || !PlayerbotAI::IsHeal(bot) || GetActiveEncounter(bot) != static_cast<int32>(DATA_JARAXXUS))
        return ObjectGuid::Empty;

    Player* target = nullptr;
    uint32 healers = 0;
    ObjectGuid tankHealer;
    bool tankInDanger = false;
    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (!member || !member->IsAlive() || member->GetMap() != bot->GetMap())
            continue;

        if (!target && HasDifficultyAura(member, SPELL_INCINERATE_FLESH))
            target = member;

        if (PlayerbotAI::IsHeal(member))
        {
            ++healers;
            if (tankHealer.IsEmpty() || member->GetGUID() < tankHealer)
                tankHealer = member->GetGUID();
        }
        else if (PlayerbotAI::IsMainTank(member) && member->GetHealthPct() < INCINERATE_TANK_HEALTH_FLOOR)
            tankInDanger = true;
    }

    if (!target || tankInDanger)
        return ObjectGuid::Empty;

    // The absorb has to be healed through in 15 s; one healer keeps the tanks up meanwhile.
    if (healers >= INCINERATE_SPLIT_HEALERS && bot->GetGUID() == tankHealer)
        return ObjectGuid::Empty;

    return target->GetGUID();
}

AnubarakState TotCAnubarakStateValue::Calculate()
{
    AnubarakState state;
    if (GetActiveEncounter(bot) != static_cast<int32>(DATA_ANUBARAK))
        return state;

    Unit* boss = nullptr;
    uint32 droppedSpheres = 0;
    uint32 lowestHealth = 0;
    for (ObjectGuid const guid : AI_VALUE(GuidVector, "nearest npcs"))
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive())
            continue;

        switch (unit->GetEntry())
        {
            case NPC_ANUBARAK:
                boss = unit;
                state.boss = guid;
                state.submerged = unit->HasAura(SPELL_ANUBARAK_SUBMERGE) ||
                                  unit->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                state.phase3 = HasDifficultyAura(unit, SPELL_LEECHING_SWARM);
                break;
            case NPC_ANUBARAK_SPIKE:
                state.spike = guid;
                break;
            case NPC_FROST_SPHERE:
                // A sphere on its way down already counts, or a second one would be shot meanwhile.
                if (!unit->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
                {
                    state.floatingSpheres.push_back(guid);
                    break;
                }
                ++droppedSpheres;
                if (unit->HasAura(SPELL_PERMAFROST_VISUAL))
                    state.patches.push_back(unit->GetPosition());
                break;
            case NPC_NERUBIAN_BURROWER:
            {
                if (unit->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
                    break;

                if (state.burrower.IsEmpty() || unit->GetHealth() < lowestHealth)
                {
                    state.burrower = guid;
                    lowestHealth = unit->GetHealth();
                }

                Player* victim = unit->GetVictim() ? unit->GetVictim()->ToPlayer() : nullptr;
                if (victim && PlayerbotAI::IsTank(victim))
                    break;

                if (state.looseBurrower.IsEmpty() || guid < state.looseBurrower)
                    state.looseBurrower = guid;
                break;
            }
            default:
                break;
        }
    }

    uint32 wanted = PERMAFROST_PATCHES_HEROIC;
    if (!bot->GetMap()->IsHeroic())
        wanted = state.submerged ? PERMAFROST_PATCHES_SUBMERGED : PERMAFROST_PATCHES_GROUND;

    if (!boss || droppedSpheres >= wanted || state.floatingSpheres.empty())
        return state;

    if (!PlayerbotAI::IsAssistRangedDpsOfIndex(bot, 0, true) && !PlayerbotAI::IsAssistRangedDpsOfIndex(bot, 1, true))
        return state;

    // On the ground the patch is for the Burrowers next to the boss; submerged, for whoever the spike chases.
    Position anchor = boss->GetPosition();
    if (state.submerged)
    {
        anchor = bot->GetPosition();
        if (Group* group = bot->GetGroup())
        {
            for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
            {
                Player* member = itr->GetSource();
                if (member && member->IsAlive() && member->GetMap() == bot->GetMap() &&
                    member->HasAura(SPELL_PURSUED_BY_ANUBARAK))
                {
                    anchor = member->GetPosition();
                    break;
                }
            }
        }
    }

    Unit* best = nullptr;
    for (ObjectGuid const guid : state.floatingSpheres)
    {
        Unit* sphere = botAI->GetUnit(guid);
        if (sphere && (!best || anchor.GetExactDist2d(sphere) < anchor.GetExactDist2d(best)))
            best = sphere;
    }

    if (best)
        state.sphereToDrop = best->GetGUID();

    return state;
}

TwinsState TotCTwinsStateValue::Calculate()
{
    TwinsState state;
    bool const inCombat = GetActiveEncounter(bot) == static_cast<int32>(DATA_TWINS);
    if (!inCombat && !IsTwinsPull(bot))
        return state;

    Unit* fjola = nullptr;
    Unit* eydis = nullptr;
    Unit* lightPortal = nullptr;
    Unit* darkPortal = nullptr;
    for (ObjectGuid const guid : AI_VALUE(GuidVector, "nearest npcs"))
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive())
            continue;

        switch (unit->GetEntry())
        {
            case NPC_FJOLA_LIGHTBANE:
                fjola = unit;
                state.fjola = guid;
                break;
            case NPC_EYDIS_DARKBANE:
                eydis = unit;
                state.eydis = guid;
                break;
            case NPC_LIGHT_ESSENCE:
            case NPC_DARK_ESSENCE:
            {
                // Each colour has a portal at the back, where the raid waits, and one next to the twins.
                // The back ones are only for the pull; in combat the raid camps between the front ones.
                bool const front = unit->GetPositionY() > ARENA_CENTER.GetPositionY();
                if (front != inCombat)
                    break;

                if (unit->GetEntry() == NPC_LIGHT_ESSENCE)
                    lightPortal = unit;
                else
                    darkPortal = unit;
                break;
            }
            default:
                break;
        }
    }

    bool const damageDealer = !PlayerbotAI::IsTank(bot) && !PlayerbotAI::IsHeal(bot);
    bool const darkPact = eydis && HasDifficultyAura(eydis, SPELL_SHIELD_OF_DARKNESS);

    // Dark Essence is the default: it adds half again to the damage done to Fjola.
    state.wantedEssence = SPELL_DARK_ESSENCE;
    if (HasDifficultyAura(bot, SPELL_TOUCH_OF_LIGHT))
        state.wantedEssence = SPELL_LIGHT_ESSENCE;
    else if (HasDifficultyAura(bot, SPELL_TOUCH_OF_DARKNESS))
        state.wantedEssence = SPELL_DARK_ESSENCE;
    else if (fjola && IsCastingDifficultySpell(fjola, SPELL_LIGHT_VORTEX))
        state.wantedEssence = SPELL_LIGHT_ESSENCE;
    else if (darkPact && damageDealer)
        state.wantedEssence = SPELL_LIGHT_ESSENCE;

    Unit* portal = state.wantedEssence == SPELL_LIGHT_ESSENCE ? lightPortal : darkPortal;
    if (portal)
        state.portal = portal->GetGUID();

    // The twins share one health pool; the shield on Eydis is the only reason to leave Fjola.
    if (darkPact || !fjola)
        state.damageTarget = state.eydis;
    else
        state.damageTarget = state.fjola;

    return state;
}

ChampionsState TotCChampionsStateValue::Calculate()
{
    ChampionsState state;
    if (GetActiveEncounter(bot) != static_cast<int32>(DATA_CHAMPIONS))
        return state;

    bool const tank = PlayerbotAI::IsTank(bot);
    bool const physical = PlayerbotAI::IsMelee(bot) || bot->getClass() == CLASS_HUNTER;
    uint8 bestRank = 0;
    bool othersAlive = false;
    ObjectGuid lastFocus;
    for (ObjectGuid const guid : AI_VALUE(GuidVector, "nearest npcs"))
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive())
            continue;

        uint8 const rank = GetChampionRank(unit->GetEntry());
        if (!rank)
            continue;

        bool const immune = IsChampionImmune(unit, physical);
        if (rank == CHAMPION_RANK_DANGEROUS)
        {
            state.kited.push_back(guid);
            if (!immune && (lastFocus.IsEmpty() || guid < lastFocus))
                lastFocus = guid;
            continue;
        }

        // An immune champion is skipped for now; the focus comes back to it once the immunity ends.
        othersAlive = true;
        if (immune)
            continue;

        if (!bestRank || rank < bestRank || (rank == bestRank && guid < state.focus))
        {
            bestRank = rank;
            state.focus = guid;
        }
    }

    // Once only the dangerous ones are left they are fair game for everybody.
    if (!othersAlive)
        state.focus = lastFocus;

    std::sort(state.kited.begin(), state.kited.end());
    if (tank)
    {
        uint32 slot = CHAMPION_KITE_SLOTS;
        if (PlayerbotAI::IsMainTank(bot))
            slot = 0;
        else if (PlayerbotAI::IsAssistTankOfIndex(bot, 0, true))
            slot = 1;

        if (slot < state.kited.size() && slot < CHAMPION_KITE_SLOTS)
        {
            state.kiteSlot = slot;
            state.kiteTarget = state.kited[slot];
        }
    }

    if (!othersAlive)
        state.kited.clear();

    if (tank || (!PlayerbotAI::IsRanged(bot) && !PlayerbotAI::IsHeal(bot)))
        return state;

    Group* group = bot->GetGroup();
    if (!group)
        return state;

    uint32 nearby = 0;
    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (!member || member == bot || !member->IsAlive() || member->GetMap() != bot->GetMap())
            continue;

        if (bot->GetExactDist2d(member) < CHAMPION_CROWD_RANGE && ++nearby >= CHAMPION_CROWD_SIZE)
        {
            state.crowded = true;
            break;
        }
    }

    return state;
}
