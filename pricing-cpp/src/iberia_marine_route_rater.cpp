// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineRouteRater::IberiaMarineRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine route");
    }
}

double IberiaMarineRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineRouteRater::baseRate(const IberiaMarineRouteInput& in) const {
    const double rate = lookup("IBERIA_MARINE_ROUTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaMarineRouteRater::validate(const IberiaMarineRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaMarineRouteRater::rateLevyByAge(const IberiaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ROUTE.LEVYBYAGE", 1.00);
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

double IberiaMarineRouteRater::rateDiscountByRoute(const IberiaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ROUTE.DISCOUNTBYROUTE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRouteRater::rateBrokerageByAge(const IberiaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ROUTE.BROKERAGEBYAGE", 0.85);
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

double IberiaMarineRouteRater::rateBrokerage(const IberiaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ROUTE.BROKERAGE", 1.10);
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

double IberiaMarineRouteRater::rateLevyForTerm(const IberiaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ROUTE.LEVYFORTERM", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRouteRater::rateSurchargeForPeril(const IberiaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ROUTE.SURCHARGEFORPERIL", 1.00);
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

double IberiaMarineRouteRater::rateCommissionByRoute(const IberiaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ROUTE.COMMISSIONBYROUTE", 0.95);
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

double IberiaMarineRouteRater::rateDiscountForPeril(const IberiaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ROUTE.DISCOUNTFORPERIL", 1.25);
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

double IberiaMarineRouteRater::rateLevyByClass(const IberiaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ROUTE.LEVYBYCLASS", 1.25);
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

double IberiaMarineRouteRater::rateSurcharge(const IberiaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ROUTE.SURCHARGE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRouteRater::rateExcess(const IberiaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ROUTE.EXCESS", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRouteRater::rateSurchargeForTerm(const IberiaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ROUTE.SURCHARGEFORTERM", 1.10);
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

double IberiaMarineRouteRater::rateBrokerageForPeril(const IberiaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ROUTE.BROKERAGEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
