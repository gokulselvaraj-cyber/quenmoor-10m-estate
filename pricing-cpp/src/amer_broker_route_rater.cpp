// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerRouteRater::AmerBrokerRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker route");
    }
}

double AmerBrokerRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerRouteRater::baseRate(const AmerBrokerRouteInput& in) const {
    const double rate = lookup("AMER_BROKER_ROUTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerBrokerRouteRater::validate(const AmerBrokerRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerBrokerRouteRater::rateLevyForPeril(const AmerBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ROUTE.LEVYFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerRouteRater::rateLevy(const AmerBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ROUTE.LEVY", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerRouteRater::rateReserve(const AmerBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ROUTE.RESERVE", 0.95);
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

double AmerBrokerRouteRater::rateBrokerageForPeril(const AmerBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ROUTE.BROKERAGEFORPERIL", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerRouteRater::rateCommissionByAge(const AmerBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ROUTE.COMMISSIONBYAGE", 1.00);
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

double AmerBrokerRouteRater::rateDiscount(const AmerBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ROUTE.DISCOUNT", 1.00);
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
