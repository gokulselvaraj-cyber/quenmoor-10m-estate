// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoRecoveryRater::IberiaCargoRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo recovery");
    }
}

double IberiaCargoRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoRecoveryRater::baseRate(const IberiaCargoRecoveryInput& in) const {
    const double rate = lookup("IBERIA_CARGO_RECOVERY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaCargoRecoveryRater::validate(const IberiaCargoRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaCargoRecoveryRater::rateExcessByAge(const IberiaCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECOVERY.EXCESSBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRecoveryRater::rateLoadingForTerm(const IberiaCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECOVERY.LOADINGFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRecoveryRater::rateBrokerage(const IberiaCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECOVERY.BROKERAGE", 1.10);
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

double IberiaCargoRecoveryRater::rateExcessByRoute(const IberiaCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECOVERY.EXCESSBYROUTE", 1.10);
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

double IberiaCargoRecoveryRater::rateReserveByClass(const IberiaCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECOVERY.RESERVEBYCLASS", 1.00);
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

double IberiaCargoRecoveryRater::rateReserveForPeril(const IberiaCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECOVERY.RESERVEFORPERIL", 1.25);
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

double IberiaCargoRecoveryRater::rateBrokerageByAge(const IberiaCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECOVERY.BROKERAGEBYAGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRecoveryRater::rateLoadingByClass(const IberiaCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RECOVERY.LOADINGBYCLASS", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
