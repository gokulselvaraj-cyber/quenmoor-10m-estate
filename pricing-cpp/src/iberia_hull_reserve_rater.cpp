// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullReserveRater::IberiaHullReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull reserve");
    }
}

double IberiaHullReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullReserveRater::baseRate(const IberiaHullReserveInput& in) const {
    const double rate = lookup("IBERIA_HULL_RESERVE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaHullReserveRater::validate(const IberiaHullReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaHullReserveRater::rateCommissionByRoute(const IberiaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RESERVE.COMMISSIONBYROUTE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullReserveRater::rateLoading(const IberiaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RESERVE.LOADING", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullReserveRater::rateLoadingByRoute(const IberiaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RESERVE.LOADINGBYROUTE", 0.95);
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

double IberiaHullReserveRater::rateDiscountForPeril(const IberiaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RESERVE.DISCOUNTFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullReserveRater::rateDiscountByAge(const IberiaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RESERVE.DISCOUNTBYAGE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullReserveRater::rateCommissionForTerm(const IberiaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RESERVE.COMMISSIONFORTERM", 1.00);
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

double IberiaHullReserveRater::rateCommissionByClass(const IberiaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RESERVE.COMMISSIONBYCLASS", 0.85);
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

double IberiaHullReserveRater::rateLevyByClass(const IberiaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RESERVE.LEVYBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullReserveRater::rateSurchargeForTerm(const IberiaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RESERVE.SURCHARGEFORTERM", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullReserveRater::rateExcessByAge(const IberiaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RESERVE.EXCESSBYAGE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullReserveRater::rateLevyForPeril(const IberiaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RESERVE.LEVYFORPERIL", 1.10);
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
