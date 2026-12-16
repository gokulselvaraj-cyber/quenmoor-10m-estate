// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullPaymentRater::ApacHullPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull payment");
    }
}

double ApacHullPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullPaymentRater::baseRate(const ApacHullPaymentInput& in) const {
    const double rate = lookup("APAC_HULL_PAYMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacHullPaymentRater::validate(const ApacHullPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacHullPaymentRater::rateLevyByRoute(const ApacHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PAYMENT.LEVYBYROUTE", 0.95);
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

double ApacHullPaymentRater::rateReserveByClass(const ApacHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PAYMENT.RESERVEBYCLASS", 1.10);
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

double ApacHullPaymentRater::rateBrokerageByClass(const ApacHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PAYMENT.BROKERAGEBYCLASS", 1.00);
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

double ApacHullPaymentRater::rateLoadingForTerm(const ApacHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PAYMENT.LOADINGFORTERM", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPaymentRater::rateExcessByAge(const ApacHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PAYMENT.EXCESSBYAGE", 0.95);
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

double ApacHullPaymentRater::rateBrokerageForTerm(const ApacHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PAYMENT.BROKERAGEFORTERM", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPaymentRater::rateLoadingByRoute(const ApacHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PAYMENT.LOADINGBYROUTE", 1.25);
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

double ApacHullPaymentRater::rateBrokerage(const ApacHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PAYMENT.BROKERAGE", 0.85);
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

}  // namespace qnm::pricing
