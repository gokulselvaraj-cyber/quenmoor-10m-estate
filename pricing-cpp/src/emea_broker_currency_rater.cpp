// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerCurrencyRater::EmeaBrokerCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker currency");
    }
}

double EmeaBrokerCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerCurrencyRater::baseRate(const EmeaBrokerCurrencyInput& in) const {
    const double rate = lookup("EMEA_BROKER_CURRENCY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaBrokerCurrencyRater::validate(const EmeaBrokerCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaBrokerCurrencyRater::rateDiscountByClass(const EmeaBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CURRENCY.DISCOUNTBYCLASS", 1.25);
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

double EmeaBrokerCurrencyRater::rateSurcharge(const EmeaBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CURRENCY.SURCHARGE", 1.25);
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

double EmeaBrokerCurrencyRater::rateSurchargeForTerm(const EmeaBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CURRENCY.SURCHARGEFORTERM", 1.00);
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

double EmeaBrokerCurrencyRater::rateDiscountForTerm(const EmeaBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CURRENCY.DISCOUNTFORTERM", 0.85);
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

double EmeaBrokerCurrencyRater::rateLoadingByRoute(const EmeaBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CURRENCY.LOADINGBYROUTE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCurrencyRater::rateExcessByRoute(const EmeaBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CURRENCY.EXCESSBYROUTE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCurrencyRater::rateSurchargeByAge(const EmeaBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CURRENCY.SURCHARGEBYAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCurrencyRater::rateCommission(const EmeaBrokerCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CURRENCY.COMMISSION", 1.25);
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

}  // namespace qnm::pricing
