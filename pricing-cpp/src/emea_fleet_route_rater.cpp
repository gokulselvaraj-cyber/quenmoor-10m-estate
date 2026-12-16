// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetRouteRater::EmeaFleetRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet route");
    }
}

double EmeaFleetRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetRouteRater::baseRate(const EmeaFleetRouteInput& in) const {
    const double rate = lookup("EMEA_FLEET_ROUTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaFleetRouteRater::validate(const EmeaFleetRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaFleetRouteRater::rateReserveByRoute(const EmeaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ROUTE.RESERVEBYROUTE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRouteRater::rateExcess(const EmeaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ROUTE.EXCESS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRouteRater::rateExcessByClass(const EmeaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ROUTE.EXCESSBYCLASS", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRouteRater::rateReserveByClass(const EmeaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ROUTE.RESERVEBYCLASS", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRouteRater::rateLoadingByAge(const EmeaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ROUTE.LOADINGBYAGE", 1.00);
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

double EmeaFleetRouteRater::rateLevyByAge(const EmeaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ROUTE.LEVYBYAGE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRouteRater::rateLoadingForTerm(const EmeaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ROUTE.LOADINGFORTERM", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRouteRater::rateExcessForTerm(const EmeaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ROUTE.EXCESSFORTERM", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRouteRater::rateLevyByClass(const EmeaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ROUTE.LEVYBYCLASS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRouteRater::rateLoadingByRoute(const EmeaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ROUTE.LOADINGBYROUTE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRouteRater::rateReserveForPeril(const EmeaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ROUTE.RESERVEFORPERIL", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
