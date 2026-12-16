// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetCurrencyRater::FleetCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet currency");
    }
}

double FleetCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetCurrencyRater::baseRate(const FleetCurrencyInput& in) const {
    const double rate = lookup("FLEET_CURRENCY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> FleetCurrencyRater::validate(const FleetCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double FleetCurrencyRater::rateDiscountByClass(const FleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CURRENCY.DISCOUNTBYCLASS", 1.25);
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

double FleetCurrencyRater::rateReserveByClass(const FleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CURRENCY.RESERVEBYCLASS", 1.00);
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

double FleetCurrencyRater::rateBrokerageByClass(const FleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CURRENCY.BROKERAGEBYCLASS", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCurrencyRater::rateDiscountByRoute(const FleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CURRENCY.DISCOUNTBYROUTE", 1.10);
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

double FleetCurrencyRater::rateLevyForPeril(const FleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CURRENCY.LEVYFORPERIL", 1.25);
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

}  // namespace qnm::pricing
