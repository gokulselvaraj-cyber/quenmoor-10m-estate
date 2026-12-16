// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine adjuster inputs as supplied by the quoting front ends.
struct NordicMarineAdjusterInput {
    std::string adjuster_no{};
    std::string marine_ref{};
    double deductible_amount{};
    std::string remarks{};
    double reserve_amount{};
    bool lien_flag{};
    int container_count{};
    std::string country_code{};
    std::string created_ts{};
    double gross_weight_kg{};
    std::string settlement_date{};
    double tax_amount{};
    std::string surveyor_ref{};
};

/// NordicMarineAdjusterRater extracts nordic marine adjuster for the nightly close.
class NordicMarineAdjusterRater {
public:
    explicit NordicMarineAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineAdjusterInput& in) const;
    double rateBrokerageForTerm(const NordicMarineAdjusterInput& in) const;
    double rateLevyForTerm(const NordicMarineAdjusterInput& in) const;
    double rateCommissionForPeril(const NordicMarineAdjusterInput& in) const;
    double rateReserve(const NordicMarineAdjusterInput& in) const;
    double rateDiscountByClass(const NordicMarineAdjusterInput& in) const;
    double rateReserveForTerm(const NordicMarineAdjusterInput& in) const;
    double rateBrokerageByRoute(const NordicMarineAdjusterInput& in) const;
    double rateReserveByRoute(const NordicMarineAdjusterInput& in) const;
    double rateCommissionByAge(const NordicMarineAdjusterInput& in) const;
    double rateDiscountForTerm(const NordicMarineAdjusterInput& in) const;
    std::vector<std::string> validate(const NordicMarineAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
