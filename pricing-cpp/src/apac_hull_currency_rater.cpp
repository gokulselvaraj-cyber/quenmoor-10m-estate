// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullCurrencyRater::ApacHullCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull currency");
    }
}

double ApacHullCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullCurrencyRater::baseRate(const ApacHullCurrencyInput& in) const {
    const double rate = lookup("APAC_HULL_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacHullCurrencyRater::validate(const ApacHullCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ApacHullCurrencyRater::rateCommissionForPeril(const ApacHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CURRENCY.COMMISSIONFORPERIL", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCurrencyRater::rateCommissionForTerm(const ApacHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CURRENCY.COMMISSIONFORTERM", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCurrencyRater::rateSurchargeForTerm(const ApacHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CURRENCY.SURCHARGEFORTERM", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCurrencyRater::rateExcessForPeril(const ApacHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CURRENCY.EXCESSFORPERIL", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCurrencyRater::rateReserve(const ApacHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CURRENCY.RESERVE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCurrencyRater::rateSurcharge(const ApacHullCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CURRENCY.SURCHARGE", 0.85);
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
