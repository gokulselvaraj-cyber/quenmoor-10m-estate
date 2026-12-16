// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullRouteRater::EmeaHullRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull route");
    }
}

double EmeaHullRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullRouteRater::baseRate(const EmeaHullRouteInput& in) const {
    const double rate = lookup("EMEA_HULL_ROUTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaHullRouteRater::validate(const EmeaHullRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaHullRouteRater::rateCommissionForPeril(const EmeaHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ROUTE.COMMISSIONFORPERIL", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRouteRater::rateReserveForTerm(const EmeaHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ROUTE.RESERVEFORTERM", 1.25);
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

double EmeaHullRouteRater::rateExcess(const EmeaHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ROUTE.EXCESS", 1.25);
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

double EmeaHullRouteRater::rateLevyByClass(const EmeaHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ROUTE.LEVYBYCLASS", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRouteRater::rateCommission(const EmeaHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ROUTE.COMMISSION", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRouteRater::rateLoadingByClass(const EmeaHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ROUTE.LOADINGBYCLASS", 1.10);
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

double EmeaHullRouteRater::rateLoadingByAge(const EmeaHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ROUTE.LOADINGBYAGE", 1.00);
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

double EmeaHullRouteRater::rateReserve(const EmeaHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ROUTE.RESERVE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRouteRater::rateDiscountByAge(const EmeaHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ROUTE.DISCOUNTBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRouteRater::rateExcessByAge(const EmeaHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ROUTE.EXCESSBYAGE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRouteRater::rateSurchargeByAge(const EmeaHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ROUTE.SURCHARGEBYAGE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
