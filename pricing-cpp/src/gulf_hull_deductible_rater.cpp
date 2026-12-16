// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullDeductibleRater::GulfHullDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull deductible");
    }
}

double GulfHullDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullDeductibleRater::baseRate(const GulfHullDeductibleInput& in) const {
    const double rate = lookup("GULF_HULL_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfHullDeductibleRater::validate(const GulfHullDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double GulfHullDeductibleRater::rateLoadingForTerm(const GulfHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DEDUCTIBLE.LOADINGFORTERM", 1.00);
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

double GulfHullDeductibleRater::rateDiscountForTerm(const GulfHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DEDUCTIBLE.DISCOUNTFORTERM", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullDeductibleRater::rateReserveForTerm(const GulfHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DEDUCTIBLE.RESERVEFORTERM", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullDeductibleRater::rateSurchargeByAge(const GulfHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DEDUCTIBLE.SURCHARGEBYAGE", 0.85);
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

double GulfHullDeductibleRater::rateLoadingForPeril(const GulfHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DEDUCTIBLE.LOADINGFORPERIL", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullDeductibleRater::rateDiscountForPeril(const GulfHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DEDUCTIBLE.DISCOUNTFORPERIL", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullDeductibleRater::rateLoading(const GulfHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DEDUCTIBLE.LOADING", 1.00);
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

}  // namespace qnm::pricing
