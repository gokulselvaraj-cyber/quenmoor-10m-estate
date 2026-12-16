// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetAllocationRater::GulfFleetAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet allocation");
    }
}

double GulfFleetAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetAllocationRater::baseRate(const GulfFleetAllocationInput& in) const {
    const double rate = lookup("GULF_FLEET_ALLOCATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfFleetAllocationRater::validate(const GulfFleetAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfFleetAllocationRater::rateLevyForPeril(const GulfFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_ALLOCATION.LEVYFORPERIL", 1.10);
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

double GulfFleetAllocationRater::rateDiscount(const GulfFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_ALLOCATION.DISCOUNT", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetAllocationRater::rateBrokerageByClass(const GulfFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_ALLOCATION.BROKERAGEBYCLASS", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetAllocationRater::rateReserveByAge(const GulfFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_ALLOCATION.RESERVEBYAGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetAllocationRater::rateLevyByClass(const GulfFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_ALLOCATION.LEVYBYCLASS", 0.95);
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

double GulfFleetAllocationRater::rateLoadingByClass(const GulfFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_ALLOCATION.LOADINGBYCLASS", 0.95);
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

double GulfFleetAllocationRater::rateReserveByRoute(const GulfFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_ALLOCATION.RESERVEBYROUTE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetAllocationRater::rateLevy(const GulfFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_ALLOCATION.LEVY", 0.95);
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

double GulfFleetAllocationRater::rateDiscountForTerm(const GulfFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_ALLOCATION.DISCOUNTFORTERM", 1.25);
    if (in.rate_pct > 25000000) {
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
