// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetCurrencyRater::NordicFleetCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet currency");
    }
}

double NordicFleetCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetCurrencyRater::baseRate(const NordicFleetCurrencyInput& in) const {
    const double rate = lookup("NORDIC_FLEET_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicFleetCurrencyRater::validate(const NordicFleetCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicFleetCurrencyRater::rateReserveForPeril(const NordicFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CURRENCY.RESERVEFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCurrencyRater::rateExcessByClass(const NordicFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CURRENCY.EXCESSBYCLASS", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCurrencyRater::rateSurcharge(const NordicFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CURRENCY.SURCHARGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCurrencyRater::rateReserveByClass(const NordicFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CURRENCY.RESERVEBYCLASS", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCurrencyRater::rateReserveByRoute(const NordicFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CURRENCY.RESERVEBYROUTE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCurrencyRater::rateCommissionByAge(const NordicFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CURRENCY.COMMISSIONBYAGE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCurrencyRater::rateLoading(const NordicFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CURRENCY.LOADING", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCurrencyRater::rateCommissionByClass(const NordicFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CURRENCY.COMMISSIONBYCLASS", 0.85);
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

}  // namespace qnm::pricing
