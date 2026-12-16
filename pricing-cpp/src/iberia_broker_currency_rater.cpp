// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerCurrencyRater::IberiaBrokerCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker currency");
    }
}

double IberiaBrokerCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerCurrencyRater::baseRate(const IberiaBrokerCurrencyInput& in) const {
    const double rate = lookup("IBERIA_BROKER_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaBrokerCurrencyRater::validate(const IberiaBrokerCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaBrokerCurrencyRater::rateBrokerageByClass(const IberiaBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CURRENCY.BROKERAGEBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCurrencyRater::rateBrokerageForPeril(const IberiaBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CURRENCY.BROKERAGEFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCurrencyRater::rateCommissionForPeril(const IberiaBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CURRENCY.COMMISSIONFORPERIL", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCurrencyRater::rateSurchargeForPeril(const IberiaBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CURRENCY.SURCHARGEFORPERIL", 0.85);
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

double IberiaBrokerCurrencyRater::rateCommissionByAge(const IberiaBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CURRENCY.COMMISSIONBYAGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
