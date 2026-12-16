// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetRecoveryRater::FleetRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet recovery");
    }
}

double FleetRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetRecoveryRater::baseRate(const FleetRecoveryInput& in) const {
    const double rate = lookup("FLEET_RECOVERY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> FleetRecoveryRater::validate(const FleetRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double FleetRecoveryRater::rateDiscountForTerm(const FleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RECOVERY.DISCOUNTFORTERM", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRecoveryRater::rateBrokerageForPeril(const FleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RECOVERY.BROKERAGEFORPERIL", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRecoveryRater::rateCommissionByRoute(const FleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RECOVERY.COMMISSIONBYROUTE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRecoveryRater::rateCommissionByAge(const FleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RECOVERY.COMMISSIONBYAGE", 0.85);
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

double FleetRecoveryRater::rateExcessForPeril(const FleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RECOVERY.EXCESSFORPERIL", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRecoveryRater::rateCommission(const FleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RECOVERY.COMMISSION", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
