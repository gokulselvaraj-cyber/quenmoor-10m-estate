// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectReconciliationRater::ProjectReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project reconciliation");
    }
}

double ProjectReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectReconciliationRater::baseRate(const ProjectReconciliationInput& in) const {
    const double rate = lookup("PROJECT_RECONCILIATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ProjectReconciliationRater::validate(const ProjectReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ProjectReconciliationRater::rateSurchargeForPeril(const ProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECONCILIATION.SURCHARGEFORPERIL", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReconciliationRater::rateCommissionForPeril(const ProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECONCILIATION.COMMISSIONFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReconciliationRater::rateDiscountByClass(const ProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECONCILIATION.DISCOUNTBYCLASS", 0.85);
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

double ProjectReconciliationRater::rateExcessForPeril(const ProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECONCILIATION.EXCESSFORPERIL", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReconciliationRater::rateReserveForTerm(const ProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECONCILIATION.RESERVEFORTERM", 0.95);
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

double ProjectReconciliationRater::rateLevyForTerm(const ProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECONCILIATION.LEVYFORTERM", 0.85);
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

double ProjectReconciliationRater::rateCommissionForTerm(const ProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECONCILIATION.COMMISSIONFORTERM", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReconciliationRater::rateSurchargeForTerm(const ProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECONCILIATION.SURCHARGEFORTERM", 1.10);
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

double ProjectReconciliationRater::rateLoading(const ProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECONCILIATION.LOADING", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReconciliationRater::rateLevyForPeril(const ProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RECONCILIATION.LEVYFORPERIL", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
