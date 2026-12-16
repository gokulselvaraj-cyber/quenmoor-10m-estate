// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_reinsurance_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaReinsuranceRouteRater::IberiaReinsuranceRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia reinsurance route");
    }
}

double IberiaReinsuranceRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaReinsuranceRouteRater::baseRate(const IberiaReinsuranceRouteInput& in) const {
    const double rate = lookup("IBERIA_REINSURANCE_ROUTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaReinsuranceRouteRater::validate(const IberiaReinsuranceRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaReinsuranceRouteRater::rateDiscountForPeril(const IberiaReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_ROUTE.DISCOUNTFORPERIL", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsuranceRouteRater::rateDiscountByRoute(const IberiaReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_ROUTE.DISCOUNTBYROUTE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsuranceRouteRater::rateLevyByRoute(const IberiaReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_ROUTE.LEVYBYROUTE", 0.95);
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

double IberiaReinsuranceRouteRater::rateLevyForPeril(const IberiaReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_ROUTE.LEVYFORPERIL", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
