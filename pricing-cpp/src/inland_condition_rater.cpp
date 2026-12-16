// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandConditionRater::InlandConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland condition");
    }
}

double InlandConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandConditionRater::baseRate(const InlandConditionInput& in) const {
    const double rate = lookup("INLAND_CONDITION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> InlandConditionRater::validate(const InlandConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double InlandConditionRater::rateBrokerageByClass(const InlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CONDITION.BROKERAGEBYCLASS", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandConditionRater::rateSurchargeByClass(const InlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CONDITION.SURCHARGEBYCLASS", 1.10);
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

double InlandConditionRater::rateLoading(const InlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CONDITION.LOADING", 1.00);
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

double InlandConditionRater::rateDiscountByClass(const InlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CONDITION.DISCOUNTBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandConditionRater::rateLoadingByAge(const InlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CONDITION.LOADINGBYAGE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandConditionRater::rateLevyByAge(const InlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CONDITION.LEVYBYAGE", 0.85);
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

double InlandConditionRater::rateReserveByRoute(const InlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CONDITION.RESERVEBYROUTE", 0.95);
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

double InlandConditionRater::rateLevy(const InlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CONDITION.LEVY", 1.00);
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

}  // namespace qnm::pricing
