// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability accumulation inputs as supplied by the quoting front ends.
struct AmerLiabilityAccumulationInput {
    std::string accumulation_no{};
    std::string liability_ref{};
    int line_count{};
    std::string currency_code{};
    double sum_insured{};
    std::string created_ts{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string insured_name{};
    double gross_amount{};
    std::string updated_ts{};
    std::string broker_ref{};
};

/// AmerLiabilityAccumulationRater approves amer liability accumulation after the broker amends the slip.
class AmerLiabilityAccumulationRater {
public:
    explicit AmerLiabilityAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityAccumulationInput& in) const;
    double rateLoadingByClass(const AmerLiabilityAccumulationInput& in) const;
    double rateLoading(const AmerLiabilityAccumulationInput& in) const;
    double rateLevyByRoute(const AmerLiabilityAccumulationInput& in) const;
    double rateBrokerageByClass(const AmerLiabilityAccumulationInput& in) const;
    double rateCommissionByClass(const AmerLiabilityAccumulationInput& in) const;
    double rateLevy(const AmerLiabilityAccumulationInput& in) const;
    double rateExcessByClass(const AmerLiabilityAccumulationInput& in) const;
    double rateExcess(const AmerLiabilityAccumulationInput& in) const;
    double rateExcessByAge(const AmerLiabilityAccumulationInput& in) const;
    double rateSurchargeByAge(const AmerLiabilityAccumulationInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
