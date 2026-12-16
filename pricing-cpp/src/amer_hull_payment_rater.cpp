// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullPaymentRater::AmerHullPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull payment");
    }
}

double AmerHullPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullPaymentRater::baseRate(const AmerHullPaymentInput& in) const {
    const double rate = lookup("AMER_HULL_PAYMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerHullPaymentRater::validate(const AmerHullPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerHullPaymentRater::rateExcessForPeril(const AmerHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PAYMENT.EXCESSFORPERIL", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPaymentRater::rateLoadingForPeril(const AmerHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PAYMENT.LOADINGFORPERIL", 1.25);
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

double AmerHullPaymentRater::rateExcessByClass(const AmerHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PAYMENT.EXCESSBYCLASS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPaymentRater::rateDiscountByAge(const AmerHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PAYMENT.DISCOUNTBYAGE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPaymentRater::rateLoading(const AmerHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PAYMENT.LOADING", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPaymentRater::rateBrokerageForTerm(const AmerHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PAYMENT.BROKERAGEFORTERM", 0.95);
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

double AmerHullPaymentRater::rateCommissionByAge(const AmerHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PAYMENT.COMMISSIONBYAGE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPaymentRater::rateCommissionForTerm(const AmerHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PAYMENT.COMMISSIONFORTERM", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPaymentRater::rateBrokerageByClass(const AmerHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PAYMENT.BROKERAGEBYCLASS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPaymentRater::rateDiscountByClass(const AmerHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PAYMENT.DISCOUNTBYCLASS", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPaymentRater::rateBrokerageByAge(const AmerHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PAYMENT.BROKERAGEBYAGE", 1.25);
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

double AmerHullPaymentRater::rateReserveForPeril(const AmerHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PAYMENT.RESERVEFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPaymentRater::rateBrokerage(const AmerHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PAYMENT.BROKERAGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
