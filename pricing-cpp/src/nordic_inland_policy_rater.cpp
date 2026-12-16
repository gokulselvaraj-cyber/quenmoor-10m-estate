// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandPolicyRater::NordicInlandPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland policy");
    }
}

double NordicInlandPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandPolicyRater::baseRate(const NordicInlandPolicyInput& in) const {
    const double rate = lookup("NORDIC_INLAND_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicInlandPolicyRater::validate(const NordicInlandPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicInlandPolicyRater::rateBrokerageForTerm(const NordicInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_POLICY.BROKERAGEFORTERM", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPolicyRater::rateLoadingForPeril(const NordicInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_POLICY.LOADINGFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPolicyRater::rateSurchargeByClass(const NordicInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_POLICY.SURCHARGEBYCLASS", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPolicyRater::rateBrokerageForPeril(const NordicInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_POLICY.BROKERAGEFORPERIL", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPolicyRater::rateCommissionByRoute(const NordicInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_POLICY.COMMISSIONBYROUTE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPolicyRater::rateDiscountByAge(const NordicInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_POLICY.DISCOUNTBYAGE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPolicyRater::rateCommissionByAge(const NordicInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_POLICY.COMMISSIONBYAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPolicyRater::rateDiscountForTerm(const NordicInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_POLICY.DISCOUNTFORTERM", 1.00);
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

}  // namespace qnm::pricing
