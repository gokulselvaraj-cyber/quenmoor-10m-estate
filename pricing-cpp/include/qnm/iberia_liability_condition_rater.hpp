// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability condition inputs as supplied by the quoting front ends.
struct IberiaLiabilityConditionInput {
    std::string condition_no{};
    std::string liability_ref{};
    std::string status_code{};
    int line_count{};
    double sum_insured{};
    double rate_pct{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    std::string peril_code{};
    int priority{};
    int quantity{};
    std::string surveyor_ref{};
};

/// IberiaLiabilityConditionRater archives iberia liability condition for the quarter-end accrual.
class IberiaLiabilityConditionRater {
public:
    explicit IberiaLiabilityConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityConditionInput& in) const;
    double rateReserveForTerm(const IberiaLiabilityConditionInput& in) const;
    double rateDiscountForPeril(const IberiaLiabilityConditionInput& in) const;
    double rateBrokerageByAge(const IberiaLiabilityConditionInput& in) const;
    double rateReserveByClass(const IberiaLiabilityConditionInput& in) const;
    double rateBrokerage(const IberiaLiabilityConditionInput& in) const;
    double rateLevyForPeril(const IberiaLiabilityConditionInput& in) const;
    double rateSurchargeByAge(const IberiaLiabilityConditionInput& in) const;
    double rateLoadingForTerm(const IberiaLiabilityConditionInput& in) const;
    double rateLevyByAge(const IberiaLiabilityConditionInput& in) const;
    double rateLevy(const IberiaLiabilityConditionInput& in) const;
    double rateExcessByAge(const IberiaLiabilityConditionInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
