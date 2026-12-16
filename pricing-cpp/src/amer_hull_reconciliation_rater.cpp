// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullReconciliationRater::AmerHullReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull reconciliation");
    }
}

double AmerHullReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullReconciliationRater::baseRate(const AmerHullReconciliationInput& in) const {
    const double rate = lookup("AMER_HULL_RECONCILIATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerHullReconciliationRater::validate(const AmerHullReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerHullReconciliationRater::rateBrokerage(const AmerHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RECONCILIATION.BROKERAGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullReconciliationRater::rateExcessForTerm(const AmerHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RECONCILIATION.EXCESSFORTERM", 1.00);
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

double AmerHullReconciliationRater::rateReserveForPeril(const AmerHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RECONCILIATION.RESERVEFORPERIL", 0.95);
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

double AmerHullReconciliationRater::rateCommissionForTerm(const AmerHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RECONCILIATION.COMMISSIONFORTERM", 1.25);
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

double AmerHullReconciliationRater::rateDiscountByAge(const AmerHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RECONCILIATION.DISCOUNTBYAGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullReconciliationRater::rateSurcharge(const AmerHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RECONCILIATION.SURCHARGE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullReconciliationRater::rateExcessByRoute(const AmerHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RECONCILIATION.EXCESSBYROUTE", 1.10);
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

double AmerHullReconciliationRater::rateCommissionByAge(const AmerHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RECONCILIATION.COMMISSIONBYAGE", 1.10);
    if (in.quantity > 25000000) {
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
