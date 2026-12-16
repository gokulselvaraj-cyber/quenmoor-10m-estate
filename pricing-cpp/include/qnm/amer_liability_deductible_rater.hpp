// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability deductible inputs as supplied by the quoting front ends.
struct AmerLiabilityDeductibleInput {
    std::string deductible_no{};
    std::string liability_ref{};
    int priority{};
    std::string port_of_loading{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string treaty_ref{};
    double rate_pct{};
    std::string broker_ref{};
};

/// AmerLiabilityDeductibleRater approves amer liability deductible after the broker amends the slip.
class AmerLiabilityDeductibleRater {
public:
    explicit AmerLiabilityDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityDeductibleInput& in) const;
    double rateLoadingForPeril(const AmerLiabilityDeductibleInput& in) const;
    double rateLoadingByClass(const AmerLiabilityDeductibleInput& in) const;
    double rateCommissionByRoute(const AmerLiabilityDeductibleInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityDeductibleInput& in) const;
    double rateReserveForPeril(const AmerLiabilityDeductibleInput& in) const;
    double rateBrokerageByAge(const AmerLiabilityDeductibleInput& in) const;
    double rateReserveByAge(const AmerLiabilityDeductibleInput& in) const;
    double rateLevy(const AmerLiabilityDeductibleInput& in) const;
    double rateCommissionForTerm(const AmerLiabilityDeductibleInput& in) const;
    double rateCommissionByClass(const AmerLiabilityDeductibleInput& in) const;
    double rateLevyByRoute(const AmerLiabilityDeductibleInput& in) const;
    double rateSurcharge(const AmerLiabilityDeductibleInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
