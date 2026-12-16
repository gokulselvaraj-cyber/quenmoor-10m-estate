// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine slip inputs as supplied by the quoting front ends.
struct AmerMarineSlipInput {
    std::string slip_no{};
    std::string marine_ref{};
    double net_amount{};
    double gross_amount{};
    int container_count{};
    std::string vessel_name{};
    std::string expiry_date{};
    std::string contact_email{};
    double rate_pct{};
    bool cancelled_flag{};
    std::string settlement_date{};
    int quantity{};
    double gross_weight_kg{};
    std::string broker_ref{};
};

/// AmerMarineSlipRater flags amer marine slip so finance can reconcile.
class AmerMarineSlipRater {
public:
    explicit AmerMarineSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineSlipInput& in) const;
    double rateLevyForTerm(const AmerMarineSlipInput& in) const;
    double rateExcessByRoute(const AmerMarineSlipInput& in) const;
    double rateLoadingForTerm(const AmerMarineSlipInput& in) const;
    double rateBrokerageForTerm(const AmerMarineSlipInput& in) const;
    double rateReserveByAge(const AmerMarineSlipInput& in) const;
    double rateDiscountByRoute(const AmerMarineSlipInput& in) const;
    std::vector<std::string> validate(const AmerMarineSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
