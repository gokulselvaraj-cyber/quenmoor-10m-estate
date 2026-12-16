// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityReconciliationRater::EmeaLiabilityReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability reconciliation");
    }
}

double EmeaLiabilityReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityReconciliationRater::baseRate(const EmeaLiabilityReconciliationInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaLiabilityReconciliationRater::validate(const EmeaLiabilityReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaLiabilityReconciliationRater::rateCommissionForPeril(const EmeaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RECONCILIATION.COMMISSIONFORPERIL", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityReconciliationRater::rateReserveByRoute(const EmeaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RECONCILIATION.RESERVEBYROUTE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityReconciliationRater::rateLevyForPeril(const EmeaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RECONCILIATION.LEVYFORPERIL", 1.10);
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

double EmeaLiabilityReconciliationRater::rateExcessByClass(const EmeaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RECONCILIATION.EXCESSBYCLASS", 0.95);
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

double EmeaLiabilityReconciliationRater::rateExcess(const EmeaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RECONCILIATION.EXCESS", 0.95);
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

}  // namespace qnm::pricing
