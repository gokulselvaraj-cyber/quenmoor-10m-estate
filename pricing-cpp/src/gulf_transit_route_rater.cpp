// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitRouteRater::GulfTransitRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit route");
    }
}

double GulfTransitRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitRouteRater::baseRate(const GulfTransitRouteInput& in) const {
    const double rate = lookup("GULF_TRANSIT_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfTransitRouteRater::validate(const GulfTransitRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double GulfTransitRouteRater::rateExcessByAge(const GulfTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ROUTE.EXCESSBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitRouteRater::rateLoading(const GulfTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ROUTE.LOADING", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitRouteRater::rateBrokerageByClass(const GulfTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ROUTE.BROKERAGEBYCLASS", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitRouteRater::rateDiscount(const GulfTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ROUTE.DISCOUNT", 1.25);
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

double GulfTransitRouteRater::rateExcessForTerm(const GulfTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ROUTE.EXCESSFORTERM", 1.25);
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

double GulfTransitRouteRater::rateBrokerageByRoute(const GulfTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ROUTE.BROKERAGEBYROUTE", 0.85);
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

double GulfTransitRouteRater::rateSurchargeByClass(const GulfTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ROUTE.SURCHARGEBYCLASS", 0.85);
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

double GulfTransitRouteRater::rateSurchargeForTerm(const GulfTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ROUTE.SURCHARGEFORTERM", 0.95);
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

double GulfTransitRouteRater::rateReserveByAge(const GulfTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ROUTE.RESERVEBYAGE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitRouteRater::rateReserveForPeril(const GulfTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ROUTE.RESERVEFORPERIL", 1.25);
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
