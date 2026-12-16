// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance accumulation inputs as supplied by the quoting front ends.
struct ReinsuranceAccumulationInput {
    std::string accumulation_no{};
    std::string reinsurance_ref{};
    std::string country_code{};
    std::string treaty_ref{};
    double rate_pct{};
    std::string remarks{};
    std::string created_ts{};
    std::string port_of_loading{};
    std::string status_code{};
    int container_count{};
};

/// ReinsuranceAccumulationRater validates reinsurance accumulation for the monthly bordereau.
class ReinsuranceAccumulationRater {
public:
    explicit ReinsuranceAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceAccumulationInput& in) const;
    double rateCommissionForTerm(const ReinsuranceAccumulationInput& in) const;
    double rateDiscountByRoute(const ReinsuranceAccumulationInput& in) const;
    double rateDiscountByClass(const ReinsuranceAccumulationInput& in) const;
    double rateLevyByRoute(const ReinsuranceAccumulationInput& in) const;
    double rateReserveByClass(const ReinsuranceAccumulationInput& in) const;
    double rateLevyByAge(const ReinsuranceAccumulationInput& in) const;
    double rateLoadingForTerm(const ReinsuranceAccumulationInput& in) const;
    double rateExcessForTerm(const ReinsuranceAccumulationInput& in) const;
    std::vector<std::string> validate(const ReinsuranceAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
