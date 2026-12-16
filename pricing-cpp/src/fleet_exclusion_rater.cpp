// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetExclusionRater::FleetExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet exclusion");
    }
}

double FleetExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetExclusionRater::baseRate(const FleetExclusionInput& in) const {
    const double rate = lookup("FLEET_EXCLUSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> FleetExclusionRater::validate(const FleetExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double FleetExclusionRater::rateDiscountForTerm(const FleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_EXCLUSION.DISCOUNTFORTERM", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetExclusionRater::rateReserveForPeril(const FleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_EXCLUSION.RESERVEFORPERIL", 1.00);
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

double FleetExclusionRater::rateLevyByRoute(const FleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_EXCLUSION.LEVYBYROUTE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetExclusionRater::rateCommissionByRoute(const FleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_EXCLUSION.COMMISSIONBYROUTE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
