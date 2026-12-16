// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetContainerRater::FleetContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet container");
    }
}

double FleetContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetContainerRater::baseRate(const FleetContainerInput& in) const {
    const double rate = lookup("FLEET_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> FleetContainerRater::validate(const FleetContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double FleetContainerRater::rateReserveByClass(const FleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CONTAINER.RESERVEBYCLASS", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetContainerRater::rateExcessForTerm(const FleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CONTAINER.EXCESSFORTERM", 1.25);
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

double FleetContainerRater::rateDiscountByRoute(const FleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CONTAINER.DISCOUNTBYROUTE", 0.85);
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

double FleetContainerRater::rateDiscountByAge(const FleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CONTAINER.DISCOUNTBYAGE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetContainerRater::rateLoadingForPeril(const FleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CONTAINER.LOADINGFORPERIL", 0.95);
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

double FleetContainerRater::rateBrokerage(const FleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CONTAINER.BROKERAGE", 1.10);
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

}  // namespace qnm::pricing
