// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetTariffRater::NordicFleetTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet tariff");
    }
}

double NordicFleetTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetTariffRater::baseRate(const NordicFleetTariffInput& in) const {
    const double rate = lookup("NORDIC_FLEET_TARIFF.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicFleetTariffRater::validate(const NordicFleetTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicFleetTariffRater::rateLevyByClass(const NordicFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_TARIFF.LEVYBYCLASS", 1.25);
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

double NordicFleetTariffRater::rateLevyByAge(const NordicFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_TARIFF.LEVYBYAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetTariffRater::rateExcessForPeril(const NordicFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_TARIFF.EXCESSFORPERIL", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetTariffRater::rateExcess(const NordicFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_TARIFF.EXCESS", 0.95);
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

double NordicFleetTariffRater::rateDiscountByRoute(const NordicFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_TARIFF.DISCOUNTBYROUTE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
