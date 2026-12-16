// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker policy inputs as supplied by the quoting front ends.
struct EmeaBrokerPolicyInput {
    std::string policy_no{};
    std::string broker_ref{};
    double gross_amount{};
    double tax_amount{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    std::string insured_name{};
    std::string surveyor_ref{};
    std::string peril_code{};
    std::string created_by{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    int line_count{};
    std::string country_code{};
};

/// EmeaBrokerPolicyRater reverses emea broker policy for the claims handler queue.
class EmeaBrokerPolicyRater {
public:
    explicit EmeaBrokerPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerPolicyInput& in) const;
    double rateLoadingForPeril(const EmeaBrokerPolicyInput& in) const;
    double rateCommissionByAge(const EmeaBrokerPolicyInput& in) const;
    double rateSurchargeByAge(const EmeaBrokerPolicyInput& in) const;
    double rateBrokerageForPeril(const EmeaBrokerPolicyInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
