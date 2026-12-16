// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitConditionRater::AmerTransitConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit condition");
    }
}

double AmerTransitConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitConditionRater::baseRate(const AmerTransitConditionInput& in) const {
    const double rate = lookup("AMER_TRANSIT_CONDITION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerTransitConditionRater::validate(const AmerTransitConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double AmerTransitConditionRater::rateLevyByClass(const AmerTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONDITION.LEVYBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitConditionRater::rateDiscountForPeril(const AmerTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONDITION.DISCOUNTFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitConditionRater::rateLoadingByAge(const AmerTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONDITION.LOADINGBYAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitConditionRater::rateLevyByAge(const AmerTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONDITION.LEVYBYAGE", 0.85);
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

double AmerTransitConditionRater::rateReserve(const AmerTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONDITION.RESERVE", 0.85);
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

double AmerTransitConditionRater::rateExcessForPeril(const AmerTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONDITION.EXCESSFORPERIL", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitConditionRater::rateLevyForPeril(const AmerTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONDITION.LEVYFORPERIL", 0.85);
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

double AmerTransitConditionRater::rateBrokerageForTerm(const AmerTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONDITION.BROKERAGEFORTERM", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitConditionRater::rateReserveByClass(const AmerTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONDITION.RESERVEBYCLASS", 1.10);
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

double AmerTransitConditionRater::rateCommission(const AmerTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONDITION.COMMISSION", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitConditionRater::rateExcessByAge(const AmerTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONDITION.EXCESSBYAGE", 1.00);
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

double AmerTransitConditionRater::rateReserveByAge(const AmerTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONDITION.RESERVEBYAGE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitConditionRater::rateDiscountForTerm(const AmerTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONDITION.DISCOUNTFORTERM", 0.85);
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

}  // namespace qnm::pricing
