// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerPaymentRater::GulfBrokerPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker payment");
    }
}

double GulfBrokerPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerPaymentRater::baseRate(const GulfBrokerPaymentInput& in) const {
    const double rate = lookup("GULF_BROKER_PAYMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfBrokerPaymentRater::validate(const GulfBrokerPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double GulfBrokerPaymentRater::rateLoadingByRoute(const GulfBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_PAYMENT.LOADINGBYROUTE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerPaymentRater::rateDiscountByClass(const GulfBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_PAYMENT.DISCOUNTBYCLASS", 1.25);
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

double GulfBrokerPaymentRater::rateSurchargeForPeril(const GulfBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_PAYMENT.SURCHARGEFORPERIL", 0.85);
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

double GulfBrokerPaymentRater::rateReserve(const GulfBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_PAYMENT.RESERVE", 1.00);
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

double GulfBrokerPaymentRater::rateReserveByClass(const GulfBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_PAYMENT.RESERVEBYCLASS", 0.95);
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

double GulfBrokerPaymentRater::rateLoadingByAge(const GulfBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_PAYMENT.LOADINGBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerPaymentRater::rateDiscountForTerm(const GulfBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_PAYMENT.DISCOUNTFORTERM", 0.85);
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

double GulfBrokerPaymentRater::rateCommissionByClass(const GulfBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_PAYMENT.COMMISSIONBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerPaymentRater::rateDiscountForPeril(const GulfBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_PAYMENT.DISCOUNTFORPERIL", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerPaymentRater::rateBrokerage(const GulfBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_PAYMENT.BROKERAGE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerPaymentRater::rateReserveForPeril(const GulfBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_PAYMENT.RESERVEFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerPaymentRater::rateSurchargeForTerm(const GulfBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_PAYMENT.SURCHARGEFORTERM", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerPaymentRater::rateDiscount(const GulfBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_PAYMENT.DISCOUNT", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
