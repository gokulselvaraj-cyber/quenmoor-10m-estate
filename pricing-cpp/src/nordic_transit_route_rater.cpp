// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitRouteRater::NordicTransitRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit route");
    }
}

double NordicTransitRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitRouteRater::baseRate(const NordicTransitRouteInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_ROUTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicTransitRouteRater::validate(const NordicTransitRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicTransitRouteRater::rateLoadingByClass(const NordicTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ROUTE.LOADINGBYCLASS", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitRouteRater::rateReserve(const NordicTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ROUTE.RESERVE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitRouteRater::rateLoading(const NordicTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ROUTE.LOADING", 0.95);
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

double NordicTransitRouteRater::rateDiscountForTerm(const NordicTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ROUTE.DISCOUNTFORTERM", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitRouteRater::rateSurchargeForPeril(const NordicTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ROUTE.SURCHARGEFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitRouteRater::rateCommissionByRoute(const NordicTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ROUTE.COMMISSIONBYROUTE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitRouteRater::rateLoadingByAge(const NordicTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ROUTE.LOADINGBYAGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitRouteRater::rateReserveByClass(const NordicTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ROUTE.RESERVEBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitRouteRater::rateCommissionByClass(const NordicTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ROUTE.COMMISSIONBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
