// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerPaymentRater::AmerBrokerPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker payment");
    }
}

double AmerBrokerPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerPaymentRater::baseRate(const AmerBrokerPaymentInput& in) const {
    const double rate = lookup("AMER_BROKER_PAYMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerBrokerPaymentRater::validate(const AmerBrokerPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerBrokerPaymentRater::rateReserve(const AmerBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PAYMENT.RESERVE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPaymentRater::rateReserveForPeril(const AmerBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PAYMENT.RESERVEFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPaymentRater::rateCommissionByAge(const AmerBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PAYMENT.COMMISSIONBYAGE", 0.95);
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

double AmerBrokerPaymentRater::rateLevyForTerm(const AmerBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PAYMENT.LEVYFORTERM", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPaymentRater::rateSurchargeByRoute(const AmerBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PAYMENT.SURCHARGEBYROUTE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPaymentRater::rateLevyByClass(const AmerBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PAYMENT.LEVYBYCLASS", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPaymentRater::rateReserveByClass(const AmerBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PAYMENT.RESERVEBYCLASS", 1.10);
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

double AmerBrokerPaymentRater::rateSurchargeForTerm(const AmerBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PAYMENT.SURCHARGEFORTERM", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPaymentRater::rateBrokerageForTerm(const AmerBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PAYMENT.BROKERAGEFORTERM", 0.95);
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

double AmerBrokerPaymentRater::rateDiscountForTerm(const AmerBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PAYMENT.DISCOUNTFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
