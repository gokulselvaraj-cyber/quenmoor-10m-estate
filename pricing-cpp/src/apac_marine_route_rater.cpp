// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineRouteRater::ApacMarineRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine route");
    }
}

double ApacMarineRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineRouteRater::baseRate(const ApacMarineRouteInput& in) const {
    const double rate = lookup("APAC_MARINE_ROUTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacMarineRouteRater::validate(const ApacMarineRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacMarineRouteRater::rateLevyForPeril(const ApacMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ROUTE.LEVYFORPERIL", 1.10);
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

double ApacMarineRouteRater::rateSurchargeForTerm(const ApacMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ROUTE.SURCHARGEFORTERM", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineRouteRater::rateCommissionByClass(const ApacMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ROUTE.COMMISSIONBYCLASS", 1.00);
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

double ApacMarineRouteRater::rateCommissionForPeril(const ApacMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ROUTE.COMMISSIONFORPERIL", 0.95);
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

double ApacMarineRouteRater::rateBrokerageForTerm(const ApacMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ROUTE.BROKERAGEFORTERM", 1.00);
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

double ApacMarineRouteRater::rateBrokerage(const ApacMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ROUTE.BROKERAGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
