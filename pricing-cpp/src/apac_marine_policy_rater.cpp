// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarinePolicyRater::ApacMarinePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine policy");
    }
}

double ApacMarinePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarinePolicyRater::baseRate(const ApacMarinePolicyInput& in) const {
    const double rate = lookup("APAC_MARINE_POLICY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacMarinePolicyRater::validate(const ApacMarinePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacMarinePolicyRater::rateCommissionByAge(const ApacMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_POLICY.COMMISSIONBYAGE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarinePolicyRater::rateExcess(const ApacMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_POLICY.EXCESS", 1.25);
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

double ApacMarinePolicyRater::rateLevy(const ApacMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_POLICY.LEVY", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarinePolicyRater::rateLevyByClass(const ApacMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_POLICY.LEVYBYCLASS", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarinePolicyRater::rateReserve(const ApacMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_POLICY.RESERVE", 1.10);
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

double ApacMarinePolicyRater::rateLevyForTerm(const ApacMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_POLICY.LEVYFORTERM", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarinePolicyRater::rateCommissionForTerm(const ApacMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_POLICY.COMMISSIONFORTERM", 1.25);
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

double ApacMarinePolicyRater::rateBrokerageForTerm(const ApacMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_POLICY.BROKERAGEFORTERM", 0.95);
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

double ApacMarinePolicyRater::rateDiscountByAge(const ApacMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_POLICY.DISCOUNTBYAGE", 1.25);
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

}  // namespace qnm::pricing
