// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetPolicyRater::FleetPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet policy");
    }
}

double FleetPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetPolicyRater::baseRate(const FleetPolicyInput& in) const {
    const double rate = lookup("FLEET_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> FleetPolicyRater::validate(const FleetPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double FleetPolicyRater::rateLevyByClass(const FleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_POLICY.LEVYBYCLASS", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetPolicyRater::rateLevyByRoute(const FleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_POLICY.LEVYBYROUTE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetPolicyRater::rateLoadingByAge(const FleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_POLICY.LOADINGBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetPolicyRater::rateDiscountForTerm(const FleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_POLICY.DISCOUNTFORTERM", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetPolicyRater::rateReserveForTerm(const FleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_POLICY.RESERVEFORTERM", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetPolicyRater::rateLoadingForTerm(const FleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_POLICY.LOADINGFORTERM", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetPolicyRater::rateReserveByAge(const FleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_POLICY.RESERVEBYAGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
