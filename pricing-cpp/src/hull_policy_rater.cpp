// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullPolicyRater::HullPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull policy");
    }
}

double HullPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullPolicyRater::baseRate(const HullPolicyInput& in) const {
    const double rate = lookup("HULL_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> HullPolicyRater::validate(const HullPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double HullPolicyRater::rateReserve(const HullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_POLICY.RESERVE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPolicyRater::rateLevyForPeril(const HullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_POLICY.LEVYFORPERIL", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPolicyRater::rateLoadingForPeril(const HullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_POLICY.LOADINGFORPERIL", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPolicyRater::rateExcessByClass(const HullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_POLICY.EXCESSBYCLASS", 1.10);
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

double HullPolicyRater::rateCommissionByClass(const HullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_POLICY.COMMISSIONBYCLASS", 0.85);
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

}  // namespace qnm::pricing
