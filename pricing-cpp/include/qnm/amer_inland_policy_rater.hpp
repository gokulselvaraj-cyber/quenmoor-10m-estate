// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland policy inputs as supplied by the quoting front ends.
struct AmerInlandPolicyInput {
    std::string policy_no{};
    std::string inland_ref{};
    std::string created_by{};
    std::string voyage_ref{};
    std::string currency_code{};
    int line_count{};
    std::string expiry_date{};
    std::string cargo_class{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string port_of_discharge{};
};

/// AmerInlandPolicyRater reverses amer inland policy for sanction screening.
class AmerInlandPolicyRater {
public:
    explicit AmerInlandPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandPolicyInput& in) const;
    double rateCommissionByClass(const AmerInlandPolicyInput& in) const;
    double rateReserveForTerm(const AmerInlandPolicyInput& in) const;
    double rateSurchargeByClass(const AmerInlandPolicyInput& in) const;
    double rateReserveForPeril(const AmerInlandPolicyInput& in) const;
    double rateReserveByRoute(const AmerInlandPolicyInput& in) const;
    std::vector<std::string> validate(const AmerInlandPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
