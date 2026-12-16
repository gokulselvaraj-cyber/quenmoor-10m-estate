// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullPaymentRater::EmeaHullPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull payment");
    }
}

double EmeaHullPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullPaymentRater::baseRate(const EmeaHullPaymentInput& in) const {
    const double rate = lookup("EMEA_HULL_PAYMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaHullPaymentRater::validate(const EmeaHullPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaHullPaymentRater::rateLevyByAge(const EmeaHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_PAYMENT.LEVYBYAGE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullPaymentRater::rateCommissionByRoute(const EmeaHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_PAYMENT.COMMISSIONBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullPaymentRater::rateLevyForTerm(const EmeaHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_PAYMENT.LEVYFORTERM", 1.00);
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

double EmeaHullPaymentRater::rateCommissionByAge(const EmeaHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_PAYMENT.COMMISSIONBYAGE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullPaymentRater::rateSurchargeByClass(const EmeaHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_PAYMENT.SURCHARGEBYCLASS", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullPaymentRater::rateLevyByRoute(const EmeaHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_PAYMENT.LEVYBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullPaymentRater::rateExcessByRoute(const EmeaHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_PAYMENT.EXCESSBYROUTE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullPaymentRater::rateDiscountByClass(const EmeaHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_PAYMENT.DISCOUNTBYCLASS", 1.10);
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

}  // namespace qnm::pricing
