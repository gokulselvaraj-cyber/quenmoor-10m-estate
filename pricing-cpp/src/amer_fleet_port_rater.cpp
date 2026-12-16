// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetPortRater::AmerFleetPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet port");
    }
}

double AmerFleetPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetPortRater::baseRate(const AmerFleetPortInput& in) const {
    const double rate = lookup("AMER_FLEET_PORT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerFleetPortRater::validate(const AmerFleetPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerFleetPortRater::rateBrokerageForPeril(const AmerFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PORT.BROKERAGEFORPERIL", 0.95);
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

double AmerFleetPortRater::rateDiscountForPeril(const AmerFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PORT.DISCOUNTFORPERIL", 0.95);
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

double AmerFleetPortRater::rateLevyForPeril(const AmerFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PORT.LEVYFORPERIL", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetPortRater::rateReserveByRoute(const AmerFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PORT.RESERVEBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetPortRater::rateLevyForTerm(const AmerFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PORT.LEVYFORTERM", 1.10);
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

double AmerFleetPortRater::rateDiscountByRoute(const AmerFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PORT.DISCOUNTBYROUTE", 0.85);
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

double AmerFleetPortRater::rateLoadingByAge(const AmerFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PORT.LOADINGBYAGE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
