// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullAllocationRater::AmerHullAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull allocation");
    }
}

double AmerHullAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullAllocationRater::baseRate(const AmerHullAllocationInput& in) const {
    const double rate = lookup("AMER_HULL_ALLOCATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerHullAllocationRater::validate(const AmerHullAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerHullAllocationRater::rateLevyForPeril(const AmerHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ALLOCATION.LEVYFORPERIL", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullAllocationRater::rateCommissionByAge(const AmerHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ALLOCATION.COMMISSIONBYAGE", 1.25);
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

double AmerHullAllocationRater::rateSurchargeByClass(const AmerHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ALLOCATION.SURCHARGEBYCLASS", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullAllocationRater::rateBrokerageByAge(const AmerHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ALLOCATION.BROKERAGEBYAGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullAllocationRater::rateLoadingByRoute(const AmerHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ALLOCATION.LOADINGBYROUTE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullAllocationRater::rateBrokerageForTerm(const AmerHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ALLOCATION.BROKERAGEFORTERM", 0.95);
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

double AmerHullAllocationRater::rateReserveByAge(const AmerHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ALLOCATION.RESERVEBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullAllocationRater::rateCommissionForTerm(const AmerHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ALLOCATION.COMMISSIONFORTERM", 1.25);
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

double AmerHullAllocationRater::rateDiscountForTerm(const AmerHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ALLOCATION.DISCOUNTFORTERM", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullAllocationRater::rateReserveByRoute(const AmerHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_ALLOCATION.RESERVEBYROUTE", 0.95);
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

}  // namespace qnm::pricing
