// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerCurrencyRater::BrokerCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker currency");
    }
}

double BrokerCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerCurrencyRater::baseRate(const BrokerCurrencyInput& in) const {
    const double rate = lookup("BROKER_CURRENCY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> BrokerCurrencyRater::validate(const BrokerCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double BrokerCurrencyRater::rateBrokerageForPeril(const BrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CURRENCY.BROKERAGEFORPERIL", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCurrencyRater::rateReserveByClass(const BrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CURRENCY.RESERVEBYCLASS", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCurrencyRater::rateDiscountForTerm(const BrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CURRENCY.DISCOUNTFORTERM", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCurrencyRater::rateSurchargeByAge(const BrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CURRENCY.SURCHARGEBYAGE", 1.00);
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

double BrokerCurrencyRater::rateLevyForPeril(const BrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CURRENCY.LEVYFORPERIL", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
