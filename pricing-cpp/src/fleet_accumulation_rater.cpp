// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetAccumulationRater::FleetAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet accumulation");
    }
}

double FleetAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetAccumulationRater::baseRate(const FleetAccumulationInput& in) const {
    const double rate = lookup("FLEET_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> FleetAccumulationRater::validate(const FleetAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double FleetAccumulationRater::rateLevyByClass(const FleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ACCUMULATION.LEVYBYCLASS", 0.85);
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

double FleetAccumulationRater::rateSurchargeForPeril(const FleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ACCUMULATION.SURCHARGEFORPERIL", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetAccumulationRater::rateSurchargeByAge(const FleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ACCUMULATION.SURCHARGEBYAGE", 0.95);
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

double FleetAccumulationRater::rateReserveByClass(const FleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ACCUMULATION.RESERVEBYCLASS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
