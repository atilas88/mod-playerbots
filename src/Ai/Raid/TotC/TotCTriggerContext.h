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
};

#endif
