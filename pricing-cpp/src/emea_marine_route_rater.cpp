// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineRouteRater::EmeaMarineRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine route");
    }
}

double EmeaMarineRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineRouteRater::baseRate(const EmeaMarineRouteInput& in) const {
    const double rate = lookup("EMEA_MARINE_ROUTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaMarineRouteRater::validate(const EmeaMarineRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double EmeaMarineRouteRater::rateLoadingByRoute(const EmeaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ROUTE.LOADINGBYROUTE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineRouteRater::rateExcessByRoute(const EmeaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ROUTE.EXCESSBYROUTE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineRouteRater::rateLevy(const EmeaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ROUTE.LEVY", 0.95);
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

double EmeaMarineRouteRater::rateBrokerageByAge(const EmeaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ROUTE.BROKERAGEBYAGE", 1.25);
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

double EmeaMarineRouteRater::rateLevyByClass(const EmeaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ROUTE.LEVYBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineRouteRater::rateLoadingByClass(const EmeaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ROUTE.LOADINGBYCLASS", 0.85);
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

double EmeaMarineRouteRater::rateExcessForPeril(const EmeaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ROUTE.EXCESSFORPERIL", 1.25);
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

double EmeaMarineRouteRater::rateReserveByRoute(const EmeaMarineRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ROUTE.RESERVEBYROUTE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
