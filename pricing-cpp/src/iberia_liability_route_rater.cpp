// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityRouteRater::IberiaLiabilityRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability route");
    }
}

double IberiaLiabilityRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityRouteRater::baseRate(const IberiaLiabilityRouteInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaLiabilityRouteRater::validate(const IberiaLiabilityRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaLiabilityRouteRater::rateLevyByAge(const IberiaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ROUTE.LEVYBYAGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityRouteRater::rateLoading(const IberiaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ROUTE.LOADING", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityRouteRater::rateSurcharge(const IberiaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ROUTE.SURCHARGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityRouteRater::rateBrokerageForPeril(const IberiaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ROUTE.BROKERAGEFORPERIL", 0.85);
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

double IberiaLiabilityRouteRater::rateDiscountByAge(const IberiaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ROUTE.DISCOUNTBYAGE", 1.00);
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

double IberiaLiabilityRouteRater::rateBrokerageByRoute(const IberiaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ROUTE.BROKERAGEBYROUTE", 0.95);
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

double IberiaLiabilityRouteRater::rateReserveForPeril(const IberiaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ROUTE.RESERVEFORPERIL", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityRouteRater::rateCommissionByRoute(const IberiaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ROUTE.COMMISSIONBYROUTE", 1.25);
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

}  // namespace qnm::pricing
