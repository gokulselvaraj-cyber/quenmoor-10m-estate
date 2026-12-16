// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerConditionRater::GulfBrokerConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker condition");
    }
}

double GulfBrokerConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerConditionRater::baseRate(const GulfBrokerConditionInput& in) const {
    const double rate = lookup("GULF_BROKER_CONDITION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfBrokerConditionRater::validate(const GulfBrokerConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double GulfBrokerConditionRater::rateExcessByAge(const GulfBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONDITION.EXCESSBYAGE", 1.00);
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

double GulfBrokerConditionRater::rateReserveByClass(const GulfBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONDITION.RESERVEBYCLASS", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerConditionRater::rateBrokerageByAge(const GulfBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONDITION.BROKERAGEBYAGE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerConditionRater::rateReserveForPeril(const GulfBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONDITION.RESERVEFORPERIL", 1.10);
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

double GulfBrokerConditionRater::rateLevyByClass(const GulfBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONDITION.LEVYBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerConditionRater::rateDiscountForPeril(const GulfBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONDITION.DISCOUNTFORPERIL", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerConditionRater::rateLoadingByRoute(const GulfBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONDITION.LOADINGBYROUTE", 1.00);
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

double GulfBrokerConditionRater::rateDiscountForTerm(const GulfBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONDITION.DISCOUNTFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerConditionRater::rateLoadingForTerm(const GulfBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONDITION.LOADINGFORTERM", 1.10);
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

double GulfBrokerConditionRater::rateLoadingByClass(const GulfBrokerConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONDITION.LOADINGBYCLASS", 1.00);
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
