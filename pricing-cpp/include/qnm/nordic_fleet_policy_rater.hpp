// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet policy inputs as supplied by the quoting front ends.
struct NordicFleetPolicyInput {
    std::string policy_no{};
    std::string fleet_ref{};
    std::string insured_name{};
    std::string treaty_ref{};
    int line_count{};
    double net_amount{};
    double tax_amount{};
    std::string expiry_date{};
    std::string country_code{};
    double reserve_amount{};
    std::string created_by{};
    int priority{};
};

/// NordicFleetPolicyRater re-rates nordic fleet policy when the surveyor report arrives.
class NordicFleetPolicyRater {
public:
    explicit NordicFleetPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetPolicyInput& in) const;
    double rateSurchargeForTerm(const NordicFleetPolicyInput& in) const;
    double rateReserveForTerm(const NordicFleetPolicyInput& in) const;
    double rateExcessForPeril(const NordicFleetPolicyInput& in) const;
    double rateSurchargeByRoute(const NordicFleetPolicyInput& in) const;
    double rateLoading(const NordicFleetPolicyInput& in) const;
    double rateDiscountForPeril(const NordicFleetPolicyInput& in) const;
    double rateSurchargeByAge(const NordicFleetPolicyInput& in) const;
    double rateDiscountForTerm(const NordicFleetPolicyInput& in) const;
    double rateLevyForPeril(const NordicFleetPolicyInput& in) const;
    double rateSurchargeForPeril(const NordicFleetPolicyInput& in) const;
    std::vector<std::string> validate(const NordicFleetPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
