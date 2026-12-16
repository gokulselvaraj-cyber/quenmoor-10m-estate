// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullVoyageRater::AmerHullVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull voyage");
    }
}

double AmerHullVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullVoyageRater::baseRate(const AmerHullVoyageInput& in) const {
    const double rate = lookup("AMER_HULL_VOYAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerHullVoyageRater::validate(const AmerHullVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double AmerHullVoyageRater::rateLevyByAge(const AmerHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_VOYAGE.LEVYBYAGE", 1.00);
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

double AmerHullVoyageRater::rateDiscountByRoute(const AmerHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_VOYAGE.DISCOUNTBYROUTE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullVoyageRater::rateReserveByRoute(const AmerHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_VOYAGE.RESERVEBYROUTE", 0.95);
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

double AmerHullVoyageRater::rateReserveForPeril(const AmerHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_VOYAGE.RESERVEFORPERIL", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullVoyageRater::rateDiscountByClass(const AmerHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_VOYAGE.DISCOUNTBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullVoyageRater::rateBrokerageForPeril(const AmerHullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_VOYAGE.BROKERAGEFORPERIL", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
