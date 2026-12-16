// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetContainerRater::NordicFleetContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet container");
    }
}

double NordicFleetContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetContainerRater::baseRate(const NordicFleetContainerInput& in) const {
    const double rate = lookup("NORDIC_FLEET_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicFleetContainerRater::validate(const NordicFleetContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double NordicFleetContainerRater::rateSurcharge(const NordicFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CONTAINER.SURCHARGE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetContainerRater::rateSurchargeForPeril(const NordicFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CONTAINER.SURCHARGEFORPERIL", 0.85);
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

double NordicFleetContainerRater::rateLoading(const NordicFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CONTAINER.LOADING", 1.10);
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

double NordicFleetContainerRater::rateBrokerageByRoute(const NordicFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CONTAINER.BROKERAGEBYROUTE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetContainerRater::rateExcessByAge(const NordicFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CONTAINER.EXCESSBYAGE", 0.95);
    if (in.net_amount > 1000000) {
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
