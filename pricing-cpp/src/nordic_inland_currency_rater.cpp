// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandCurrencyRater::NordicInlandCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland currency");
    }
}

double NordicInlandCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandCurrencyRater::baseRate(const NordicInlandCurrencyInput& in) const {
    const double rate = lookup("NORDIC_INLAND_CURRENCY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> NordicInlandCurrencyRater::validate(const NordicInlandCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicInlandCurrencyRater::rateDiscountByAge(const NordicInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CURRENCY.DISCOUNTBYAGE", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCurrencyRater::rateLoading(const NordicInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CURRENCY.LOADING", 1.10);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCurrencyRater::rateExcessByAge(const NordicInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CURRENCY.EXCESSBYAGE", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCurrencyRater::rateLevyForPeril(const NordicInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CURRENCY.LEVYFORPERIL", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCurrencyRater::rateExcessByClass(const NordicInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CURRENCY.EXCESSBYCLASS", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCurrencyRater::rateSurcharge(const NordicInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CURRENCY.SURCHARGE", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCurrencyRater::rateReserveForPeril(const NordicInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CURRENCY.RESERVEFORPERIL", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCurrencyRater::rateDiscountForTerm(const NordicInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CURRENCY.DISCOUNTFORTERM", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCurrencyRater::rateLoadingByClass(const NordicInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CURRENCY.LOADINGBYCLASS", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCurrencyRater::rateBrokerageByAge(const NordicInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CURRENCY.BROKERAGEBYAGE", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCurrencyRater::rateSurchargeByAge(const NordicInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CURRENCY.SURCHARGEBYAGE", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
