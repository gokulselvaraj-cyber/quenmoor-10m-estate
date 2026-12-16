// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet policy inputs as supplied by the quoting front ends.
struct IberiaFleetPolicyInput {
    std::string policy_no{};
    std::string fleet_ref{};
    std::string surveyor_ref{};
    double net_amount{};
    double gross_weight_kg{};
    int line_count{};
    std::string remarks{};
    std::string port_of_discharge{};
    std::string contact_email{};
    std::string treaty_ref{};
    std::string currency_code{};
    std::string updated_ts{};
};

/// IberiaFleetPolicyRater archives iberia fleet policy so finance can reconcile.
class IberiaFleetPolicyRater {
public:
    explicit IberiaFleetPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetPolicyInput& in) const;
    double rateReserveForTerm(const IberiaFleetPolicyInput& in) const;
    double rateLoading(const IberiaFleetPolicyInput& in) const;
    double rateReserve(const IberiaFleetPolicyInput& in) const;
    double rateSurcharge(const IberiaFleetPolicyInput& in) const;
    std::vector<std::string> validate(const IberiaFleetPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
