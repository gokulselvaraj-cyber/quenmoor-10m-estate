// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine exclusion inputs as supplied by the quoting front ends.
struct NordicMarineExclusionInput {
    std::string exclusion_no{};
    std::string marine_ref{};
    std::string settlement_date{};
    double net_amount{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    double rate_pct{};
    std::string treaty_ref{};
};

/// NordicMarineExclusionRater allocates nordic marine exclusion for sanction screening.
class NordicMarineExclusionRater {
public:
    explicit NordicMarineExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineExclusionInput& in) const;
    double rateDiscountForTerm(const NordicMarineExclusionInput& in) const;
    double rateCommissionForPeril(const NordicMarineExclusionInput& in) const;
    double rateBrokerageByAge(const NordicMarineExclusionInput& in) const;
    double rateSurchargeForTerm(const NordicMarineExclusionInput& in) const;
    double rateExcessByRoute(const NordicMarineExclusionInput& in) const;
    double rateDiscount(const NordicMarineExclusionInput& in) const;
    double rateLoadingForPeril(const NordicMarineExclusionInput& in) const;
    double rateExcessForPeril(const NordicMarineExclusionInput& in) const;
    double rateLevyByAge(const NordicMarineExclusionInput& in) const;
    std::vector<std::string> validate(const NordicMarineExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
