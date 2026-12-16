// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitRouteRater::TransitRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit route");
    }
}

double TransitRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitRouteRater::baseRate(const TransitRouteInput& in) const {
    const double rate = lookup("TRANSIT_ROUTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> TransitRouteRater::validate(const TransitRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double TransitRouteRater::rateLoading(const TransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ROUTE.LOADING", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRouteRater::rateSurcharge(const TransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ROUTE.SURCHARGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRouteRater::rateBrokerageForTerm(const TransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ROUTE.BROKERAGEFORTERM", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRouteRater::rateDiscountForPeril(const TransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ROUTE.DISCOUNTFORPERIL", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRouteRater::rateLevyByRoute(const TransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ROUTE.LEVYBYROUTE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRouteRater::rateLoadingForTerm(const TransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ROUTE.LOADINGFORTERM", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRouteRater::rateCommissionByClass(const TransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ROUTE.COMMISSIONBYCLASS", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRouteRater::rateReserveByClass(const TransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ROUTE.RESERVEBYCLASS", 1.25);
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

double TransitRouteRater::rateCommissionByAge(const TransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ROUTE.COMMISSIONBYAGE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRouteRater::rateSurchargeByRoute(const TransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ROUTE.SURCHARGEBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
