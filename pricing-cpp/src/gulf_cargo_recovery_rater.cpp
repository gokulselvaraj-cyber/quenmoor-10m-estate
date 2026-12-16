// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoRecoveryRater::GulfCargoRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo recovery");
    }
}

double GulfCargoRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoRecoveryRater::baseRate(const GulfCargoRecoveryInput& in) const {
    const double rate = lookup("GULF_CARGO_RECOVERY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfCargoRecoveryRater::validate(const GulfCargoRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double GulfCargoRecoveryRater::rateLevyForTerm(const GulfCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECOVERY.LEVYFORTERM", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoRecoveryRater::rateSurchargeForPeril(const GulfCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECOVERY.SURCHARGEFORPERIL", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoRecoveryRater::rateExcessByRoute(const GulfCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECOVERY.EXCESSBYROUTE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoRecoveryRater::rateBrokerageByClass(const GulfCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECOVERY.BROKERAGEBYCLASS", 0.95);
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

double GulfCargoRecoveryRater::rateLevyByClass(const GulfCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECOVERY.LEVYBYCLASS", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoRecoveryRater::rateLoadingByRoute(const GulfCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECOVERY.LOADINGBYROUTE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoRecoveryRater::rateDiscountByClass(const GulfCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECOVERY.DISCOUNTBYCLASS", 1.25);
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

double GulfCargoRecoveryRater::rateSurcharge(const GulfCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECOVERY.SURCHARGE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoRecoveryRater::rateCommissionForPeril(const GulfCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECOVERY.COMMISSIONFORPERIL", 1.00);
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

double GulfCargoRecoveryRater::rateCommissionForTerm(const GulfCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_RECOVERY.COMMISSIONFORTERM", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
