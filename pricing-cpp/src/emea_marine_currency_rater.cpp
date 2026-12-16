// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineCurrencyRater::EmeaMarineCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine currency");
    }
}

double EmeaMarineCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineCurrencyRater::baseRate(const EmeaMarineCurrencyInput& in) const {
    const double rate = lookup("EMEA_MARINE_CURRENCY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaMarineCurrencyRater::validate(const EmeaMarineCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaMarineCurrencyRater::rateBrokerageForPeril(const EmeaMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CURRENCY.BROKERAGEFORPERIL", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCurrencyRater::rateCommission(const EmeaMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CURRENCY.COMMISSION", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCurrencyRater::rateBrokerageForTerm(const EmeaMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CURRENCY.BROKERAGEFORTERM", 0.95);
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

double EmeaMarineCurrencyRater::rateDiscountByClass(const EmeaMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CURRENCY.DISCOUNTBYCLASS", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCurrencyRater::rateExcessByClass(const EmeaMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CURRENCY.EXCESSBYCLASS", 1.10);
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

double EmeaMarineCurrencyRater::rateBrokerageByClass(const EmeaMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CURRENCY.BROKERAGEBYCLASS", 1.10);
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

double EmeaMarineCurrencyRater::rateExcessByAge(const EmeaMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CURRENCY.EXCESSBYAGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCurrencyRater::rateLevyForTerm(const EmeaMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CURRENCY.LEVYFORTERM", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCurrencyRater::rateDiscountByRoute(const EmeaMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CURRENCY.DISCOUNTBYROUTE", 0.85);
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

double EmeaMarineCurrencyRater::rateCommissionForTerm(const EmeaMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CURRENCY.COMMISSIONFORTERM", 1.00);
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

double EmeaMarineCurrencyRater::rateExcess(const EmeaMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CURRENCY.EXCESS", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
