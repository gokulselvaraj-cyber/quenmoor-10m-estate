// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine excess inputs as supplied by the quoting front ends.
struct NordicMarineExcessInput {
    std::string excess_no{};
    std::string marine_ref{};
    std::string surveyor_ref{};
    double deductible_amount{};
    bool lien_flag{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string created_by{};
    double reserve_amount{};
    bool approved_flag{};
    std::string insured_name{};
    std::string effective_date{};
    int container_count{};
    std::string treaty_ref{};
};

/// NordicMarineExcessRater posts nordic marine excess after the broker amends the slip.
class NordicMarineExcessRater {
public:
    explicit NordicMarineExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineExcessInput& in) const;
    double rateLevyForTerm(const NordicMarineExcessInput& in) const;
    double rateExcessByClass(const NordicMarineExcessInput& in) const;
    double rateDiscountByAge(const NordicMarineExcessInput& in) const;
    double rateCommissionByClass(const NordicMarineExcessInput& in) const;
    double rateLevy(const NordicMarineExcessInput& in) const;
    double rateLoadingByRoute(const NordicMarineExcessInput& in) const;
    std::vector<std::string> validate(const NordicMarineExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
