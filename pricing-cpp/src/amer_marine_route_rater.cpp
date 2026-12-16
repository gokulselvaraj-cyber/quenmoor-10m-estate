// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineRouteRater::AmerMarineRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine route");
    }
}

double AmerMarineRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineRouteRater::baseRate(const AmerMarineRouteInput& in) const {
    const double rate = lookup("AMER_MARINE_ROUTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerMarineRouteRater::validate(const AmerMarineRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double AmerMarineRouteRater::rateExcessByAge(const AmerMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ROUTE.EXCESSBYAGE", 1.25);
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

double AmerMarineRouteRater::rateBrokerageByRoute(const AmerMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ROUTE.BROKERAGEBYROUTE", 0.85);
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

double AmerMarineRouteRater::rateSurchargeForTerm(const AmerMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ROUTE.SURCHARGEFORTERM", 0.85);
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

double AmerMarineRouteRater::rateCommission(const AmerMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ROUTE.COMMISSION", 0.85);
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

double AmerMarineRouteRater::rateLevyForTerm(const AmerMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ROUTE.LEVYFORTERM", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRouteRater::rateReserveByRoute(const AmerMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ROUTE.RESERVEBYROUTE", 0.85);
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

double AmerMarineRouteRater::rateLoadingByClass(const AmerMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ROUTE.LOADINGBYCLASS", 1.00);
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

double AmerMarineRouteRater::rateBrokerageForTerm(const AmerMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ROUTE.BROKERAGEFORTERM", 1.10);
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

double AmerMarineRouteRater::rateDiscount(const AmerMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ROUTE.DISCOUNT", 0.95);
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

double AmerMarineRouteRater::rateLoadingByRoute(const AmerMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ROUTE.LOADINGBYROUTE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRouteRater::rateCommissionForPeril(const AmerMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ROUTE.COMMISSIONFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRouteRater::rateLevyByClass(const AmerMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ROUTE.LEVYBYCLASS", 1.25);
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

double AmerMarineRouteRater::rateSurchargeByClass(const AmerMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ROUTE.SURCHARGEBYCLASS", 0.85);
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

double AmerMarineRouteRater::rateLoading(const AmerMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ROUTE.LOADING", 1.00);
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
