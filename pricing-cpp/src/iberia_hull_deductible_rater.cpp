// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullDeductibleRater::IberiaHullDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull deductible");
    }
}

double IberiaHullDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullDeductibleRater::baseRate(const IberiaHullDeductibleInput& in) const {
    const double rate = lookup("IBERIA_HULL_DEDUCTIBLE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaHullDeductibleRater::validate(const IberiaHullDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaHullDeductibleRater::rateReserve(const IberiaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_DEDUCTIBLE.RESERVE", 0.95);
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

double IberiaHullDeductibleRater::rateDiscountByRoute(const IberiaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_DEDUCTIBLE.DISCOUNTBYROUTE", 1.25);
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

double IberiaHullDeductibleRater::rateCommission(const IberiaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_DEDUCTIBLE.COMMISSION", 1.10);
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

double IberiaHullDeductibleRater::rateReserveByAge(const IberiaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_DEDUCTIBLE.RESERVEBYAGE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullDeductibleRater::rateDiscount(const IberiaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_DEDUCTIBLE.DISCOUNT", 1.00);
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

double IberiaHullDeductibleRater::rateBrokerage(const IberiaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_DEDUCTIBLE.BROKERAGE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullDeductibleRater::rateLevy(const IberiaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_DEDUCTIBLE.LEVY", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullDeductibleRater::rateReserveByClass(const IberiaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_DEDUCTIBLE.RESERVEBYCLASS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullDeductibleRater::rateLoadingForTerm(const IberiaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_DEDUCTIBLE.LOADINGFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullDeductibleRater::rateDiscountByClass(const IberiaHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_DEDUCTIBLE.DISCOUNTBYCLASS", 1.10);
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
