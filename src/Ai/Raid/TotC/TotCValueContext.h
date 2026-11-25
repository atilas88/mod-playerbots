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

class TotCJaraxxusStateValue : public CalculatedValue<TrialOfTheCrusader::JaraxxusState>
{
public:
    TotCJaraxxusStateValue(PlayerbotAI* botAI)
        : CalculatedValue<TrialOfTheCrusader::JaraxxusState>(botAI, "totc jaraxxus state",
                                                             TrialOfTheCrusader::VALUE_CHECK_INTERVAL)
    {
    }

protected:
    TrialOfTheCrusader::JaraxxusState Calculate() override;
};

class TotCIncinerateTargetValue : public ObjectGuidCalculatedValue
{
public:
    TotCIncinerateTargetValue(PlayerbotAI* botAI)
        : ObjectGuidCalculatedValue(botAI, "totc incinerate target", TrialOfTheCrusader::VALUE_CHECK_INTERVAL)
    {
    }

protected:
    ObjectGuid Calculate() override;
};

class TotCAnubarakStateValue : public CalculatedValue<TrialOfTheCrusader::AnubarakState>
{
public:
    TotCAnubarakStateValue(PlayerbotAI* botAI)
        : CalculatedValue<TrialOfTheCrusader::AnubarakState>(botAI, "totc anubarak state",
                                                             TrialOfTheCrusader::VALUE_CHECK_INTERVAL)
    {
    }

protected:
    TrialOfTheCrusader::AnubarakState Calculate() override;
};

class TotCTwinsStateValue : public CalculatedValue<TrialOfTheCrusader::TwinsState>
{
public:
    TotCTwinsStateValue(PlayerbotAI* botAI)
        : CalculatedValue<TrialOfTheCrusader::TwinsState>(botAI, "totc twins state",
                                                          TrialOfTheCrusader::VALUE_CHECK_INTERVAL)
    {
    }

protected:
    TrialOfTheCrusader::TwinsState Calculate() override;
};

class TotCChampionsStateValue : public CalculatedValue<TrialOfTheCrusader::ChampionsState>
{
public:
    TotCChampionsStateValue(PlayerbotAI* botAI)
        : CalculatedValue<TrialOfTheCrusader::ChampionsState>(botAI, "totc champions state",
                                                              TrialOfTheCrusader::CHAMPIONS_STATE_CHECK_INTERVAL)
    {
    }

protected:
    TrialOfTheCrusader::ChampionsState Calculate() override;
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
        creators["totc jaraxxus state"] = &RaidTotCValueContext::totc_jaraxxus_state;
        creators["totc incinerate target"] = &RaidTotCValueContext::totc_incinerate_target;
        creators["totc anubarak state"] = &RaidTotCValueContext::totc_anubarak_state;
        creators["totc twins state"] = &RaidTotCValueContext::totc_twins_state;
        creators["totc champions state"] = &RaidTotCValueContext::totc_champions_state;
    }

private:
    static UntypedValue* totc_hazards(PlayerbotAI* botAI) { return new TotCHazardsValue(botAI); }
    static UntypedValue* totc_interrupt_target(PlayerbotAI* botAI) { return new TotCInterruptTargetValue(botAI); }
    static UntypedValue* totc_dispel_target(PlayerbotAI* botAI) { return new TotCDispelTargetValue(botAI); }
    static UntypedValue* totc_beasts_state(PlayerbotAI* botAI) { return new TotCBeastsStateValue(botAI); }
    static UntypedValue* totc_snobold_target(PlayerbotAI* botAI) { return new TotCSnoboldTargetValue(botAI); }
    static UntypedValue* totc_cleanse_partner(PlayerbotAI* botAI) { return new TotCCleansePartnerValue(botAI); }
    static UntypedValue* totc_bile_crowded(PlayerbotAI* botAI) { return new TotCBileCrowdedValue(botAI); }
    static UntypedValue* totc_jaraxxus_state(PlayerbotAI* botAI) { return new TotCJaraxxusStateValue(botAI); }
    static UntypedValue* totc_incinerate_target(PlayerbotAI* botAI) { return new TotCIncinerateTargetValue(botAI); }
    static UntypedValue* totc_anubarak_state(PlayerbotAI* botAI) { return new TotCAnubarakStateValue(botAI); }
    static UntypedValue* totc_twins_state(PlayerbotAI* botAI) { return new TotCTwinsStateValue(botAI); }
    static UntypedValue* totc_champions_state(PlayerbotAI* botAI) { return new TotCChampionsStateValue(botAI); }
};

#endif
