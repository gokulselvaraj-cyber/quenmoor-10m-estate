// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineVesselRater::AmerMarineVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine vessel");
    }
}

double AmerMarineVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineVesselRater::baseRate(const AmerMarineVesselInput& in) const {
    const double rate = lookup("AMER_MARINE_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerMarineVesselRater::validate(const AmerMarineVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerMarineVesselRater::rateReserveByAge(const AmerMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_VESSEL.RESERVEBYAGE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineVesselRater::rateDiscountByRoute(const AmerMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_VESSEL.DISCOUNTBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineVesselRater::rateDiscountForTerm(const AmerMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_VESSEL.DISCOUNTFORTERM", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineVesselRater::rateLoadingByClass(const AmerMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_VESSEL.LOADINGBYCLASS", 1.00);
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

double AmerMarineVesselRater::rateExcessByRoute(const AmerMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_VESSEL.EXCESSBYROUTE", 1.10);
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

}  // namespace qnm::pricing
