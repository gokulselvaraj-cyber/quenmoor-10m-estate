// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectReconciliationRater::IberiaProjectReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project reconciliation");
    }
}

double IberiaProjectReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectReconciliationRater::baseRate(const IberiaProjectReconciliationInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_RECONCILIATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaProjectReconciliationRater::validate(const IberiaProjectReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaProjectReconciliationRater::rateSurchargeByRoute(const IberiaProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RECONCILIATION.SURCHARGEBYROUTE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectReconciliationRater::rateLevyForTerm(const IberiaProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RECONCILIATION.LEVYFORTERM", 0.95);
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

double IberiaProjectReconciliationRater::rateSurcharge(const IberiaProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RECONCILIATION.SURCHARGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectReconciliationRater::rateCommission(const IberiaProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RECONCILIATION.COMMISSION", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectReconciliationRater::rateExcess(const IberiaProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RECONCILIATION.EXCESS", 1.25);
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

}  // namespace qnm::pricing
