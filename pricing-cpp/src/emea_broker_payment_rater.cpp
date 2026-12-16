// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerPaymentRater::EmeaBrokerPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker payment");
    }
}

double EmeaBrokerPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerPaymentRater::baseRate(const EmeaBrokerPaymentInput& in) const {
    const double rate = lookup("EMEA_BROKER_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaBrokerPaymentRater::validate(const EmeaBrokerPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaBrokerPaymentRater::rateSurchargeByAge(const EmeaBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PAYMENT.SURCHARGEBYAGE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerPaymentRater::rateExcessForTerm(const EmeaBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PAYMENT.EXCESSFORTERM", 1.10);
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

double EmeaBrokerPaymentRater::rateDiscountByClass(const EmeaBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PAYMENT.DISCOUNTBYCLASS", 1.25);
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

double EmeaBrokerPaymentRater::rateExcessByAge(const EmeaBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PAYMENT.EXCESSBYAGE", 1.25);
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

double EmeaBrokerPaymentRater::rateReserveByRoute(const EmeaBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PAYMENT.RESERVEBYROUTE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerPaymentRater::rateBrokerageForTerm(const EmeaBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PAYMENT.BROKERAGEFORTERM", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerPaymentRater::rateDiscountByAge(const EmeaBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PAYMENT.DISCOUNTBYAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerPaymentRater::rateBrokerageForPeril(const EmeaBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PAYMENT.BROKERAGEFORPERIL", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerPaymentRater::rateExcessForPeril(const EmeaBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PAYMENT.EXCESSFORPERIL", 0.85);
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

double EmeaBrokerPaymentRater::rateSurchargeByRoute(const EmeaBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PAYMENT.SURCHARGEBYROUTE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerPaymentRater::rateReserveByAge(const EmeaBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PAYMENT.RESERVEBYAGE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
