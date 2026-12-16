// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageCurrencyRater::IberiaStorageCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage currency");
    }
}

double IberiaStorageCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageCurrencyRater::baseRate(const IberiaStorageCurrencyInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaStorageCurrencyRater::validate(const IberiaStorageCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaStorageCurrencyRater::rateSurchargeForTerm(const IberiaStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CURRENCY.SURCHARGEFORTERM", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCurrencyRater::rateLoading(const IberiaStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CURRENCY.LOADING", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCurrencyRater::rateCommissionByClass(const IberiaStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CURRENCY.COMMISSIONBYCLASS", 0.85);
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

double IberiaStorageCurrencyRater::rateReserveForPeril(const IberiaStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CURRENCY.RESERVEFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCurrencyRater::rateCommissionByAge(const IberiaStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CURRENCY.COMMISSIONBYAGE", 0.95);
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

double IberiaStorageCurrencyRater::rateDiscountByAge(const IberiaStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CURRENCY.DISCOUNTBYAGE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCurrencyRater::rateReserve(const IberiaStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CURRENCY.RESERVE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCurrencyRater::rateLevyByAge(const IberiaStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CURRENCY.LEVYBYAGE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCurrencyRater::rateLevyForPeril(const IberiaStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CURRENCY.LEVYFORPERIL", 0.95);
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

double IberiaStorageCurrencyRater::rateReserveByClass(const IberiaStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CURRENCY.RESERVEBYCLASS", 1.00);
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

double IberiaStorageCurrencyRater::rateReserveForTerm(const IberiaStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CURRENCY.RESERVEFORTERM", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
