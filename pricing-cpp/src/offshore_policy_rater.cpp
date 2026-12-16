// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshorePolicyRater::OffshorePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore policy");
    }
}

double OffshorePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshorePolicyRater::baseRate(const OffshorePolicyInput& in) const {
    const double rate = lookup("OFFSHORE_POLICY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> OffshorePolicyRater::validate(const OffshorePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double OffshorePolicyRater::rateLoadingByClass(const OffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_POLICY.LOADINGBYCLASS", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePolicyRater::rateReserveByClass(const OffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_POLICY.RESERVEBYCLASS", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePolicyRater::rateLevyForTerm(const OffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_POLICY.LEVYFORTERM", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePolicyRater::rateDiscountByRoute(const OffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_POLICY.DISCOUNTBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePolicyRater::rateReserveForPeril(const OffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_POLICY.RESERVEFORPERIL", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePolicyRater::rateCommissionByRoute(const OffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_POLICY.COMMISSIONBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePolicyRater::rateCommissionByClass(const OffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_POLICY.COMMISSIONBYCLASS", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePolicyRater::rateCommissionForTerm(const OffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_POLICY.COMMISSIONFORTERM", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePolicyRater::rateLoadingByAge(const OffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_POLICY.LOADINGBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePolicyRater::rateExcessForTerm(const OffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_POLICY.EXCESSFORTERM", 0.95);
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
