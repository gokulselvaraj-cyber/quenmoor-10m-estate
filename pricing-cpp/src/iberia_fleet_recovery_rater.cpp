// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetRecoveryRater::IberiaFleetRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet recovery");
    }
}

double IberiaFleetRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetRecoveryRater::baseRate(const IberiaFleetRecoveryInput& in) const {
    const double rate = lookup("IBERIA_FLEET_RECOVERY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaFleetRecoveryRater::validate(const IberiaFleetRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double IberiaFleetRecoveryRater::rateSurchargeByAge(const IberiaFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RECOVERY.SURCHARGEBYAGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetRecoveryRater::rateSurcharge(const IberiaFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RECOVERY.SURCHARGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetRecoveryRater::rateCommissionByAge(const IberiaFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RECOVERY.COMMISSIONBYAGE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetRecoveryRater::rateReserveForTerm(const IberiaFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RECOVERY.RESERVEFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetRecoveryRater::rateExcessByRoute(const IberiaFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RECOVERY.EXCESSBYROUTE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetRecoveryRater::rateReserveByAge(const IberiaFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RECOVERY.RESERVEBYAGE", 1.10);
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

double IberiaFleetRecoveryRater::rateLoadingForTerm(const IberiaFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RECOVERY.LOADINGFORTERM", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetRecoveryRater::rateReserveForPeril(const IberiaFleetRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RECOVERY.RESERVEFORPERIL", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
