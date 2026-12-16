// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoReconciliationRater::AmerCargoReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo reconciliation");
    }
}

double AmerCargoReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoReconciliationRater::baseRate(const AmerCargoReconciliationInput& in) const {
    const double rate = lookup("AMER_CARGO_RECONCILIATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerCargoReconciliationRater::validate(const AmerCargoReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerCargoReconciliationRater::rateDiscountByClass(const AmerCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_RECONCILIATION.DISCOUNTBYCLASS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoReconciliationRater::rateCommission(const AmerCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_RECONCILIATION.COMMISSION", 0.95);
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

double AmerCargoReconciliationRater::rateLevyForPeril(const AmerCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_RECONCILIATION.LEVYFORPERIL", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoReconciliationRater::rateLevyByRoute(const AmerCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_RECONCILIATION.LEVYBYROUTE", 0.85);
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

double AmerCargoReconciliationRater::rateExcessByRoute(const AmerCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_RECONCILIATION.EXCESSBYROUTE", 1.00);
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

double AmerCargoReconciliationRater::rateLoading(const AmerCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_RECONCILIATION.LOADING", 0.85);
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

double AmerCargoReconciliationRater::rateReserveByRoute(const AmerCargoReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_RECONCILIATION.RESERVEBYROUTE", 1.25);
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

}  // namespace qnm::pricing
