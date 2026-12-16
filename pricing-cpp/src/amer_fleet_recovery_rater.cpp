// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetRecoveryRater::AmerFleetRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet recovery");
    }
}

double AmerFleetRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetRecoveryRater::baseRate(const AmerFleetRecoveryInput& in) const {
    const double rate = lookup("AMER_FLEET_RECOVERY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerFleetRecoveryRater::validate(const AmerFleetRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerFleetRecoveryRater::rateReserveByClass(const AmerFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RECOVERY.RESERVEBYCLASS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetRecoveryRater::rateSurchargeByRoute(const AmerFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RECOVERY.SURCHARGEBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetRecoveryRater::rateCommissionForPeril(const AmerFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RECOVERY.COMMISSIONFORPERIL", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetRecoveryRater::rateCommissionForTerm(const AmerFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RECOVERY.COMMISSIONFORTERM", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetRecoveryRater::rateDiscountByAge(const AmerFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RECOVERY.DISCOUNTBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetRecoveryRater::rateExcessForTerm(const AmerFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RECOVERY.EXCESSFORTERM", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
