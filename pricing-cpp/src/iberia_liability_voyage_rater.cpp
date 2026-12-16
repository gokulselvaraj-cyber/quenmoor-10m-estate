// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityVoyageRater::IberiaLiabilityVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability voyage");
    }
}

double IberiaLiabilityVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityVoyageRater::baseRate(const IberiaLiabilityVoyageInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_VOYAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaLiabilityVoyageRater::validate(const IberiaLiabilityVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double IberiaLiabilityVoyageRater::rateDiscountByRoute(const IberiaLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VOYAGE.DISCOUNTBYROUTE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityVoyageRater::rateDiscountByClass(const IberiaLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VOYAGE.DISCOUNTBYCLASS", 1.10);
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

double IberiaLiabilityVoyageRater::rateDiscountForTerm(const IberiaLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VOYAGE.DISCOUNTFORTERM", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityVoyageRater::rateDiscountByAge(const IberiaLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VOYAGE.DISCOUNTBYAGE", 0.95);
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

double IberiaLiabilityVoyageRater::rateSurchargeByClass(const IberiaLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VOYAGE.SURCHARGEBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000) {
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
