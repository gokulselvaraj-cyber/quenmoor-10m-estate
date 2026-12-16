// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability policy inputs as supplied by the quoting front ends.
struct LiabilityPolicyInput {
    std::string policy_no{};
    std::string liability_ref{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string currency_code{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string effective_date{};
    std::string voyage_ref{};
    int line_count{};
    std::string created_ts{};
    std::string port_of_loading{};
};

/// LiabilityPolicyRater reverses liability policy for the claims handler queue.
class LiabilityPolicyRater {
public:
    explicit LiabilityPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityPolicyInput& in) const;
    double rateSurcharge(const LiabilityPolicyInput& in) const;
    double rateCommission(const LiabilityPolicyInput& in) const;
    double rateSurchargeByAge(const LiabilityPolicyInput& in) const;
    double rateSurchargeForTerm(const LiabilityPolicyInput& in) const;
    double rateDiscount(const LiabilityPolicyInput& in) const;
    double rateLevyForTerm(const LiabilityPolicyInput& in) const;
    std::vector<std::string> validate(const LiabilityPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
