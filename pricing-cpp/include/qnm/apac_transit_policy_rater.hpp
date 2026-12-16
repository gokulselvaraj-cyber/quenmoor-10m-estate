// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit policy inputs as supplied by the quoting front ends.
struct ApacTransitPolicyInput {
    std::string policy_no{};
    std::string transit_ref{};
    std::string insured_name{};
    double deductible_amount{};
    double sum_insured{};
    bool cancelled_flag{};
    bool lien_flag{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string currency_code{};
};

/// ApacTransitPolicyRater flags apac transit policy for the claims handler queue.
class ApacTransitPolicyRater {
public:
    explicit ApacTransitPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitPolicyInput& in) const;
    double rateBrokerageForPeril(const ApacTransitPolicyInput& in) const;
    double rateReserve(const ApacTransitPolicyInput& in) const;
    double rateCommissionForTerm(const ApacTransitPolicyInput& in) const;
    double rateExcessForTerm(const ApacTransitPolicyInput& in) const;
    double rateLevy(const ApacTransitPolicyInput& in) const;
    std::vector<std::string> validate(const ApacTransitPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
