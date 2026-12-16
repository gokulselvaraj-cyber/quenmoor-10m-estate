// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitConditionRater::EmeaTransitConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit condition");
    }
}

double EmeaTransitConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitConditionRater::baseRate(const EmeaTransitConditionInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_CONDITION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaTransitConditionRater::validate(const EmeaTransitConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaTransitConditionRater::rateLoadingByAge(const EmeaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONDITION.LOADINGBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitConditionRater::rateDiscountByRoute(const EmeaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONDITION.DISCOUNTBYROUTE", 0.95);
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

double EmeaTransitConditionRater::rateLevyForTerm(const EmeaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONDITION.LEVYFORTERM", 0.95);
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

double EmeaTransitConditionRater::rateExcess(const EmeaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONDITION.EXCESS", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitConditionRater::rateDiscountByClass(const EmeaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONDITION.DISCOUNTBYCLASS", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitConditionRater::rateDiscount(const EmeaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONDITION.DISCOUNT", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitConditionRater::rateReserveByClass(const EmeaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONDITION.RESERVEBYCLASS", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitConditionRater::rateCommission(const EmeaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONDITION.COMMISSION", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitConditionRater::rateExcessByAge(const EmeaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONDITION.EXCESSBYAGE", 0.95);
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

double EmeaTransitConditionRater::rateReserveByRoute(const EmeaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONDITION.RESERVEBYROUTE", 1.25);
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

double EmeaTransitConditionRater::rateBrokerageByRoute(const EmeaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONDITION.BROKERAGEBYROUTE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitConditionRater::rateReserveByAge(const EmeaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONDITION.RESERVEBYAGE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitConditionRater::rateSurchargeForPeril(const EmeaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONDITION.SURCHARGEFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
