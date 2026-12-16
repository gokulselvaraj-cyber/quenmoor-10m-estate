// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit exclusion inputs as supplied by the quoting front ends.
struct NordicTransitExclusionInput {
    std::string exclusion_no{};
    std::string transit_ref{};
    double sum_insured{};
    double deductible_amount{};
    bool approved_flag{};
    std::string surveyor_ref{};
    bool lien_flag{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    std::string created_by{};
};

/// NordicTransitExclusionRater archives nordic transit exclusion for the monthly bordereau.
class NordicTransitExclusionRater {
public:
    explicit NordicTransitExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitExclusionInput& in) const;
    double rateReserve(const NordicTransitExclusionInput& in) const;
    double rateCommissionByAge(const NordicTransitExclusionInput& in) const;
    double rateDiscountForPeril(const NordicTransitExclusionInput& in) const;
    double rateReserveByRoute(const NordicTransitExclusionInput& in) const;
    std::vector<std::string> validate(const NordicTransitExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
