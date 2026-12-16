// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerRenewalRater::AmerBrokerRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker renewal");
    }
}

double AmerBrokerRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerRenewalRater::baseRate(const AmerBrokerRenewalInput& in) const {
    const double rate = lookup("AMER_BROKER_RENEWAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerBrokerRenewalRater::validate(const AmerBrokerRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double AmerBrokerRenewalRater::rateDiscountForTerm(const AmerBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RENEWAL.DISCOUNTFORTERM", 1.25);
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

double AmerBrokerRenewalRater::rateSurchargeForTerm(const AmerBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RENEWAL.SURCHARGEFORTERM", 1.25);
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

double AmerBrokerRenewalRater::rateSurchargeByRoute(const AmerBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RENEWAL.SURCHARGEBYROUTE", 1.10);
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

double AmerBrokerRenewalRater::rateReserveByRoute(const AmerBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RENEWAL.RESERVEBYROUTE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerRenewalRater::rateDiscountByAge(const AmerBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RENEWAL.DISCOUNTBYAGE", 0.85);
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

double AmerBrokerRenewalRater::rateLevyByAge(const AmerBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RENEWAL.LEVYBYAGE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerRenewalRater::rateLoadingForPeril(const AmerBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RENEWAL.LOADINGFORPERIL", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerRenewalRater::rateLevy(const AmerBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RENEWAL.LEVY", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
