// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectReconciliationRater::NordicProjectReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project reconciliation");
    }
}

double NordicProjectReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectReconciliationRater::baseRate(const NordicProjectReconciliationInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_RECONCILIATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicProjectReconciliationRater::validate(const NordicProjectReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicProjectReconciliationRater::rateBrokerageForPeril(const NordicProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECONCILIATION.BROKERAGEFORPERIL", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectReconciliationRater::rateSurchargeForTerm(const NordicProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECONCILIATION.SURCHARGEFORTERM", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectReconciliationRater::rateReserveByRoute(const NordicProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECONCILIATION.RESERVEBYROUTE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectReconciliationRater::rateCommissionByClass(const NordicProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECONCILIATION.COMMISSIONBYCLASS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectReconciliationRater::rateLevyByClass(const NordicProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECONCILIATION.LEVYBYCLASS", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
