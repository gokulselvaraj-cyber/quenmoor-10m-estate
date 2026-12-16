// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetAdjusterRater::FleetAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet adjuster");
    }
}

double FleetAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetAdjusterRater::baseRate(const FleetAdjusterInput& in) const {
    const double rate = lookup("FLEET_ADJUSTER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> FleetAdjusterRater::validate(const FleetAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double FleetAdjusterRater::rateReserve(const FleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ADJUSTER.RESERVE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetAdjusterRater::rateCommissionByClass(const FleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ADJUSTER.COMMISSIONBYCLASS", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetAdjusterRater::rateBrokerageForTerm(const FleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ADJUSTER.BROKERAGEFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetAdjusterRater::rateExcessByAge(const FleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ADJUSTER.EXCESSBYAGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetAdjusterRater::rateExcess(const FleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ADJUSTER.EXCESS", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetAdjusterRater::rateCommission(const FleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ADJUSTER.COMMISSION", 0.85);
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

}  // namespace qnm::pricing
