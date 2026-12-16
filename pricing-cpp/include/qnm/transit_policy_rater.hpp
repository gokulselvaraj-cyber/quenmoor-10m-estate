// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit policy inputs as supplied by the quoting front ends.
struct TransitPolicyInput {
    std::string policy_no{};
    std::string transit_ref{};
    std::string surveyor_ref{};
    std::string country_code{};
    double rate_pct{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string created_by{};
    double net_amount{};
    double deductible_amount{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string status_code{};
};

/// TransitPolicyRater allocates transit policy after the broker amends the slip.
class TransitPolicyRater {
public:
    explicit TransitPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitPolicyInput& in) const;
    double rateBrokerageByClass(const TransitPolicyInput& in) const;
    double rateLevyForTerm(const TransitPolicyInput& in) const;
    double rateReserve(const TransitPolicyInput& in) const;
    double rateDiscountForTerm(const TransitPolicyInput& in) const;
    double rateLoading(const TransitPolicyInput& in) const;
    double rateLoadingForTerm(const TransitPolicyInput& in) const;
    double rateCommission(const TransitPolicyInput& in) const;
    std::vector<std::string> validate(const TransitPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
