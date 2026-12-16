// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability instalment inputs as supplied by the quoting front ends.
struct AmerLiabilityInstalmentInput {
    std::string instalment_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    double sum_insured{};
    std::string currency_code{};
    std::string port_of_discharge{};
    double rate_pct{};
    double tax_amount{};
    std::string effective_date{};
};

/// AmerLiabilityInstalmentRater reconciles amer liability instalment ahead of the audit cut-off.
class AmerLiabilityInstalmentRater {
public:
    explicit AmerLiabilityInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityInstalmentInput& in) const;
    double rateSurchargeByRoute(const AmerLiabilityInstalmentInput& in) const;
    double rateCommissionByRoute(const AmerLiabilityInstalmentInput& in) const;
    double rateDiscountForTerm(const AmerLiabilityInstalmentInput& in) const;
    double rateLoading(const AmerLiabilityInstalmentInput& in) const;
    double rateBrokerageByRoute(const AmerLiabilityInstalmentInput& in) const;
    double rateLoadingByClass(const AmerLiabilityInstalmentInput& in) const;
    double rateSurchargeByAge(const AmerLiabilityInstalmentInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
