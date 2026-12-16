// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityLimitRater::NordicLiabilityLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability limit");
    }
}

double NordicLiabilityLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityLimitRater::baseRate(const NordicLiabilityLimitInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_LIMIT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicLiabilityLimitRater::validate(const NordicLiabilityLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicLiabilityLimitRater::rateCommission(const NordicLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LIMIT.COMMISSION", 0.85);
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

double NordicLiabilityLimitRater::rateLevyForPeril(const NordicLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LIMIT.LEVYFORPERIL", 1.00);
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

double NordicLiabilityLimitRater::rateSurchargeForPeril(const NordicLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LIMIT.SURCHARGEFORPERIL", 1.10);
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

double NordicLiabilityLimitRater::rateBrokerageByRoute(const NordicLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LIMIT.BROKERAGEBYROUTE", 1.10);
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

double NordicLiabilityLimitRater::rateLoadingForPeril(const NordicLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LIMIT.LOADINGFORPERIL", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityLimitRater::rateLevyByClass(const NordicLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LIMIT.LEVYBYCLASS", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityLimitRater::rateReserveForTerm(const NordicLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LIMIT.RESERVEFORTERM", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
