// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStoragePaymentRater::IberiaStoragePaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage payment");
    }
}

double IberiaStoragePaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStoragePaymentRater::baseRate(const IberiaStoragePaymentInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaStoragePaymentRater::validate(const IberiaStoragePaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double IberiaStoragePaymentRater::rateDiscountForTerm(const IberiaStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PAYMENT.DISCOUNTFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStoragePaymentRater::rateExcess(const IberiaStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PAYMENT.EXCESS", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStoragePaymentRater::rateCommissionForPeril(const IberiaStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PAYMENT.COMMISSIONFORPERIL", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStoragePaymentRater::rateDiscountByClass(const IberiaStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PAYMENT.DISCOUNTBYCLASS", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStoragePaymentRater::rateBrokerage(const IberiaStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PAYMENT.BROKERAGE", 1.00);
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

}  // namespace qnm::pricing
