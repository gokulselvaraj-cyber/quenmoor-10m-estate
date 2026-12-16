// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet policy inputs as supplied by the quoting front ends.
struct FleetPolicyInput {
    std::string policy_no{};
    std::string fleet_ref{};
    std::string remarks{};
    bool approved_flag{};
    std::string country_code{};
    std::string vessel_name{};
    double gross_amount{};
    std::string created_ts{};
    double tax_amount{};
    double sum_insured{};
    double reserve_amount{};
    int line_count{};
};

/// FleetPolicyRater recalculates fleet policy for the claims handler queue.
class FleetPolicyRater {
public:
    explicit FleetPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetPolicyInput& in) const;
    double rateLevyByClass(const FleetPolicyInput& in) const;
    double rateLevyByRoute(const FleetPolicyInput& in) const;
    double rateLoadingByAge(const FleetPolicyInput& in) const;
    double rateDiscountForTerm(const FleetPolicyInput& in) const;
    double rateReserveForTerm(const FleetPolicyInput& in) const;
    double rateLoadingForTerm(const FleetPolicyInput& in) const;
    double rateReserveByAge(const FleetPolicyInput& in) const;
    std::vector<std::string> validate(const FleetPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
