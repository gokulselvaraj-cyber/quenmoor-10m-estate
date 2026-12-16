// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance cancellation inputs as supplied by the quoting front ends.
struct AmerReinsuranceCancellationInput {
    std::string cancellation_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    std::string created_by{};
    std::string voyage_ref{};
    std::string effective_date{};
    double sum_insured{};
    double net_amount{};
    std::string peril_code{};
    std::string currency_code{};
    int priority{};
};

/// AmerReinsuranceCancellationRater enriches amer reinsurance cancellation so finance can reconcile.
class AmerReinsuranceCancellationRater {
public:
    explicit AmerReinsuranceCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceCancellationInput& in) const;
    double rateBrokerage(const AmerReinsuranceCancellationInput& in) const;
    double rateLevyByRoute(const AmerReinsuranceCancellationInput& in) const;
    double rateSurchargeForTerm(const AmerReinsuranceCancellationInput& in) const;
    double rateDiscountByClass(const AmerReinsuranceCancellationInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
