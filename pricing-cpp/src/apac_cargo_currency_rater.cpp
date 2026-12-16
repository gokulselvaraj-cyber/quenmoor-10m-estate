// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoCurrencyRater::ApacCargoCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo currency");
    }
}

double ApacCargoCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoCurrencyRater::baseRate(const ApacCargoCurrencyInput& in) const {
    const double rate = lookup("APAC_CARGO_CURRENCY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacCargoCurrencyRater::validate(const ApacCargoCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ApacCargoCurrencyRater::rateExcessByRoute(const ApacCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CURRENCY.EXCESSBYROUTE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCurrencyRater::rateDiscountForPeril(const ApacCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CURRENCY.DISCOUNTFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCurrencyRater::rateDiscount(const ApacCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CURRENCY.DISCOUNT", 1.00);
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

double ApacCargoCurrencyRater::rateLevyForTerm(const ApacCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CURRENCY.LEVYFORTERM", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCurrencyRater::rateBrokerageByRoute(const ApacCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CURRENCY.BROKERAGEBYROUTE", 0.95);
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

double ApacCargoCurrencyRater::rateLoadingByRoute(const ApacCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CURRENCY.LOADINGBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCurrencyRater::rateDiscountForTerm(const ApacCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CURRENCY.DISCOUNTFORTERM", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCurrencyRater::rateExcessForTerm(const ApacCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CURRENCY.EXCESSFORTERM", 1.25);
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

double ApacCargoCurrencyRater::rateCommissionByAge(const ApacCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CURRENCY.COMMISSIONBYAGE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCurrencyRater::rateDiscountByAge(const ApacCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CURRENCY.DISCOUNTBYAGE", 0.85);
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

double ApacCargoCurrencyRater::rateReserveForTerm(const ApacCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CURRENCY.RESERVEFORTERM", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
