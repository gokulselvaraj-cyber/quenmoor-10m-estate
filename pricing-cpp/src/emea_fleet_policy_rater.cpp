// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetPolicyRater::EmeaFleetPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet policy");
    }
}

double EmeaFleetPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetPolicyRater::baseRate(const EmeaFleetPolicyInput& in) const {
    const double rate = lookup("EMEA_FLEET_POLICY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaFleetPolicyRater::validate(const EmeaFleetPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaFleetPolicyRater::rateLevyForPeril(const EmeaFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_POLICY.LEVYFORPERIL", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPolicyRater::rateExcessForPeril(const EmeaFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_POLICY.EXCESSFORPERIL", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPolicyRater::rateSurchargeForPeril(const EmeaFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_POLICY.SURCHARGEFORPERIL", 0.95);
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

double EmeaFleetPolicyRater::rateCommission(const EmeaFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_POLICY.COMMISSION", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPolicyRater::rateBrokerageForTerm(const EmeaFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_POLICY.BROKERAGEFORTERM", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPolicyRater::rateExcessByRoute(const EmeaFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_POLICY.EXCESSBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPolicyRater::rateDiscountByClass(const EmeaFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_POLICY.DISCOUNTBYCLASS", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPolicyRater::rateCommissionForTerm(const EmeaFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_POLICY.COMMISSIONFORTERM", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPolicyRater::rateLoadingByRoute(const EmeaFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_POLICY.LOADINGBYROUTE", 1.25);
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

double EmeaFleetPolicyRater::rateLoadingByAge(const EmeaFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_POLICY.LOADINGBYAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPolicyRater::rateCommissionByAge(const EmeaFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_POLICY.COMMISSIONBYAGE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPolicyRater::rateLevyForTerm(const EmeaFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_POLICY.LEVYFORTERM", 1.00);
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

double EmeaFleetPolicyRater::rateSurchargeByClass(const EmeaFleetPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_POLICY.SURCHARGEBYCLASS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
