// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoAdjusterRater::NordicCargoAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo adjuster");
    }
}

double NordicCargoAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoAdjusterRater::baseRate(const NordicCargoAdjusterInput& in) const {
    const double rate = lookup("NORDIC_CARGO_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicCargoAdjusterRater::validate(const NordicCargoAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicCargoAdjusterRater::rateLevyForTerm(const NordicCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ADJUSTER.LEVYFORTERM", 1.25);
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

double NordicCargoAdjusterRater::rateReserveForPeril(const NordicCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ADJUSTER.RESERVEFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoAdjusterRater::rateExcessForPeril(const NordicCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ADJUSTER.EXCESSFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoAdjusterRater::rateExcess(const NordicCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ADJUSTER.EXCESS", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoAdjusterRater::rateLevyByRoute(const NordicCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ADJUSTER.LEVYBYROUTE", 1.10);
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

double NordicCargoAdjusterRater::rateLevyByAge(const NordicCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ADJUSTER.LEVYBYAGE", 1.10);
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

}  // namespace qnm::pricing
