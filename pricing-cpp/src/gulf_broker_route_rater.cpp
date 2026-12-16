// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerRouteRater::GulfBrokerRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker route");
    }
}

double GulfBrokerRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerRouteRater::baseRate(const GulfBrokerRouteInput& in) const {
    const double rate = lookup("GULF_BROKER_ROUTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfBrokerRouteRater::validate(const GulfBrokerRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double GulfBrokerRouteRater::rateBrokerage(const GulfBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ROUTE.BROKERAGE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerRouteRater::rateExcessByAge(const GulfBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ROUTE.EXCESSBYAGE", 1.25);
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

double GulfBrokerRouteRater::rateExcessForPeril(const GulfBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ROUTE.EXCESSFORPERIL", 0.95);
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

double GulfBrokerRouteRater::rateSurchargeByRoute(const GulfBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ROUTE.SURCHARGEBYROUTE", 1.10);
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

double GulfBrokerRouteRater::rateSurchargeForPeril(const GulfBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ROUTE.SURCHARGEFORPERIL", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerRouteRater::rateLoadingForTerm(const GulfBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ROUTE.LOADINGFORTERM", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerRouteRater::rateBrokerageForTerm(const GulfBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ROUTE.BROKERAGEFORTERM", 0.85);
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

double GulfBrokerRouteRater::rateDiscountForPeril(const GulfBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ROUTE.DISCOUNTFORPERIL", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
