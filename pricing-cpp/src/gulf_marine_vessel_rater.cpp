// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineVesselRater::GulfMarineVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine vessel");
    }
}

double GulfMarineVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineVesselRater::baseRate(const GulfMarineVesselInput& in) const {
    const double rate = lookup("GULF_MARINE_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfMarineVesselRater::validate(const GulfMarineVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double GulfMarineVesselRater::rateExcessForPeril(const GulfMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_VESSEL.EXCESSFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineVesselRater::rateSurchargeByAge(const GulfMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_VESSEL.SURCHARGEBYAGE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineVesselRater::rateLevyByClass(const GulfMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_VESSEL.LEVYBYCLASS", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineVesselRater::rateReserve(const GulfMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_VESSEL.RESERVE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineVesselRater::rateBrokerage(const GulfMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_VESSEL.BROKERAGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineVesselRater::rateBrokerageForPeril(const GulfMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_VESSEL.BROKERAGEFORPERIL", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
