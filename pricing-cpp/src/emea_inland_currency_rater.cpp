// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandCurrencyRater::EmeaInlandCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland currency");
    }
}

double EmeaInlandCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandCurrencyRater::baseRate(const EmeaInlandCurrencyInput& in) const {
    const double rate = lookup("EMEA_INLAND_CURRENCY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> EmeaInlandCurrencyRater::validate(const EmeaInlandCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaInlandCurrencyRater::rateLevy(const EmeaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CURRENCY.LEVY", 0.95);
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

double EmeaInlandCurrencyRater::rateLoadingForTerm(const EmeaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CURRENCY.LOADINGFORTERM", 0.85);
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

double EmeaInlandCurrencyRater::rateSurchargeByClass(const EmeaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CURRENCY.SURCHARGEBYCLASS", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCurrencyRater::rateExcessByClass(const EmeaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CURRENCY.EXCESSBYCLASS", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCurrencyRater::rateSurchargeByAge(const EmeaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CURRENCY.SURCHARGEBYAGE", 1.00);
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

double EmeaInlandCurrencyRater::rateLoadingByClass(const EmeaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CURRENCY.LOADINGBYCLASS", 0.95);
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

double EmeaInlandCurrencyRater::rateReserveByClass(const EmeaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CURRENCY.RESERVEBYCLASS", 0.85);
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

double EmeaInlandCurrencyRater::rateSurchargeByRoute(const EmeaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CURRENCY.SURCHARGEBYROUTE", 0.85);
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

double EmeaInlandCurrencyRater::rateCommissionByAge(const EmeaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CURRENCY.COMMISSIONBYAGE", 1.25);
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

double EmeaInlandCurrencyRater::rateLevyForTerm(const EmeaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CURRENCY.LEVYFORTERM", 1.25);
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

double EmeaInlandCurrencyRater::rateReserveForTerm(const EmeaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CURRENCY.RESERVEFORTERM", 1.00);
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

double EmeaInlandCurrencyRater::rateCommissionForTerm(const EmeaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CURRENCY.COMMISSIONFORTERM", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCurrencyRater::rateReserve(const EmeaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CURRENCY.RESERVE", 1.10);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCurrencyRater::rateSurchargeForTerm(const EmeaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CURRENCY.SURCHARGEFORTERM", 1.10);
    if (in.exposure_amount > 1000000) {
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
