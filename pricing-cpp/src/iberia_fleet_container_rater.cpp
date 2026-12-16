// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetContainerRater::IberiaFleetContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet container");
    }
}

double IberiaFleetContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetContainerRater::baseRate(const IberiaFleetContainerInput& in) const {
    const double rate = lookup("IBERIA_FLEET_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaFleetContainerRater::validate(const IberiaFleetContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaFleetContainerRater::rateDiscount(const IberiaFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONTAINER.DISCOUNT", 1.10);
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

double IberiaFleetContainerRater::rateCommissionByRoute(const IberiaFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONTAINER.COMMISSIONBYROUTE", 1.10);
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

double IberiaFleetContainerRater::rateExcess(const IberiaFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONTAINER.EXCESS", 1.00);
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

double IberiaFleetContainerRater::rateLevy(const IberiaFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONTAINER.LEVY", 0.95);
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

double IberiaFleetContainerRater::rateCommissionByClass(const IberiaFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONTAINER.COMMISSIONBYCLASS", 0.95);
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

double IberiaFleetContainerRater::rateBrokerageByAge(const IberiaFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONTAINER.BROKERAGEBYAGE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
