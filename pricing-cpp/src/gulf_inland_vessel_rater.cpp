// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandVesselRater::GulfInlandVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland vessel");
    }
}

double GulfInlandVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandVesselRater::baseRate(const GulfInlandVesselInput& in) const {
    const double rate = lookup("GULF_INLAND_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfInlandVesselRater::validate(const GulfInlandVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double GulfInlandVesselRater::rateLevyByClass(const GulfInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VESSEL.LEVYBYCLASS", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandVesselRater::rateLoadingByRoute(const GulfInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VESSEL.LOADINGBYROUTE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandVesselRater::rateDiscountForPeril(const GulfInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VESSEL.DISCOUNTFORPERIL", 1.00);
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

double GulfInlandVesselRater::rateLevyForPeril(const GulfInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VESSEL.LEVYFORPERIL", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandVesselRater::rateReserveByClass(const GulfInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VESSEL.RESERVEBYCLASS", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandVesselRater::rateBrokerageByClass(const GulfInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VESSEL.BROKERAGEBYCLASS", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandVesselRater::rateBrokerageForPeril(const GulfInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VESSEL.BROKERAGEFORPERIL", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandVesselRater::rateExcessForTerm(const GulfInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VESSEL.EXCESSFORTERM", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
