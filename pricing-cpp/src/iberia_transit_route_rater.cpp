// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitRouteRater::IberiaTransitRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit route");
    }
}

double IberiaTransitRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitRouteRater::baseRate(const IberiaTransitRouteInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaTransitRouteRater::validate(const IberiaTransitRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double IberiaTransitRouteRater::rateReserveForTerm(const IberiaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ROUTE.RESERVEFORTERM", 1.10);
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

double IberiaTransitRouteRater::rateCommissionByClass(const IberiaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ROUTE.COMMISSIONBYCLASS", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitRouteRater::rateSurcharge(const IberiaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ROUTE.SURCHARGE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitRouteRater::rateLoadingByClass(const IberiaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ROUTE.LOADINGBYCLASS", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitRouteRater::rateExcessForTerm(const IberiaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ROUTE.EXCESSFORTERM", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitRouteRater::rateExcessForPeril(const IberiaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ROUTE.EXCESSFORPERIL", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitRouteRater::rateCommissionForTerm(const IberiaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ROUTE.COMMISSIONFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitRouteRater::rateLevyByRoute(const IberiaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ROUTE.LEVYBYROUTE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitRouteRater::rateReserve(const IberiaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ROUTE.RESERVE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitRouteRater::rateLevyForPeril(const IberiaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ROUTE.LEVYFORPERIL", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitRouteRater::rateBrokerageForPeril(const IberiaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ROUTE.BROKERAGEFORPERIL", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
