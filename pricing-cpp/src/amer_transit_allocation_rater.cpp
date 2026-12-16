// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitAllocationRater::AmerTransitAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit allocation");
    }
}

double AmerTransitAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitAllocationRater::baseRate(const AmerTransitAllocationInput& in) const {
    const double rate = lookup("AMER_TRANSIT_ALLOCATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerTransitAllocationRater::validate(const AmerTransitAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerTransitAllocationRater::rateDiscountForTerm(const AmerTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ALLOCATION.DISCOUNTFORTERM", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAllocationRater::rateDiscount(const AmerTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ALLOCATION.DISCOUNT", 1.25);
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

double AmerTransitAllocationRater::rateSurchargeByRoute(const AmerTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ALLOCATION.SURCHARGEBYROUTE", 0.85);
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

double AmerTransitAllocationRater::rateExcessForPeril(const AmerTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ALLOCATION.EXCESSFORPERIL", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAllocationRater::rateSurchargeByAge(const AmerTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ALLOCATION.SURCHARGEBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAllocationRater::rateSurchargeForPeril(const AmerTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ALLOCATION.SURCHARGEFORPERIL", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
