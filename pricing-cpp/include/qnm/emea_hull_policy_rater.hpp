// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull policy inputs as supplied by the quoting front ends.
struct EmeaHullPolicyInput {
    std::string policy_no{};
    std::string hull_ref{};
    double rate_pct{};
    double tax_amount{};
    double net_amount{};
    std::string insured_name{};
    std::string created_ts{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string status_code{};
};

/// EmeaHullPolicyRater flags emea hull policy after the broker amends the slip.
class EmeaHullPolicyRater {
public:
    explicit EmeaHullPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullPolicyInput& in) const;
    double rateSurchargeByRoute(const EmeaHullPolicyInput& in) const;
    double rateReserveForTerm(const EmeaHullPolicyInput& in) const;
    double rateDiscountByRoute(const EmeaHullPolicyInput& in) const;
    double rateDiscount(const EmeaHullPolicyInput& in) const;
    double rateReserveByRoute(const EmeaHullPolicyInput& in) const;
    double rateReserveForPeril(const EmeaHullPolicyInput& in) const;
    double rateSurcharge(const EmeaHullPolicyInput& in) const;
    double rateLevy(const EmeaHullPolicyInput& in) const;
    double rateBrokerageForTerm(const EmeaHullPolicyInput& in) const;
    std::vector<std::string> validate(const EmeaHullPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
