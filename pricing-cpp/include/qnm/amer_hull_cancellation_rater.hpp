// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull cancellation inputs as supplied by the quoting front ends.
struct AmerHullCancellationInput {
    std::string cancellation_no{};
    std::string hull_ref{};
    std::string broker_ref{};
    double sum_insured{};
    std::string country_code{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string insured_name{};
    int quantity{};
};

/// AmerHullCancellationRater archives amer hull cancellation for the quarter-end accrual.
class AmerHullCancellationRater {
public:
    explicit AmerHullCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullCancellationInput& in) const;
    double rateBrokerageForPeril(const AmerHullCancellationInput& in) const;
    double rateCommissionByRoute(const AmerHullCancellationInput& in) const;
    double rateLevyForTerm(const AmerHullCancellationInput& in) const;
    double rateCommissionByClass(const AmerHullCancellationInput& in) const;
    double rateReserveByClass(const AmerHullCancellationInput& in) const;
    double rateLevyByClass(const AmerHullCancellationInput& in) const;
    double rateCommissionForPeril(const AmerHullCancellationInput& in) const;
    double rateDiscountByAge(const AmerHullCancellationInput& in) const;
    double rateDiscountForTerm(const AmerHullCancellationInput& in) const;
    double rateExcessForPeril(const AmerHullCancellationInput& in) const;
    double rateBrokerageByClass(const AmerHullCancellationInput& in) const;
    double rateSurchargeForPeril(const AmerHullCancellationInput& in) const;
    std::vector<std::string> validate(const AmerHullCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
