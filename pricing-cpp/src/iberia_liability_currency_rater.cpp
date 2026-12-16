// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityCurrencyRater::IberiaLiabilityCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability currency");
    }
}

double IberiaLiabilityCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityCurrencyRater::baseRate(const IberiaLiabilityCurrencyInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaLiabilityCurrencyRater::validate(const IberiaLiabilityCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double IberiaLiabilityCurrencyRater::rateDiscountByAge(const IberiaLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CURRENCY.DISCOUNTBYAGE", 1.10);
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

double IberiaLiabilityCurrencyRater::rateCommissionByClass(const IberiaLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CURRENCY.COMMISSIONBYCLASS", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityCurrencyRater::rateLevyForTerm(const IberiaLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CURRENCY.LEVYFORTERM", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityCurrencyRater::rateExcessByRoute(const IberiaLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CURRENCY.EXCESSBYROUTE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityCurrencyRater::rateCommission(const IberiaLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CURRENCY.COMMISSION", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityCurrencyRater::rateCommissionForPeril(const IberiaLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CURRENCY.COMMISSIONFORPERIL", 1.25);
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

double IberiaLiabilityCurrencyRater::rateLevyByClass(const IberiaLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CURRENCY.LEVYBYCLASS", 1.00);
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

double IberiaLiabilityCurrencyRater::rateLoadingForTerm(const IberiaLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CURRENCY.LOADINGFORTERM", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityCurrencyRater::rateExcess(const IberiaLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CURRENCY.EXCESS", 0.95);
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

double IberiaLiabilityCurrencyRater::rateReserveByClass(const IberiaLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CURRENCY.RESERVEBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
