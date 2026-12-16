// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitLimitRater::AmerTransitLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit limit");
    }
}

double AmerTransitLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitLimitRater::baseRate(const AmerTransitLimitInput& in) const {
    const double rate = lookup("AMER_TRANSIT_LIMIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerTransitLimitRater::validate(const AmerTransitLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerTransitLimitRater::rateLevy(const AmerTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LIMIT.LEVY", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitLimitRater::rateExcessForTerm(const AmerTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LIMIT.EXCESSFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitLimitRater::rateSurchargeByRoute(const AmerTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LIMIT.SURCHARGEBYROUTE", 1.00);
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

double AmerTransitLimitRater::rateLevyForPeril(const AmerTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LIMIT.LEVYFORPERIL", 1.25);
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

double AmerTransitLimitRater::rateReserveForTerm(const AmerTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LIMIT.RESERVEFORTERM", 0.95);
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

double AmerTransitLimitRater::rateDiscountForTerm(const AmerTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LIMIT.DISCOUNTFORTERM", 1.10);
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

double AmerTransitLimitRater::rateExcess(const AmerTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LIMIT.EXCESS", 1.00);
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

double AmerTransitLimitRater::rateBrokerageByAge(const AmerTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LIMIT.BROKERAGEBYAGE", 0.95);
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

double AmerTransitLimitRater::rateLoadingByClass(const AmerTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LIMIT.LOADINGBYCLASS", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitLimitRater::rateBrokerageByRoute(const AmerTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LIMIT.BROKERAGEBYROUTE", 0.95);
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

}  // namespace qnm::pricing
