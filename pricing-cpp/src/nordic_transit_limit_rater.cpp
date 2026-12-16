// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitLimitRater::NordicTransitLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit limit");
    }
}

double NordicTransitLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitLimitRater::baseRate(const NordicTransitLimitInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_LIMIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicTransitLimitRater::validate(const NordicTransitLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicTransitLimitRater::rateLevy(const NordicTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LIMIT.LEVY", 1.00);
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

double NordicTransitLimitRater::rateLevyForTerm(const NordicTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LIMIT.LEVYFORTERM", 1.10);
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

double NordicTransitLimitRater::rateLevyByRoute(const NordicTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LIMIT.LEVYBYROUTE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitLimitRater::rateReserveForTerm(const NordicTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LIMIT.RESERVEFORTERM", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitLimitRater::rateSurchargeForPeril(const NordicTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LIMIT.SURCHARGEFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitLimitRater::rateBrokerageByAge(const NordicTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LIMIT.BROKERAGEBYAGE", 1.10);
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

double NordicTransitLimitRater::rateLoadingByAge(const NordicTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LIMIT.LOADINGBYAGE", 0.95);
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

double NordicTransitLimitRater::rateReserve(const NordicTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LIMIT.RESERVE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitLimitRater::rateExcessByAge(const NordicTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LIMIT.EXCESSBYAGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitLimitRater::rateLoadingByRoute(const NordicTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LIMIT.LOADINGBYROUTE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitLimitRater::rateReserveByRoute(const NordicTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LIMIT.RESERVEBYROUTE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
