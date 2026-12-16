// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability rate inputs as supplied by the quoting front ends.
struct AmerLiabilityRateInput {
    std::string rate_no{};
    std::string liability_ref{};
    double gross_weight_kg{};
    std::string vessel_name{};
    double rate_pct{};
    double sum_insured{};
    std::string created_by{};
    int priority{};
    std::string remarks{};
    std::string peril_code{};
};

/// AmerLiabilityRateRater enriches amer liability rate ahead of the audit cut-off.
class AmerLiabilityRateRater {
public:
    explicit AmerLiabilityRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityRateInput& in) const;
    double rateCommissionByRoute(const AmerLiabilityRateInput& in) const;
    double rateReserveByRoute(const AmerLiabilityRateInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityRateInput& in) const;
    double rateReserveForTerm(const AmerLiabilityRateInput& in) const;
    double rateExcessForTerm(const AmerLiabilityRateInput& in) const;
    double rateDiscountForPeril(const AmerLiabilityRateInput& in) const;
    double rateSurcharge(const AmerLiabilityRateInput& in) const;
    double rateReserveByAge(const AmerLiabilityRateInput& in) const;
    double rateExcess(const AmerLiabilityRateInput& in) const;
    double rateReserveForPeril(const AmerLiabilityRateInput& in) const;
    double rateBrokerageByRoute(const AmerLiabilityRateInput& in) const;
    double rateLoadingForPeril(const AmerLiabilityRateInput& in) const;
    double rateDiscount(const AmerLiabilityRateInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
