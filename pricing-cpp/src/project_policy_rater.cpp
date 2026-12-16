// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectPolicyRater::ProjectPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project policy");
    }
}

double ProjectPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectPolicyRater::baseRate(const ProjectPolicyInput& in) const {
    const double rate = lookup("PROJECT_POLICY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ProjectPolicyRater::validate(const ProjectPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ProjectPolicyRater::rateSurchargeByAge(const ProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_POLICY.SURCHARGEBYAGE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectPolicyRater::rateExcessByAge(const ProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_POLICY.EXCESSBYAGE", 1.00);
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

double ProjectPolicyRater::rateDiscountByClass(const ProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_POLICY.DISCOUNTBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectPolicyRater::rateExcessForPeril(const ProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_POLICY.EXCESSFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectPolicyRater::rateDiscountByAge(const ProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_POLICY.DISCOUNTBYAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectPolicyRater::rateCommission(const ProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_POLICY.COMMISSION", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectPolicyRater::rateLevyForTerm(const ProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_POLICY.LEVYFORTERM", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectPolicyRater::rateLevyForPeril(const ProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_POLICY.LEVYFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectPolicyRater::rateDiscountForPeril(const ProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_POLICY.DISCOUNTFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectPolicyRater::rateDiscount(const ProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_POLICY.DISCOUNT", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectPolicyRater::rateSurchargeByClass(const ProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_POLICY.SURCHARGEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
