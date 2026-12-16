// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerConditionRater::NordicBrokerConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker condition");
    }
}

double NordicBrokerConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerConditionRater::baseRate(const NordicBrokerConditionInput& in) const {
    const double rate = lookup("NORDIC_BROKER_CONDITION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicBrokerConditionRater::validate(const NordicBrokerConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicBrokerConditionRater::rateExcess(const NordicBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CONDITION.EXCESS", 1.00);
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

double NordicBrokerConditionRater::rateLevyByRoute(const NordicBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CONDITION.LEVYBYROUTE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerConditionRater::rateLoadingByClass(const NordicBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CONDITION.LOADINGBYCLASS", 1.10);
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

double NordicBrokerConditionRater::rateExcessByClass(const NordicBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CONDITION.EXCESSBYCLASS", 1.25);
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

double NordicBrokerConditionRater::rateBrokerageForTerm(const NordicBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CONDITION.BROKERAGEFORTERM", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerConditionRater::rateDiscountByAge(const NordicBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CONDITION.DISCOUNTBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerConditionRater::rateDiscount(const NordicBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CONDITION.DISCOUNT", 1.25);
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

double NordicBrokerConditionRater::rateCommissionByClass(const NordicBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CONDITION.COMMISSIONBYCLASS", 0.95);
    if (in.priority > 50000) {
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
