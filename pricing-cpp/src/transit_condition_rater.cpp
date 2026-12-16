// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitConditionRater::TransitConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit condition");
    }
}

double TransitConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitConditionRater::baseRate(const TransitConditionInput& in) const {
    const double rate = lookup("TRANSIT_CONDITION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> TransitConditionRater::validate(const TransitConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double TransitConditionRater::rateBrokerageByClass(const TransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONDITION.BROKERAGEBYCLASS", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitConditionRater::rateLoadingByAge(const TransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONDITION.LOADINGBYAGE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitConditionRater::rateSurchargeByAge(const TransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONDITION.SURCHARGEBYAGE", 0.95);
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

double TransitConditionRater::rateLevyByRoute(const TransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONDITION.LEVYBYROUTE", 0.95);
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

double TransitConditionRater::rateDiscountForPeril(const TransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONDITION.DISCOUNTFORPERIL", 1.00);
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
