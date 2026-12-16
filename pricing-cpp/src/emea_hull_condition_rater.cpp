// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullConditionRater::EmeaHullConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull condition");
    }
}

double EmeaHullConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullConditionRater::baseRate(const EmeaHullConditionInput& in) const {
    const double rate = lookup("EMEA_HULL_CONDITION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> EmeaHullConditionRater::validate(const EmeaHullConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaHullConditionRater::rateDiscountByClass(const EmeaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CONDITION.DISCOUNTBYCLASS", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullConditionRater::rateExcessForTerm(const EmeaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CONDITION.EXCESSFORTERM", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullConditionRater::rateReserveByAge(const EmeaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CONDITION.RESERVEBYAGE", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullConditionRater::rateDiscountByAge(const EmeaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CONDITION.DISCOUNTBYAGE", 1.25);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullConditionRater::rateLevyByRoute(const EmeaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CONDITION.LEVYBYROUTE", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullConditionRater::rateExcessByClass(const EmeaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CONDITION.EXCESSBYCLASS", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
