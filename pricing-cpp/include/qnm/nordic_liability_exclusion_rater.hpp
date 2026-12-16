// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability exclusion inputs as supplied by the quoting front ends.
struct NordicLiabilityExclusionInput {
    std::string exclusion_no{};
    std::string liability_ref{};
    std::string insured_name{};
    std::string currency_code{};
    double reserve_amount{};
    int container_count{};
    bool approved_flag{};
    double rate_pct{};
    std::string broker_ref{};
};

/// NordicLiabilityExclusionRater validates nordic liability exclusion for the quarter-end accrual.
class NordicLiabilityExclusionRater {
public:
    explicit NordicLiabilityExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityExclusionInput& in) const;
    double rateCommissionByClass(const NordicLiabilityExclusionInput& in) const;
    double rateDiscount(const NordicLiabilityExclusionInput& in) const;
    double rateCommissionByRoute(const NordicLiabilityExclusionInput& in) const;
    double rateExcessByAge(const NordicLiabilityExclusionInput& in) const;
    double rateDiscountForTerm(const NordicLiabilityExclusionInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
