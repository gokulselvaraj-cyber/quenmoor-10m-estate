// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullCurrencyRater::AmerHullCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull currency");
    }
}

double AmerHullCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullCurrencyRater::baseRate(const AmerHullCurrencyInput& in) const {
    const double rate = lookup("AMER_HULL_CURRENCY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerHullCurrencyRater::validate(const AmerHullCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double AmerHullCurrencyRater::rateCommission(const AmerHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CURRENCY.COMMISSION", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCurrencyRater::rateLevyForTerm(const AmerHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CURRENCY.LEVYFORTERM", 0.85);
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

double AmerHullCurrencyRater::rateLevyByAge(const AmerHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CURRENCY.LEVYBYAGE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCurrencyRater::rateDiscount(const AmerHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CURRENCY.DISCOUNT", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCurrencyRater::rateLevyByRoute(const AmerHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CURRENCY.LEVYBYROUTE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCurrencyRater::rateLoadingForPeril(const AmerHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CURRENCY.LOADINGFORPERIL", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCurrencyRater::rateCommissionForTerm(const AmerHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CURRENCY.COMMISSIONFORTERM", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCurrencyRater::rateSurchargeByClass(const AmerHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CURRENCY.SURCHARGEBYCLASS", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
