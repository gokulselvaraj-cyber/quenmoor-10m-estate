// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoCurrencyRater::IberiaCargoCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo currency");
    }
}

double IberiaCargoCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoCurrencyRater::baseRate(const IberiaCargoCurrencyInput& in) const {
    const double rate = lookup("IBERIA_CARGO_CURRENCY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaCargoCurrencyRater::validate(const IberiaCargoCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double IberiaCargoCurrencyRater::rateCommissionByAge(const IberiaCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CURRENCY.COMMISSIONBYAGE", 1.00);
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

double IberiaCargoCurrencyRater::rateDiscountForTerm(const IberiaCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CURRENCY.DISCOUNTFORTERM", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCurrencyRater::rateSurcharge(const IberiaCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CURRENCY.SURCHARGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCurrencyRater::rateBrokerageByRoute(const IberiaCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CURRENCY.BROKERAGEBYROUTE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCurrencyRater::rateDiscount(const IberiaCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CURRENCY.DISCOUNT", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCurrencyRater::rateReserve(const IberiaCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CURRENCY.RESERVE", 0.95);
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

}  // namespace qnm::pricing
