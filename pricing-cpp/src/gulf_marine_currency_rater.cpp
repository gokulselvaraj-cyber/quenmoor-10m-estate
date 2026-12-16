// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineCurrencyRater::GulfMarineCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine currency");
    }
}

double GulfMarineCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineCurrencyRater::baseRate(const GulfMarineCurrencyInput& in) const {
    const double rate = lookup("GULF_MARINE_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfMarineCurrencyRater::validate(const GulfMarineCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double GulfMarineCurrencyRater::rateExcessByRoute(const GulfMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CURRENCY.EXCESSBYROUTE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCurrencyRater::rateExcessByClass(const GulfMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CURRENCY.EXCESSBYCLASS", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCurrencyRater::rateReserveForTerm(const GulfMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CURRENCY.RESERVEFORTERM", 1.00);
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

double GulfMarineCurrencyRater::rateLoadingForTerm(const GulfMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CURRENCY.LOADINGFORTERM", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCurrencyRater::rateSurcharge(const GulfMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CURRENCY.SURCHARGE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCurrencyRater::rateDiscountForPeril(const GulfMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CURRENCY.DISCOUNTFORPERIL", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCurrencyRater::rateSurchargeByRoute(const GulfMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_CURRENCY.SURCHARGEBYROUTE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
