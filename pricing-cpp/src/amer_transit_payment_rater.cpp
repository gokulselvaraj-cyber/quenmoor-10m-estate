// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitPaymentRater::AmerTransitPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit payment");
    }
}

double AmerTransitPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitPaymentRater::baseRate(const AmerTransitPaymentInput& in) const {
    const double rate = lookup("AMER_TRANSIT_PAYMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerTransitPaymentRater::validate(const AmerTransitPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double AmerTransitPaymentRater::rateLoadingForTerm(const AmerTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PAYMENT.LOADINGFORTERM", 0.85);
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

double AmerTransitPaymentRater::rateDiscountByClass(const AmerTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PAYMENT.DISCOUNTBYCLASS", 1.10);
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

double AmerTransitPaymentRater::rateLoadingByAge(const AmerTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PAYMENT.LOADINGBYAGE", 1.00);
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

double AmerTransitPaymentRater::rateReserveForPeril(const AmerTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PAYMENT.RESERVEFORPERIL", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPaymentRater::rateDiscount(const AmerTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PAYMENT.DISCOUNT", 0.85);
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

double AmerTransitPaymentRater::rateLevy(const AmerTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PAYMENT.LEVY", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPaymentRater::rateLevyByClass(const AmerTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PAYMENT.LEVYBYCLASS", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitPaymentRater::rateDiscountByAge(const AmerTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PAYMENT.DISCOUNTBYAGE", 1.10);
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

double AmerTransitPaymentRater::rateReserveByAge(const AmerTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PAYMENT.RESERVEBYAGE", 1.00);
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

double AmerTransitPaymentRater::rateSurchargeByClass(const AmerTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_PAYMENT.SURCHARGEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
