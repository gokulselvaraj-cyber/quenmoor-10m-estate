// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker accumulation inputs as supplied by the quoting front ends.
struct AmerBrokerAccumulationInput {
    std::string accumulation_no{};
    std::string broker_ref{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string created_ts{};
    bool approved_flag{};
    std::string peril_code{};
    std::string effective_date{};
    int container_count{};
    std::string voyage_ref{};
    double deductible_amount{};
    double gross_weight_kg{};
};

/// AmerBrokerAccumulationRater enriches amer broker accumulation so finance can reconcile.
class AmerBrokerAccumulationRater {
public:
    explicit AmerBrokerAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerAccumulationInput& in) const;
    double rateCommissionByClass(const AmerBrokerAccumulationInput& in) const;
    double rateDiscountForTerm(const AmerBrokerAccumulationInput& in) const;
    double rateLevyByAge(const AmerBrokerAccumulationInput& in) const;
    double rateExcessByRoute(const AmerBrokerAccumulationInput& in) const;
    std::vector<std::string> validate(const AmerBrokerAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
