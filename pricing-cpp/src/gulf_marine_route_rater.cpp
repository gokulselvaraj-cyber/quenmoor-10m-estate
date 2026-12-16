// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineRouteRater::GulfMarineRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine route");
    }
}

double GulfMarineRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineRouteRater::baseRate(const GulfMarineRouteInput& in) const {
    const double rate = lookup("GULF_MARINE_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfMarineRouteRater::validate(const GulfMarineRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double GulfMarineRouteRater::rateCommissionForPeril(const GulfMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ROUTE.COMMISSIONFORPERIL", 1.00);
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

double GulfMarineRouteRater::rateLevyForPeril(const GulfMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ROUTE.LEVYFORPERIL", 1.10);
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

double GulfMarineRouteRater::rateCommissionByRoute(const GulfMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ROUTE.COMMISSIONBYROUTE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineRouteRater::rateExcessForTerm(const GulfMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ROUTE.EXCESSFORTERM", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineRouteRater::rateBrokerage(const GulfMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ROUTE.BROKERAGE", 1.25);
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

double GulfMarineRouteRater::rateLevyForTerm(const GulfMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ROUTE.LEVYFORTERM", 1.00);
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

double GulfMarineRouteRater::rateLevyByAge(const GulfMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ROUTE.LEVYBYAGE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineRouteRater::rateCommissionByClass(const GulfMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ROUTE.COMMISSIONBYCLASS", 0.85);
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

double GulfMarineRouteRater::rateLevy(const GulfMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ROUTE.LEVY", 1.00);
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

double GulfMarineRouteRater::rateBrokerageByAge(const GulfMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ROUTE.BROKERAGEBYAGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineRouteRater::rateLevyByRoute(const GulfMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ROUTE.LEVYBYROUTE", 1.00);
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

}  // namespace qnm::pricing
