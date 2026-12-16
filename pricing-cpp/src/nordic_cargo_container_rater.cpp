// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoContainerRater::NordicCargoContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo container");
    }
}

double NordicCargoContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoContainerRater::baseRate(const NordicCargoContainerInput& in) const {
    const double rate = lookup("NORDIC_CARGO_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicCargoContainerRater::validate(const NordicCargoContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double NordicCargoContainerRater::rateCommissionByAge(const NordicCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CONTAINER.COMMISSIONBYAGE", 1.00);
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

double NordicCargoContainerRater::rateSurchargeByAge(const NordicCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CONTAINER.SURCHARGEBYAGE", 0.95);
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

double NordicCargoContainerRater::rateBrokerageByRoute(const NordicCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CONTAINER.BROKERAGEBYROUTE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoContainerRater::rateDiscountByClass(const NordicCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CONTAINER.DISCOUNTBYCLASS", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoContainerRater::rateLoadingByAge(const NordicCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CONTAINER.LOADINGBYAGE", 0.95);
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

double NordicCargoContainerRater::rateBrokerageForPeril(const NordicCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CONTAINER.BROKERAGEFORPERIL", 0.95);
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

}  // namespace qnm::pricing
