// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoCurrencyRater::GulfCargoCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo currency");
    }
}

double GulfCargoCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoCurrencyRater::baseRate(const GulfCargoCurrencyInput& in) const {
    const double rate = lookup("GULF_CARGO_CURRENCY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfCargoCurrencyRater::validate(const GulfCargoCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double GulfCargoCurrencyRater::rateBrokerage(const GulfCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CURRENCY.BROKERAGE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoCurrencyRater::rateLevyByAge(const GulfCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CURRENCY.LEVYBYAGE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoCurrencyRater::rateReserveForTerm(const GulfCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CURRENCY.RESERVEFORTERM", 0.85);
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

double GulfCargoCurrencyRater::rateExcessForTerm(const GulfCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CURRENCY.EXCESSFORTERM", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoCurrencyRater::rateLevyByClass(const GulfCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CURRENCY.LEVYBYCLASS", 1.25);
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

}  // namespace qnm::pricing
