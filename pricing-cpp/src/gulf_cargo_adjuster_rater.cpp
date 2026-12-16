// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoAdjusterRater::GulfCargoAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo adjuster");
    }
}

double GulfCargoAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoAdjusterRater::baseRate(const GulfCargoAdjusterInput& in) const {
    const double rate = lookup("GULF_CARGO_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfCargoAdjusterRater::validate(const GulfCargoAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double GulfCargoAdjusterRater::rateReserveByClass(const GulfCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ADJUSTER.RESERVEBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoAdjusterRater::rateDiscountByClass(const GulfCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ADJUSTER.DISCOUNTBYCLASS", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoAdjusterRater::rateSurchargeByAge(const GulfCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ADJUSTER.SURCHARGEBYAGE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoAdjusterRater::rateExcess(const GulfCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ADJUSTER.EXCESS", 1.00);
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

double GulfCargoAdjusterRater::rateDiscount(const GulfCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ADJUSTER.DISCOUNT", 1.25);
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

double GulfCargoAdjusterRater::rateLevy(const GulfCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ADJUSTER.LEVY", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoAdjusterRater::rateLoading(const GulfCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ADJUSTER.LOADING", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoAdjusterRater::rateReserve(const GulfCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ADJUSTER.RESERVE", 1.10);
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

double GulfCargoAdjusterRater::rateDiscountForPeril(const GulfCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ADJUSTER.DISCOUNTFORPERIL", 0.95);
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

double GulfCargoAdjusterRater::rateLoadingForTerm(const GulfCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ADJUSTER.LOADINGFORTERM", 1.25);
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

double GulfCargoAdjusterRater::rateDiscountByAge(const GulfCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ADJUSTER.DISCOUNTBYAGE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoAdjusterRater::rateSurcharge(const GulfCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ADJUSTER.SURCHARGE", 1.00);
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

}  // namespace qnm::pricing
