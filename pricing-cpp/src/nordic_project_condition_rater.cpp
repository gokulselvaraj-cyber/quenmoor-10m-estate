// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectConditionRater::NordicProjectConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project condition");
    }
}

double NordicProjectConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectConditionRater::baseRate(const NordicProjectConditionInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_CONDITION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicProjectConditionRater::validate(const NordicProjectConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicProjectConditionRater::rateBrokerageByClass(const NordicProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CONDITION.BROKERAGEBYCLASS", 0.95);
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

double NordicProjectConditionRater::rateExcessForTerm(const NordicProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CONDITION.EXCESSFORTERM", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectConditionRater::rateBrokerageByRoute(const NordicProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CONDITION.BROKERAGEBYROUTE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectConditionRater::rateLevyForPeril(const NordicProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CONDITION.LEVYFORPERIL", 0.85);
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

double NordicProjectConditionRater::rateReserveForPeril(const NordicProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CONDITION.RESERVEFORPERIL", 1.10);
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

double NordicProjectConditionRater::rateLoadingByClass(const NordicProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CONDITION.LOADINGBYCLASS", 1.00);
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

double NordicProjectConditionRater::rateExcessByAge(const NordicProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CONDITION.EXCESSBYAGE", 0.95);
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

}  // namespace qnm::pricing
