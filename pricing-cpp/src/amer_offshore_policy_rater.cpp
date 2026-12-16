// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshorePolicyRater::AmerOffshorePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore policy");
    }
}

double AmerOffshorePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshorePolicyRater::baseRate(const AmerOffshorePolicyInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerOffshorePolicyRater::validate(const AmerOffshorePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerOffshorePolicyRater::rateDiscountByClass(const AmerOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_POLICY.DISCOUNTBYCLASS", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePolicyRater::rateLevyByAge(const AmerOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_POLICY.LEVYBYAGE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePolicyRater::rateLevyForTerm(const AmerOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_POLICY.LEVYFORTERM", 1.00);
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

double AmerOffshorePolicyRater::rateExcessForPeril(const AmerOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_POLICY.EXCESSFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePolicyRater::rateReserveByAge(const AmerOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_POLICY.RESERVEBYAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePolicyRater::rateLevyForPeril(const AmerOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_POLICY.LEVYFORPERIL", 1.10);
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

double AmerOffshorePolicyRater::rateReserve(const AmerOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_POLICY.RESERVE", 0.85);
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

double AmerOffshorePolicyRater::rateDiscount(const AmerOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_POLICY.DISCOUNT", 0.95);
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

double AmerOffshorePolicyRater::rateReserveByRoute(const AmerOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_POLICY.RESERVEBYROUTE", 0.95);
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

double AmerOffshorePolicyRater::rateExcessByRoute(const AmerOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_POLICY.EXCESSBYROUTE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePolicyRater::rateBrokerageByClass(const AmerOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_POLICY.BROKERAGEBYCLASS", 1.25);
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

double AmerOffshorePolicyRater::rateReserveForTerm(const AmerOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_POLICY.RESERVEFORTERM", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePolicyRater::rateSurchargeByClass(const AmerOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_POLICY.SURCHARGEBYCLASS", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
