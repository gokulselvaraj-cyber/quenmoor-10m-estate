// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerPaymentRater::ApacBrokerPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker payment");
    }
}

double ApacBrokerPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerPaymentRater::baseRate(const ApacBrokerPaymentInput& in) const {
    const double rate = lookup("APAC_BROKER_PAYMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacBrokerPaymentRater::validate(const ApacBrokerPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacBrokerPaymentRater::rateSurchargeByAge(const ApacBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PAYMENT.SURCHARGEBYAGE", 1.25);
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

double ApacBrokerPaymentRater::rateExcessForTerm(const ApacBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PAYMENT.EXCESSFORTERM", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerPaymentRater::rateExcessForPeril(const ApacBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PAYMENT.EXCESSFORPERIL", 1.25);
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

double ApacBrokerPaymentRater::rateExcessByRoute(const ApacBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PAYMENT.EXCESSBYROUTE", 0.95);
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

double ApacBrokerPaymentRater::rateBrokerage(const ApacBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PAYMENT.BROKERAGE", 1.25);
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

double ApacBrokerPaymentRater::rateLevyForTerm(const ApacBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PAYMENT.LEVYFORTERM", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerPaymentRater::rateCommissionForTerm(const ApacBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PAYMENT.COMMISSIONFORTERM", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerPaymentRater::rateReserve(const ApacBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PAYMENT.RESERVE", 1.25);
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

double ApacBrokerPaymentRater::rateLoadingForPeril(const ApacBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PAYMENT.LOADINGFORPERIL", 1.10);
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

double ApacBrokerPaymentRater::rateDiscountForPeril(const ApacBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PAYMENT.DISCOUNTFORPERIL", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerPaymentRater::rateBrokerageForTerm(const ApacBrokerPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PAYMENT.BROKERAGEFORTERM", 0.85);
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

}  // namespace qnm::pricing
