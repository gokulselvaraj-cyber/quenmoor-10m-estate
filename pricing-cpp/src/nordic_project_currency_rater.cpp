// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectCurrencyRater::NordicProjectCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project currency");
    }
}

double NordicProjectCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectCurrencyRater::baseRate(const NordicProjectCurrencyInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_CURRENCY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicProjectCurrencyRater::validate(const NordicProjectCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double NordicProjectCurrencyRater::rateExcessByClass(const NordicProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CURRENCY.EXCESSBYCLASS", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCurrencyRater::rateCommissionByAge(const NordicProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CURRENCY.COMMISSIONBYAGE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCurrencyRater::rateExcessForPeril(const NordicProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CURRENCY.EXCESSFORPERIL", 1.10);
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

double NordicProjectCurrencyRater::rateExcess(const NordicProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CURRENCY.EXCESS", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCurrencyRater::rateLevyByAge(const NordicProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CURRENCY.LEVYBYAGE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCurrencyRater::rateLoading(const NordicProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CURRENCY.LOADING", 1.25);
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

double NordicProjectCurrencyRater::rateLevyForTerm(const NordicProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CURRENCY.LEVYFORTERM", 1.25);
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

double NordicProjectCurrencyRater::rateLoadingForPeril(const NordicProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CURRENCY.LOADINGFORPERIL", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCurrencyRater::rateReserveForPeril(const NordicProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CURRENCY.RESERVEFORPERIL", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCurrencyRater::rateCommission(const NordicProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CURRENCY.COMMISSION", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCurrencyRater::rateLoadingByClass(const NordicProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CURRENCY.LOADINGBYCLASS", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCurrencyRater::rateLevyByRoute(const NordicProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CURRENCY.LEVYBYROUTE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
