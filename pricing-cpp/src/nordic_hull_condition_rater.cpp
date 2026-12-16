// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullConditionRater::NordicHullConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull condition");
    }
}

double NordicHullConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullConditionRater::baseRate(const NordicHullConditionInput& in) const {
    const double rate = lookup("NORDIC_HULL_CONDITION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicHullConditionRater::validate(const NordicHullConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicHullConditionRater::rateLoading(const NordicHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONDITION.LOADING", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullConditionRater::rateSurchargeForPeril(const NordicHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONDITION.SURCHARGEFORPERIL", 0.95);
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

double NordicHullConditionRater::rateReserveForTerm(const NordicHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONDITION.RESERVEFORTERM", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullConditionRater::rateExcessForTerm(const NordicHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONDITION.EXCESSFORTERM", 0.95);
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

double NordicHullConditionRater::rateBrokerage(const NordicHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONDITION.BROKERAGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullConditionRater::rateDiscountForPeril(const NordicHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONDITION.DISCOUNTFORPERIL", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullConditionRater::rateLoadingByClass(const NordicHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONDITION.LOADINGBYCLASS", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullConditionRater::rateBrokerageForPeril(const NordicHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONDITION.BROKERAGEFORPERIL", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullConditionRater::rateLoadingByAge(const NordicHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONDITION.LOADINGBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullConditionRater::rateReserve(const NordicHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONDITION.RESERVE", 1.10);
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

double NordicHullConditionRater::rateExcessByRoute(const NordicHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONDITION.EXCESSBYROUTE", 0.85);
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

double NordicHullConditionRater::rateLoadingForPeril(const NordicHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONDITION.LOADINGFORPERIL", 0.85);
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

}  // namespace qnm::pricing
