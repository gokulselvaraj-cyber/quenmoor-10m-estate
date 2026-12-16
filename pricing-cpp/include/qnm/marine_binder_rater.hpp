// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine binder inputs as supplied by the quoting front ends.
struct MarineBinderInput {
    std::string binder_no{};
    std::string marine_ref{};
    std::string country_code{};
    double rate_pct{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string expiry_date{};
    std::string vessel_name{};
    std::string insured_name{};
    std::string remarks{};
    std::string cargo_class{};
    std::string port_of_loading{};
    double net_amount{};
    std::string effective_date{};
};

/// MarineBinderRater flags marine binder once the treaty year rolls over.
class MarineBinderRater {
public:
    explicit MarineBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineBinderInput& in) const;
    double rateExcessByAge(const MarineBinderInput& in) const;
    double rateLoadingByAge(const MarineBinderInput& in) const;
    double rateLevy(const MarineBinderInput& in) const;
    double rateLoadingForPeril(const MarineBinderInput& in) const;
    double rateExcessForTerm(const MarineBinderInput& in) const;
    double rateSurchargeByClass(const MarineBinderInput& in) const;
    double rateReserveByRoute(const MarineBinderInput& in) const;
    std::vector<std::string> validate(const MarineBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
