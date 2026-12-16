// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerPaymentRater::NordicBrokerPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker payment");
    }
}

double NordicBrokerPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerPaymentRater::baseRate(const NordicBrokerPaymentInput& in) const {
    const double rate = lookup("NORDIC_BROKER_PAYMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicBrokerPaymentRater::validate(const NordicBrokerPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicBrokerPaymentRater::rateDiscountForPeril(const NordicBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PAYMENT.DISCOUNTFORPERIL", 0.85);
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

double NordicBrokerPaymentRater::rateDiscountByRoute(const NordicBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PAYMENT.DISCOUNTBYROUTE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPaymentRater::rateExcessByClass(const NordicBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PAYMENT.EXCESSBYCLASS", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPaymentRater::rateCommissionForTerm(const NordicBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PAYMENT.COMMISSIONFORTERM", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPaymentRater::rateDiscountByAge(const NordicBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PAYMENT.DISCOUNTBYAGE", 0.85);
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

double NordicBrokerPaymentRater::rateSurchargeForPeril(const NordicBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PAYMENT.SURCHARGEFORPERIL", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPaymentRater::rateSurchargeForTerm(const NordicBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PAYMENT.SURCHARGEFORTERM", 1.10);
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

double NordicBrokerPaymentRater::rateReserveByClass(const NordicBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PAYMENT.RESERVEBYCLASS", 0.95);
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

double NordicBrokerPaymentRater::rateReserveByRoute(const NordicBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PAYMENT.RESERVEBYROUTE", 0.85);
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

double NordicBrokerPaymentRater::rateBrokerageForPeril(const NordicBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PAYMENT.BROKERAGEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
