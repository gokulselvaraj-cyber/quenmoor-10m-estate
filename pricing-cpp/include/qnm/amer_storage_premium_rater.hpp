// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage premium inputs as supplied by the quoting front ends.
struct AmerStoragePremiumInput {
    std::string premium_no{};
    std::string storage_ref{};
    std::string surveyor_ref{};
    std::string remarks{};
    double gross_weight_kg{};
    double rate_pct{};
    double reserve_amount{};
    double sum_insured{};
    int priority{};
};

/// AmerStoragePremiumRater approves amer storage premium for the quarter-end accrual.
class AmerStoragePremiumRater {
public:
    explicit AmerStoragePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStoragePremiumInput& in) const;
    double rateCommissionForTerm(const AmerStoragePremiumInput& in) const;
    double rateReserve(const AmerStoragePremiumInput& in) const;
    double rateReserveForTerm(const AmerStoragePremiumInput& in) const;
    double rateDiscountForTerm(const AmerStoragePremiumInput& in) const;
    double rateBrokerage(const AmerStoragePremiumInput& in) const;
    double rateBrokerageByRoute(const AmerStoragePremiumInput& in) const;
    double rateDiscountByRoute(const AmerStoragePremiumInput& in) const;
    double rateDiscount(const AmerStoragePremiumInput& in) const;
    double rateLoadingByAge(const AmerStoragePremiumInput& in) const;
    double rateExcess(const AmerStoragePremiumInput& in) const;
    double rateLevyForPeril(const AmerStoragePremiumInput& in) const;
    std::vector<std::string> validate(const AmerStoragePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
