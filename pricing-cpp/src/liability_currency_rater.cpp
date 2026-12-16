// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityCurrencyRater::LiabilityCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability currency");
    }
}

double LiabilityCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityCurrencyRater::baseRate(const LiabilityCurrencyInput& in) const {
    const double rate = lookup("LIABILITY_CURRENCY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> LiabilityCurrencyRater::validate(const LiabilityCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double LiabilityCurrencyRater::rateCommissionByClass(const LiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CURRENCY.COMMISSIONBYCLASS", 1.10);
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

double LiabilityCurrencyRater::rateCommissionByAge(const LiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CURRENCY.COMMISSIONBYAGE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCurrencyRater::rateLevy(const LiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CURRENCY.LEVY", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCurrencyRater::rateSurchargeByRoute(const LiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CURRENCY.SURCHARGEBYROUTE", 0.85);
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

double LiabilityCurrencyRater::rateReserveForPeril(const LiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CURRENCY.RESERVEFORPERIL", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCurrencyRater::rateReserveByAge(const LiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CURRENCY.RESERVEBYAGE", 0.85);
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

double LiabilityCurrencyRater::rateDiscountByAge(const LiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CURRENCY.DISCOUNTBYAGE", 1.25);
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

double LiabilityCurrencyRater::rateLevyByRoute(const LiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CURRENCY.LEVYBYROUTE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCurrencyRater::rateLoading(const LiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CURRENCY.LOADING", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCurrencyRater::rateLevyForPeril(const LiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CURRENCY.LEVYFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCurrencyRater::rateReserve(const LiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CURRENCY.RESERVE", 1.10);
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

double LiabilityCurrencyRater::rateDiscount(const LiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CURRENCY.DISCOUNT", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCurrencyRater::rateExcess(const LiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CURRENCY.EXCESS", 1.10);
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

}  // namespace qnm::pricing
