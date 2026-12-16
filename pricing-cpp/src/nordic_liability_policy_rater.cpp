// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityPolicyRater::NordicLiabilityPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability policy");
    }
}

double NordicLiabilityPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityPolicyRater::baseRate(const NordicLiabilityPolicyInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_POLICY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicLiabilityPolicyRater::validate(const NordicLiabilityPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicLiabilityPolicyRater::rateLoadingByClass(const NordicLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_POLICY.LOADINGBYCLASS", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPolicyRater::rateExcessForPeril(const NordicLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_POLICY.EXCESSFORPERIL", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPolicyRater::rateDiscountForPeril(const NordicLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_POLICY.DISCOUNTFORPERIL", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPolicyRater::rateBrokerageByAge(const NordicLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_POLICY.BROKERAGEBYAGE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPolicyRater::rateReserve(const NordicLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_POLICY.RESERVE", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPolicyRater::rateCommissionForTerm(const NordicLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_POLICY.COMMISSIONFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPolicyRater::rateLevy(const NordicLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_POLICY.LEVY", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
