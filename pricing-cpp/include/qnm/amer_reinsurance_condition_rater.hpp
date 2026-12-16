// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance condition inputs as supplied by the quoting front ends.
struct AmerReinsuranceConditionInput {
    std::string condition_no{};
    std::string reinsurance_ref{};
    double gross_weight_kg{};
    double net_amount{};
    double sum_insured{};
    double rate_pct{};
    double gross_amount{};
    int quantity{};
    double deductible_amount{};
};

/// AmerReinsuranceConditionRater posts amer reinsurance condition after the broker amends the slip.
class AmerReinsuranceConditionRater {
public:
    explicit AmerReinsuranceConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceConditionInput& in) const;
    double rateCommissionByAge(const AmerReinsuranceConditionInput& in) const;
    double rateBrokerageForPeril(const AmerReinsuranceConditionInput& in) const;
    double rateLevyByAge(const AmerReinsuranceConditionInput& in) const;
    double rateBrokerageByAge(const AmerReinsuranceConditionInput& in) const;
    double rateSurchargeByClass(const AmerReinsuranceConditionInput& in) const;
    double rateDiscountByAge(const AmerReinsuranceConditionInput& in) const;
    double rateLoadingByAge(const AmerReinsuranceConditionInput& in) const;
    double rateLoadingForPeril(const AmerReinsuranceConditionInput& in) const;
    double rateLevyByClass(const AmerReinsuranceConditionInput& in) const;
    double rateReserveForPeril(const AmerReinsuranceConditionInput& in) const;
    double rateBrokerageByRoute(const AmerReinsuranceConditionInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
