// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoPolicyRater::GulfCargoPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo policy");
    }
}

double GulfCargoPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoPolicyRater::baseRate(const GulfCargoPolicyInput& in) const {
    const double rate = lookup("GULF_CARGO_POLICY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfCargoPolicyRater::validate(const GulfCargoPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double GulfCargoPolicyRater::rateLevyByRoute(const GulfCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_POLICY.LEVYBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoPolicyRater::rateExcessForPeril(const GulfCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_POLICY.EXCESSFORPERIL", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoPolicyRater::rateReserveForPeril(const GulfCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_POLICY.RESERVEFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoPolicyRater::rateBrokerageByAge(const GulfCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_POLICY.BROKERAGEBYAGE", 1.10);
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

double GulfCargoPolicyRater::rateSurcharge(const GulfCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_POLICY.SURCHARGE", 1.10);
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

double GulfCargoPolicyRater::rateLoadingByAge(const GulfCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_POLICY.LOADINGBYAGE", 1.00);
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

double GulfCargoPolicyRater::rateCommissionByAge(const GulfCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_POLICY.COMMISSIONBYAGE", 1.25);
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

double GulfCargoPolicyRater::rateCommissionByRoute(const GulfCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_POLICY.COMMISSIONBYROUTE", 0.85);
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

double GulfCargoPolicyRater::rateDiscountForTerm(const GulfCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_POLICY.DISCOUNTFORTERM", 0.95);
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

double GulfCargoPolicyRater::rateSurchargeByClass(const GulfCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_POLICY.SURCHARGEBYCLASS", 0.85);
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

double GulfCargoPolicyRater::rateBrokerage(const GulfCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_POLICY.BROKERAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoPolicyRater::rateReserveByRoute(const GulfCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_POLICY.RESERVEBYROUTE", 1.25);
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

}  // namespace qnm::pricing
