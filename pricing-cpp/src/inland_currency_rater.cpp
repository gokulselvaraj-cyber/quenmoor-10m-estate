// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandCurrencyRater::InlandCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland currency");
    }
}

double InlandCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandCurrencyRater::baseRate(const InlandCurrencyInput& in) const {
    const double rate = lookup("INLAND_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> InlandCurrencyRater::validate(const InlandCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double InlandCurrencyRater::rateReserve(const InlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CURRENCY.RESERVE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCurrencyRater::rateSurchargeByRoute(const InlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CURRENCY.SURCHARGEBYROUTE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCurrencyRater::rateCommissionByClass(const InlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CURRENCY.COMMISSIONBYCLASS", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCurrencyRater::rateBrokerageByAge(const InlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CURRENCY.BROKERAGEBYAGE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCurrencyRater::rateLevyByAge(const InlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CURRENCY.LEVYBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCurrencyRater::rateReserveForPeril(const InlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CURRENCY.RESERVEFORPERIL", 0.85);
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

double InlandCurrencyRater::rateDiscountForPeril(const InlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CURRENCY.DISCOUNTFORPERIL", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
