// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetPolicyRater::NordicFleetPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet policy");
    }
}

double NordicFleetPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetPolicyRater::baseRate(const NordicFleetPolicyInput& in) const {
    const double rate = lookup("NORDIC_FLEET_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicFleetPolicyRater::validate(const NordicFleetPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double NordicFleetPolicyRater::rateSurchargeForTerm(const NordicFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_POLICY.SURCHARGEFORTERM", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetPolicyRater::rateReserveForTerm(const NordicFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_POLICY.RESERVEFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetPolicyRater::rateExcessForPeril(const NordicFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_POLICY.EXCESSFORPERIL", 0.85);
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

double NordicFleetPolicyRater::rateSurchargeByRoute(const NordicFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_POLICY.SURCHARGEBYROUTE", 1.10);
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

double NordicFleetPolicyRater::rateLoading(const NordicFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_POLICY.LOADING", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetPolicyRater::rateDiscountForPeril(const NordicFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_POLICY.DISCOUNTFORPERIL", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetPolicyRater::rateSurchargeByAge(const NordicFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_POLICY.SURCHARGEBYAGE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetPolicyRater::rateDiscountForTerm(const NordicFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_POLICY.DISCOUNTFORTERM", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetPolicyRater::rateLevyForPeril(const NordicFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_POLICY.LEVYFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetPolicyRater::rateSurchargeForPeril(const NordicFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_POLICY.SURCHARGEFORPERIL", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
