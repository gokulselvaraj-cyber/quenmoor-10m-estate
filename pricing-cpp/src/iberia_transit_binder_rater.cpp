// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitBinderRater::IberiaTransitBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit binder");
    }
}

double IberiaTransitBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitBinderRater::baseRate(const IberiaTransitBinderInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaTransitBinderRater::validate(const IberiaTransitBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaTransitBinderRater::rateSurchargeByClass(const IberiaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_BINDER.SURCHARGEBYCLASS", 1.25);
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

double IberiaTransitBinderRater::rateDiscountByClass(const IberiaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_BINDER.DISCOUNTBYCLASS", 1.25);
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

double IberiaTransitBinderRater::rateLevyByAge(const IberiaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_BINDER.LEVYBYAGE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitBinderRater::rateDiscountForTerm(const IberiaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_BINDER.DISCOUNTFORTERM", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitBinderRater::rateLevyForPeril(const IberiaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_BINDER.LEVYFORPERIL", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitBinderRater::rateSurchargeByAge(const IberiaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_BINDER.SURCHARGEBYAGE", 1.10);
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

double IberiaTransitBinderRater::rateExcessForTerm(const IberiaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_BINDER.EXCESSFORTERM", 1.00);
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

double IberiaTransitBinderRater::rateLoadingByRoute(const IberiaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_BINDER.LOADINGBYROUTE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
