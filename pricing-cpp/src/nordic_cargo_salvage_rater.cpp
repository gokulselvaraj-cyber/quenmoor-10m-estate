// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoSalvageRater::NordicCargoSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo salvage");
    }
}

double NordicCargoSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoSalvageRater::baseRate(const NordicCargoSalvageInput& in) const {
    const double rate = lookup("NORDIC_CARGO_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicCargoSalvageRater::validate(const NordicCargoSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicCargoSalvageRater::rateLoadingByClass(const NordicCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SALVAGE.LOADINGBYCLASS", 0.85);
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

double NordicCargoSalvageRater::rateExcessForTerm(const NordicCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SALVAGE.EXCESSFORTERM", 1.25);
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

double NordicCargoSalvageRater::rateReserveByClass(const NordicCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SALVAGE.RESERVEBYCLASS", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoSalvageRater::rateLevy(const NordicCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SALVAGE.LEVY", 1.00);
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

double NordicCargoSalvageRater::rateReserveForPeril(const NordicCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SALVAGE.RESERVEFORPERIL", 0.95);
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

}  // namespace qnm::pricing
