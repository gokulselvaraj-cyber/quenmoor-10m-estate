// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit cancellation inputs as supplied by the quoting front ends.
struct ApacTransitCancellationInput {
    std::string cancellation_no{};
    std::string transit_ref{};
    std::string created_ts{};
    double sum_insured{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string settlement_date{};
    int priority{};
    bool lien_flag{};
    double deductible_amount{};
    std::string effective_date{};
    std::string created_by{};
};

/// ApacTransitCancellationRater reports on apac transit cancellation for the claims handler queue.
class ApacTransitCancellationRater {
public:
    explicit ApacTransitCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitCancellationInput& in) const;
    double rateSurchargeByRoute(const ApacTransitCancellationInput& in) const;
    double rateLoadingForTerm(const ApacTransitCancellationInput& in) const;
    double rateDiscount(const ApacTransitCancellationInput& in) const;
    double rateBrokerageByAge(const ApacTransitCancellationInput& in) const;
    std::vector<std::string> validate(const ApacTransitCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
