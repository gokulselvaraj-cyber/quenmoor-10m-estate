// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerPaymentRater::IberiaBrokerPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker payment");
    }
}

double IberiaBrokerPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerPaymentRater::baseRate(const IberiaBrokerPaymentInput& in) const {
    const double rate = lookup("IBERIA_BROKER_PAYMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaBrokerPaymentRater::validate(const IberiaBrokerPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaBrokerPaymentRater::rateCommissionForPeril(const IberiaBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PAYMENT.COMMISSIONFORPERIL", 1.25);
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

double IberiaBrokerPaymentRater::rateLoading(const IberiaBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PAYMENT.LOADING", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerPaymentRater::rateLevyForPeril(const IberiaBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PAYMENT.LEVYFORPERIL", 1.25);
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

double IberiaBrokerPaymentRater::rateBrokerageByAge(const IberiaBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PAYMENT.BROKERAGEBYAGE", 1.25);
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

double IberiaBrokerPaymentRater::rateReserveForPeril(const IberiaBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PAYMENT.RESERVEFORPERIL", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
