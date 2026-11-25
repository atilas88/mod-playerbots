/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOTCTRIGGERCONTEXT_H
#define PLAYERBOTS_TOTCTRIGGERCONTEXT_H

#include "NamedObjectContext.h"
#include "TotCTriggers.h"

class RaidTotCTriggerContext : public NamedObjectContext<Trigger>
{
public:
    RaidTotCTriggerContext()
    {
        creators["totc in hazard"] = &RaidTotCTriggerContext::totc_in_hazard;
        creators["totc interrupt target"] = &RaidTotCTriggerContext::totc_interrupt_target;
        creators["totc dispel target"] = &RaidTotCTriggerContext::totc_dispel_target;
        creators["totc gormok tank swap"] = &RaidTotCTriggerContext::totc_gormok_tank_swap;
        creators["totc snobold on player"] = &RaidTotCTriggerContext::totc_snobold_on_player;
        creators["totc gormok ranged range"] = &RaidTotCTriggerContext::totc_gormok_ranged_range;
        creators["totc toxin needs bile"] = &RaidTotCTriggerContext::totc_toxin_needs_bile;
        creators["totc bile can cleanse"] = &RaidTotCTriggerContext::totc_bile_can_cleanse;
        creators["totc bile crowded"] = &RaidTotCTriggerContext::totc_bile_crowded;
        creators["totc worm tank"] = &RaidTotCTriggerContext::totc_worm_tank;
        creators["totc worm front"] = &RaidTotCTriggerContext::totc_worm_front;
        creators["totc worm priority"] = &RaidTotCTriggerContext::totc_worm_priority;
        creators["totc icehowl charge"] = &RaidTotCTriggerContext::totc_icehowl_charge;
        creators["totc legion flame"] = &RaidTotCTriggerContext::totc_legion_flame;
        creators["totc incinerate flesh"] = &RaidTotCTriggerContext::totc_incinerate_flesh;
        creators["totc jaraxxus adds"] = &RaidTotCTriggerContext::totc_jaraxxus_adds;
        creators["totc jaraxxus add tank"] = &RaidTotCTriggerContext::totc_jaraxxus_add_tank;
        creators["totc anub sphere needed"] = &RaidTotCTriggerContext::totc_anub_sphere_needed;
        creators["totc anub add tank"] = &RaidTotCTriggerContext::totc_anub_add_tank;
        creators["totc anub burrower patch"] = &RaidTotCTriggerContext::totc_anub_burrower_patch;
        creators["totc anub burrowers"] = &RaidTotCTriggerContext::totc_anub_burrowers;
        creators["totc anub pursued"] = &RaidTotCTriggerContext::totc_anub_pursued;
        creators["totc twins wrong essence"] = &RaidTotCTriggerContext::totc_twins_wrong_essence;
        creators["totc twins tank"] = &RaidTotCTriggerContext::totc_twins_tank;
        creators["totc twins camp"] = &RaidTotCTriggerContext::totc_twins_camp;
        creators["totc twins target"] = &RaidTotCTriggerContext::totc_twins_target;
        creators["totc champions pick up"] = &RaidTotCTriggerContext::totc_champions_pick_up;
        creators["totc champions kite"] = &RaidTotCTriggerContext::totc_champions_kite;
        creators["totc champions focus"] = &RaidTotCTriggerContext::totc_champions_focus;
        creators["totc champions spread"] = &RaidTotCTriggerContext::totc_champions_spread;
    }

private:
    static Trigger* totc_in_hazard(PlayerbotAI* botAI) { return new TotCInHazardTrigger(botAI); }
    static Trigger* totc_interrupt_target(PlayerbotAI* botAI) { return new TotCInterruptTargetTrigger(botAI); }
    static Trigger* totc_dispel_target(PlayerbotAI* botAI) { return new TotCDispelTargetTrigger(botAI); }
    static Trigger* totc_gormok_tank_swap(PlayerbotAI* botAI) { return new TotCGormokTankSwapTrigger(botAI); }
    static Trigger* totc_snobold_on_player(PlayerbotAI* botAI) { return new TotCSnoboldOnPlayerTrigger(botAI); }
    static Trigger* totc_gormok_ranged_range(PlayerbotAI* botAI) { return new TotCGormokRangedRangeTrigger(botAI); }
    static Trigger* totc_toxin_needs_bile(PlayerbotAI* botAI) { return new TotCToxinNeedsBileTrigger(botAI); }
    static Trigger* totc_bile_can_cleanse(PlayerbotAI* botAI) { return new TotCBileCanCleanseTrigger(botAI); }
    static Trigger* totc_bile_crowded(PlayerbotAI* botAI) { return new TotCBileCrowdedTrigger(botAI); }
    static Trigger* totc_worm_tank(PlayerbotAI* botAI) { return new TotCWormTankTrigger(botAI); }
    static Trigger* totc_worm_front(PlayerbotAI* botAI) { return new TotCWormFrontTrigger(botAI); }
    static Trigger* totc_worm_priority(PlayerbotAI* botAI) { return new TotCWormPriorityTrigger(botAI); }
    static Trigger* totc_icehowl_charge(PlayerbotAI* botAI) { return new TotCIcehowlChargeTrigger(botAI); }
    static Trigger* totc_legion_flame(PlayerbotAI* botAI) { return new TotCLegionFlameTrigger(botAI); }
    static Trigger* totc_incinerate_flesh(PlayerbotAI* botAI) { return new TotCIncinerateFleshTrigger(botAI); }
    static Trigger* totc_jaraxxus_adds(PlayerbotAI* botAI) { return new TotCJaraxxusAddsTrigger(botAI); }
    static Trigger* totc_jaraxxus_add_tank(PlayerbotAI* botAI) { return new TotCJaraxxusAddTankTrigger(botAI); }
    static Trigger* totc_anub_sphere_needed(PlayerbotAI* botAI) { return new TotCAnubSphereNeededTrigger(botAI); }
    static Trigger* totc_anub_add_tank(PlayerbotAI* botAI) { return new TotCAnubAddTankTrigger(botAI); }
    static Trigger* totc_anub_burrower_patch(PlayerbotAI* botAI) { return new TotCAnubBurrowerPatchTrigger(botAI); }
    static Trigger* totc_anub_burrowers(PlayerbotAI* botAI) { return new TotCAnubBurrowersTrigger(botAI); }
    static Trigger* totc_anub_pursued(PlayerbotAI* botAI) { return new TotCAnubPursuedTrigger(botAI); }
    static Trigger* totc_twins_wrong_essence(PlayerbotAI* botAI) { return new TotCTwinsWrongEssenceTrigger(botAI); }
    static Trigger* totc_twins_tank(PlayerbotAI* botAI) { return new TotCTwinsTankTrigger(botAI); }
    static Trigger* totc_twins_camp(PlayerbotAI* botAI) { return new TotCTwinsCampTrigger(botAI); }
    static Trigger* totc_twins_target(PlayerbotAI* botAI) { return new TotCTwinsTargetTrigger(botAI); }
    static Trigger* totc_champions_pick_up(PlayerbotAI* botAI) { return new TotCChampionsPickUpTrigger(botAI); }
    static Trigger* totc_champions_kite(PlayerbotAI* botAI) { return new TotCChampionsKiteTrigger(botAI); }
    static Trigger* totc_champions_focus(PlayerbotAI* botAI) { return new TotCChampionsFocusTrigger(botAI); }
    static Trigger* totc_champions_spread(PlayerbotAI* botAI) { return new TotCChampionsSpreadTrigger(botAI); }
};

#endif
