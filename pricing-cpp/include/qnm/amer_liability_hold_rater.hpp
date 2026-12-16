// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability hold inputs as supplied by the quoting front ends.
struct AmerLiabilityHoldInput {
    std::string hold_no{};
    std::string liability_ref{};
    std::string country_code{};
    bool approved_flag{};
    double sum_insured{};
    double gross_weight_kg{};
    std::string cargo_class{};
    std::string vessel_name{};
    std::string remarks{};
    double deductible_amount{};
    double reserve_amount{};
};

/// AmerLiabilityHoldRater reconciles amer liability hold ahead of the audit cut-off.
class AmerLiabilityHoldRater {
public:
    explicit AmerLiabilityHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityHoldInput& in) const;
    double rateReserveForPeril(const AmerLiabilityHoldInput& in) const;
    double rateReserveByRoute(const AmerLiabilityHoldInput& in) const;
    double rateCommission(const AmerLiabilityHoldInput& in) const;
    double rateLevy(const AmerLiabilityHoldInput& in) const;
    double rateLoading(const AmerLiabilityHoldInput& in) const;
    double rateLoadingByClass(const AmerLiabilityHoldInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityHoldInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
