// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerBinderRater::GulfBrokerBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker binder");
    }
}

double GulfBrokerBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerBinderRater::baseRate(const GulfBrokerBinderInput& in) const {
    const double rate = lookup("GULF_BROKER_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfBrokerBinderRater::validate(const GulfBrokerBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double GulfBrokerBinderRater::rateDiscountByClass(const GulfBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_BINDER.DISCOUNTBYCLASS", 1.10);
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

double GulfBrokerBinderRater::rateBrokerage(const GulfBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_BINDER.BROKERAGE", 1.25);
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

double GulfBrokerBinderRater::rateReserve(const GulfBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_BINDER.RESERVE", 0.95);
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

double GulfBrokerBinderRater::rateCommissionByAge(const GulfBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_BINDER.COMMISSIONBYAGE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerBinderRater::rateDiscountForPeril(const GulfBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_BINDER.DISCOUNTFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerBinderRater::rateLevyByClass(const GulfBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_BINDER.LEVYBYCLASS", 0.95);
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

double GulfBrokerBinderRater::rateCommissionByClass(const GulfBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_BINDER.COMMISSIONBYCLASS", 1.10);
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

double GulfBrokerBinderRater::rateDiscountByRoute(const GulfBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_BINDER.DISCOUNTBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
