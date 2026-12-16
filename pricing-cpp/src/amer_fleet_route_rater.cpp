// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetRouteRater::AmerFleetRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet route");
    }
}

double AmerFleetRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetRouteRater::baseRate(const AmerFleetRouteInput& in) const {
    const double rate = lookup("AMER_FLEET_ROUTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerFleetRouteRater::validate(const AmerFleetRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerFleetRouteRater::rateLoadingByAge(const AmerFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ROUTE.LOADINGBYAGE", 1.10);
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

double AmerFleetRouteRater::rateCommissionForTerm(const AmerFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ROUTE.COMMISSIONFORTERM", 0.95);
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

double AmerFleetRouteRater::rateLoadingForTerm(const AmerFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ROUTE.LOADINGFORTERM", 1.25);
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

double AmerFleetRouteRater::rateCommissionByAge(const AmerFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ROUTE.COMMISSIONBYAGE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetRouteRater::rateExcessByRoute(const AmerFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ROUTE.EXCESSBYROUTE", 1.00);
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

double AmerFleetRouteRater::rateReserveForTerm(const AmerFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ROUTE.RESERVEFORTERM", 1.00);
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

double AmerFleetRouteRater::rateDiscountForTerm(const AmerFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ROUTE.DISCOUNTFORTERM", 1.10);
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

double AmerFleetRouteRater::rateLoadingByRoute(const AmerFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ROUTE.LOADINGBYROUTE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetRouteRater::rateLoading(const AmerFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ROUTE.LOADING", 1.00);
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

double AmerFleetRouteRater::rateSurchargeByClass(const AmerFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ROUTE.SURCHARGEBYCLASS", 0.95);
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

}  // namespace qnm::pricing
