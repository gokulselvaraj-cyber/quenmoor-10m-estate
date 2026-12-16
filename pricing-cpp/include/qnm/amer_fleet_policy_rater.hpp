// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet policy inputs as supplied by the quoting front ends.
struct AmerFleetPolicyInput {
    std::string policy_no{};
    std::string fleet_ref{};
    std::string port_of_discharge{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string country_code{};
    std::string contact_email{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    int container_count{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string remarks{};
};

/// AmerFleetPolicyRater flags amer fleet policy for the claims handler queue.
class AmerFleetPolicyRater {
public:
    explicit AmerFleetPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetPolicyInput& in) const;
    double rateLevyForTerm(const AmerFleetPolicyInput& in) const;
    double rateLevy(const AmerFleetPolicyInput& in) const;
    double rateDiscountByAge(const AmerFleetPolicyInput& in) const;
    double rateLevyByClass(const AmerFleetPolicyInput& in) const;
    double rateSurchargeByAge(const AmerFleetPolicyInput& in) const;
    double rateLoadingByAge(const AmerFleetPolicyInput& in) const;
    std::vector<std::string> validate(const AmerFleetPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
