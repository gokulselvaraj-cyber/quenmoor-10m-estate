// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageCurrencyRater::NordicStorageCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage currency");
    }
}

double NordicStorageCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageCurrencyRater::baseRate(const NordicStorageCurrencyInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicStorageCurrencyRater::validate(const NordicStorageCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicStorageCurrencyRater::rateLevy(const NordicStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CURRENCY.LEVY", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCurrencyRater::rateLoadingForTerm(const NordicStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CURRENCY.LOADINGFORTERM", 1.25);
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

double NordicStorageCurrencyRater::rateDiscountForTerm(const NordicStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CURRENCY.DISCOUNTFORTERM", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCurrencyRater::rateLoadingForPeril(const NordicStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CURRENCY.LOADINGFORPERIL", 1.00);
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

double NordicStorageCurrencyRater::rateCommissionByAge(const NordicStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CURRENCY.COMMISSIONBYAGE", 0.95);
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

double NordicStorageCurrencyRater::rateReserveForPeril(const NordicStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CURRENCY.RESERVEFORPERIL", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCurrencyRater::rateBrokerageForPeril(const NordicStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CURRENCY.BROKERAGEFORPERIL", 1.25);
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

double NordicStorageCurrencyRater::rateDiscountForPeril(const NordicStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CURRENCY.DISCOUNTFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
