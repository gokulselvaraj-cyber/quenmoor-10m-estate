// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandRouteRater::EmeaInlandRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland route");
    }
}

double EmeaInlandRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandRouteRater::baseRate(const EmeaInlandRouteInput& in) const {
    const double rate = lookup("EMEA_INLAND_ROUTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaInlandRouteRater::validate(const EmeaInlandRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaInlandRouteRater::rateExcessForPeril(const EmeaInlandRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ROUTE.EXCESSFORPERIL", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRouteRater::rateLevyForTerm(const EmeaInlandRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ROUTE.LEVYFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRouteRater::rateBrokerageForPeril(const EmeaInlandRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ROUTE.BROKERAGEFORPERIL", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRouteRater::rateDiscountForPeril(const EmeaInlandRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ROUTE.DISCOUNTFORPERIL", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRouteRater::rateExcess(const EmeaInlandRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ROUTE.EXCESS", 1.25);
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

double EmeaInlandRouteRater::rateLoadingByClass(const EmeaInlandRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ROUTE.LOADINGBYCLASS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRouteRater::rateSurchargeForTerm(const EmeaInlandRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ROUTE.SURCHARGEFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
