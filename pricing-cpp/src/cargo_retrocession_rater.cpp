// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoRetrocessionRater::CargoRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo retrocession");
    }
}

double CargoRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoRetrocessionRater::baseRate(const CargoRetrocessionInput& in) const {
    const double rate = lookup("CARGO_RETROCESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> CargoRetrocessionRater::validate(const CargoRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double CargoRetrocessionRater::rateBrokerageByClass(const CargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RETROCESSION.BROKERAGEBYCLASS", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoRetrocessionRater::rateDiscountByAge(const CargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RETROCESSION.DISCOUNTBYAGE", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoRetrocessionRater::rateLevyByAge(const CargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RETROCESSION.LEVYBYAGE", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoRetrocessionRater::rateExcessByClass(const CargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RETROCESSION.EXCESSBYCLASS", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoRetrocessionRater::rateReserve(const CargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RETROCESSION.RESERVE", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
