/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOTCVALUECONTEXT_H
#define PLAYERBOTS_TOTCVALUECONTEXT_H

#include "NamedObjectContext.h"
#include "ObjectGuid.h"
#include "PlayerbotAI.h"
#include "TotCShared.h"
#include "Value.h"
#include <vector>

class TotCHazardsValue : public CalculatedValue<std::vector<TrialOfTheCrusader::Hazard>>
{
public:
    TotCHazardsValue(PlayerbotAI* botAI)
        : CalculatedValue<std::vector<TrialOfTheCrusader::Hazard>>(botAI, "totc hazards",
                                                                   TrialOfTheCrusader::VALUE_CHECK_INTERVAL)
    {
    }

protected:
    std::vector<TrialOfTheCrusader::Hazard> Calculate() override;
};

class TotCInterruptTargetValue : public ObjectGuidCalculatedValue
{
public:
    TotCInterruptTargetValue(PlayerbotAI* botAI)
        : ObjectGuidCalculatedValue(botAI, "totc interrupt target", TrialOfTheCrusader::VALUE_CHECK_INTERVAL)
    {
    }

protected:
    ObjectGuid Calculate() override;
};

class TotCDispelTargetValue : public ObjectGuidCalculatedValue
{
public:
    TotCDispelTargetValue(PlayerbotAI* botAI)
        : ObjectGuidCalculatedValue(botAI, "totc dispel target", TrialOfTheCrusader::VALUE_CHECK_INTERVAL)
    {
    }

protected:
    ObjectGuid Calculate() override;
};

class TotCBeastsStateValue : public CalculatedValue<TrialOfTheCrusader::BeastsState>
{
public:
    TotCBeastsStateValue(PlayerbotAI* botAI)
        : CalculatedValue<TrialOfTheCrusader::BeastsState>(botAI, "totc beasts state",
                                                           TrialOfTheCrusader::BEASTS_STATE_CHECK_INTERVAL)
    {
    }

protected:
    TrialOfTheCrusader::BeastsState Calculate() override;
};

class TotCSnoboldTargetValue : public ObjectGuidCalculatedValue
{
public:
    TotCSnoboldTargetValue(PlayerbotAI* botAI)
        : ObjectGuidCalculatedValue(botAI, "totc snobold target", TrialOfTheCrusader::VALUE_CHECK_INTERVAL)
    {
    }

protected:
    ObjectGuid Calculate() override;
};

class TotCCleansePartnerValue : public ObjectGuidCalculatedValue
{
public:
    TotCCleansePartnerValue(PlayerbotAI* botAI)
        : ObjectGuidCalculatedValue(botAI, "totc cleanse partner", TrialOfTheCrusader::VALUE_CHECK_INTERVAL)
    {
    }

protected:
    ObjectGuid Calculate() override;
};

class TotCBileCrowdedValue : public BoolCalculatedValue
{
public:
    TotCBileCrowdedValue(PlayerbotAI* botAI)
        : BoolCalculatedValue(botAI, "totc bile crowded", TrialOfTheCrusader::VALUE_CHECK_INTERVAL)
    {
    }

protected:
    bool Calculate() override;
};

class RaidTotCValueContext : public NamedObjectContext<UntypedValue>
{
public:
    RaidTotCValueContext()
    {
        creators["totc hazards"] = &RaidTotCValueContext::totc_hazards;
        creators["totc interrupt target"] = &RaidTotCValueContext::totc_interrupt_target;
        creators["totc dispel target"] = &RaidTotCValueContext::totc_dispel_target;
        creators["totc beasts state"] = &RaidTotCValueContext::totc_beasts_state;
        creators["totc snobold target"] = &RaidTotCValueContext::totc_snobold_target;
        creators["totc cleanse partner"] = &RaidTotCValueContext::totc_cleanse_partner;
        creators["totc bile crowded"] = &RaidTotCValueContext::totc_bile_crowded;
    }

private:
    static UntypedValue* totc_hazards(PlayerbotAI* botAI) { return new TotCHazardsValue(botAI); }
    static UntypedValue* totc_interrupt_target(PlayerbotAI* botAI) { return new TotCInterruptTargetValue(botAI); }
    static UntypedValue* totc_dispel_target(PlayerbotAI* botAI) { return new TotCDispelTargetValue(botAI); }
    static UntypedValue* totc_beasts_state(PlayerbotAI* botAI) { return new TotCBeastsStateValue(botAI); }
    static UntypedValue* totc_snobold_target(PlayerbotAI* botAI) { return new TotCSnoboldTargetValue(botAI); }
    static UntypedValue* totc_cleanse_partner(PlayerbotAI* botAI) { return new TotCCleansePartnerValue(botAI); }
    static UntypedValue* totc_bile_crowded(PlayerbotAI* botAI) { return new TotCBileCrowdedValue(botAI); }
};

#endif
