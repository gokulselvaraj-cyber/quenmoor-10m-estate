// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoRouteRater::GulfCargoRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo route");
    }
}

double GulfCargoRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoRouteRater::baseRate(const GulfCargoRouteInput& in) const {
    const double rate = lookup("GULF_CARGO_ROUTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfCargoRouteRater::validate(const GulfCargoRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double GulfCargoRouteRater::rateDiscountByAge(const GulfCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ROUTE.DISCOUNTBYAGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoRouteRater::rateBrokerageByRoute(const GulfCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ROUTE.BROKERAGEBYROUTE", 1.00);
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

double GulfCargoRouteRater::rateBrokerageByAge(const GulfCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ROUTE.BROKERAGEBYAGE", 1.00);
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

double GulfCargoRouteRater::rateLoadingByAge(const GulfCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ROUTE.LOADINGBYAGE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoRouteRater::rateLoadingForPeril(const GulfCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ROUTE.LOADINGFORPERIL", 0.85);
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

double GulfCargoRouteRater::rateCommission(const GulfCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ROUTE.COMMISSION", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoRouteRater::rateBrokerageByClass(const GulfCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ROUTE.BROKERAGEBYCLASS", 1.00);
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

double GulfCargoRouteRater::rateReserveByClass(const GulfCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_ROUTE.RESERVEBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
