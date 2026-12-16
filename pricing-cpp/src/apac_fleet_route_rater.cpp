// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetRouteRater::ApacFleetRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet route");
    }
}

double ApacFleetRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetRouteRater::baseRate(const ApacFleetRouteInput& in) const {
    const double rate = lookup("APAC_FLEET_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacFleetRouteRater::validate(const ApacFleetRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ApacFleetRouteRater::rateDiscountByClass(const ApacFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ROUTE.DISCOUNTBYCLASS", 1.10);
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

double ApacFleetRouteRater::rateLoading(const ApacFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ROUTE.LOADING", 0.85);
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

double ApacFleetRouteRater::rateReserveForTerm(const ApacFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ROUTE.RESERVEFORTERM", 0.95);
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

double ApacFleetRouteRater::rateReserveByRoute(const ApacFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ROUTE.RESERVEBYROUTE", 1.00);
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

double ApacFleetRouteRater::rateCommission(const ApacFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ROUTE.COMMISSION", 0.85);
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
