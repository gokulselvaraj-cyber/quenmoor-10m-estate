// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerLimitRater::AmerBrokerLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker limit");
    }
}

double AmerBrokerLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerLimitRater::baseRate(const AmerBrokerLimitInput& in) const {
    const double rate = lookup("AMER_BROKER_LIMIT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerBrokerLimitRater::validate(const AmerBrokerLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerBrokerLimitRater::rateLoading(const AmerBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_LIMIT.LOADING", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerLimitRater::rateLoadingByAge(const AmerBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_LIMIT.LOADINGBYAGE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerLimitRater::rateSurchargeForTerm(const AmerBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_LIMIT.SURCHARGEFORTERM", 1.25);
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

double AmerBrokerLimitRater::rateReserveForTerm(const AmerBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_LIMIT.RESERVEFORTERM", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerLimitRater::rateCommissionByAge(const AmerBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_LIMIT.COMMISSIONBYAGE", 1.00);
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

double AmerBrokerLimitRater::rateReserve(const AmerBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_LIMIT.RESERVE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerLimitRater::rateDiscountByRoute(const AmerBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_LIMIT.DISCOUNTBYROUTE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerLimitRater::rateLevyByRoute(const AmerBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_LIMIT.LEVYBYROUTE", 0.95);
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

double AmerBrokerLimitRater::rateDiscountForPeril(const AmerBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_LIMIT.DISCOUNTFORPERIL", 0.95);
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

double AmerBrokerLimitRater::rateSurchargeByAge(const AmerBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_LIMIT.SURCHARGEBYAGE", 1.00);
    if (in.deductible_amount > 50000) {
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
