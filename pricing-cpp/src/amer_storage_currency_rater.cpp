// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageCurrencyRater::AmerStorageCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage currency");
    }
}

double AmerStorageCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageCurrencyRater::baseRate(const AmerStorageCurrencyInput& in) const {
    const double rate = lookup("AMER_STORAGE_CURRENCY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerStorageCurrencyRater::validate(const AmerStorageCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double AmerStorageCurrencyRater::rateLevyByAge(const AmerStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CURRENCY.LEVYBYAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCurrencyRater::rateExcess(const AmerStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CURRENCY.EXCESS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCurrencyRater::rateCommissionForTerm(const AmerStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CURRENCY.COMMISSIONFORTERM", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCurrencyRater::rateExcessForTerm(const AmerStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CURRENCY.EXCESSFORTERM", 1.00);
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

double AmerStorageCurrencyRater::rateBrokerageForPeril(const AmerStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CURRENCY.BROKERAGEFORPERIL", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
