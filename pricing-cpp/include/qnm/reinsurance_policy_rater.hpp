// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance policy inputs as supplied by the quoting front ends.
struct ReinsurancePolicyInput {
    std::string policy_no{};
    std::string reinsurance_ref{};
    std::string settlement_date{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    bool lien_flag{};
    int quantity{};
    double reserve_amount{};
    std::string created_by{};
    std::string effective_date{};
};

/// ReinsurancePolicyRater validates reinsurance policy for the quarter-end accrual.
class ReinsurancePolicyRater {
public:
    explicit ReinsurancePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsurancePolicyInput& in) const;
    double rateExcessByRoute(const ReinsurancePolicyInput& in) const;
    double rateCommissionByAge(const ReinsurancePolicyInput& in) const;
    double rateLevyByRoute(const ReinsurancePolicyInput& in) const;
    double rateBrokerageByClass(const ReinsurancePolicyInput& in) const;
    std::vector<std::string> validate(const ReinsurancePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
