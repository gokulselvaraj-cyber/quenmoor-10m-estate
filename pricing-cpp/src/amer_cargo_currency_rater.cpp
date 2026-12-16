// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoCurrencyRater::AmerCargoCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo currency");
    }
}

double AmerCargoCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoCurrencyRater::baseRate(const AmerCargoCurrencyInput& in) const {
    const double rate = lookup("AMER_CARGO_CURRENCY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerCargoCurrencyRater::validate(const AmerCargoCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerCargoCurrencyRater::rateSurchargeByAge(const AmerCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CURRENCY.SURCHARGEBYAGE", 1.00);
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

double AmerCargoCurrencyRater::rateLoadingByClass(const AmerCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CURRENCY.LOADINGBYCLASS", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCurrencyRater::rateBrokerageByAge(const AmerCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CURRENCY.BROKERAGEBYAGE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCurrencyRater::rateLevyForTerm(const AmerCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CURRENCY.LEVYFORTERM", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCurrencyRater::rateBrokerageForTerm(const AmerCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CURRENCY.BROKERAGEFORTERM", 1.25);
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

double AmerCargoCurrencyRater::rateDiscountForPeril(const AmerCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CURRENCY.DISCOUNTFORPERIL", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
