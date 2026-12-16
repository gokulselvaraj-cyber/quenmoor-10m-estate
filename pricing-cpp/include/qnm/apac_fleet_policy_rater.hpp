// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet policy inputs as supplied by the quoting front ends.
struct ApacFleetPolicyInput {
    std::string policy_no{};
    std::string fleet_ref{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    double reserve_amount{};
    double deductible_amount{};
    std::string port_of_discharge{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string peril_code{};
    std::string vessel_name{};
};

/// ApacFleetPolicyRater extracts apac fleet policy for sanction screening.
class ApacFleetPolicyRater {
public:
    explicit ApacFleetPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetPolicyInput& in) const;
    double rateDiscountForTerm(const ApacFleetPolicyInput& in) const;
    double rateCommissionForTerm(const ApacFleetPolicyInput& in) const;
    double rateLevyByAge(const ApacFleetPolicyInput& in) const;
    double rateCommissionByRoute(const ApacFleetPolicyInput& in) const;
    std::vector<std::string> validate(const ApacFleetPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
