// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoPolicyRater::EmeaCargoPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo policy");
    }
}

double EmeaCargoPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoPolicyRater::baseRate(const EmeaCargoPolicyInput& in) const {
    const double rate = lookup("EMEA_CARGO_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaCargoPolicyRater::validate(const EmeaCargoPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaCargoPolicyRater::rateSurchargeByAge(const EmeaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_POLICY.SURCHARGEBYAGE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoPolicyRater::rateCommissionByRoute(const EmeaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_POLICY.COMMISSIONBYROUTE", 0.95);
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

double EmeaCargoPolicyRater::rateExcess(const EmeaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_POLICY.EXCESS", 1.25);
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

double EmeaCargoPolicyRater::rateDiscountForTerm(const EmeaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_POLICY.DISCOUNTFORTERM", 0.95);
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

double EmeaCargoPolicyRater::rateReserveByRoute(const EmeaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_POLICY.RESERVEBYROUTE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoPolicyRater::rateBrokerageByClass(const EmeaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_POLICY.BROKERAGEBYCLASS", 1.00);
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

double EmeaCargoPolicyRater::rateSurchargeForTerm(const EmeaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_POLICY.SURCHARGEFORTERM", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoPolicyRater::rateSurchargeByClass(const EmeaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_POLICY.SURCHARGEBYCLASS", 0.95);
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

double EmeaCargoPolicyRater::rateReserveByAge(const EmeaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_POLICY.RESERVEBYAGE", 1.25);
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

}  // namespace qnm::pricing
