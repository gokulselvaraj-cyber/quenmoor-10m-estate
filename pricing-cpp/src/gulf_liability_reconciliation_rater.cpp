// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityReconciliationRater::GulfLiabilityReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability reconciliation");
    }
}

double GulfLiabilityReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityReconciliationRater::baseRate(const GulfLiabilityReconciliationInput& in) const {
    const double rate = lookup("GULF_LIABILITY_RECONCILIATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfLiabilityReconciliationRater::validate(const GulfLiabilityReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double GulfLiabilityReconciliationRater::rateExcessForTerm(const GulfLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RECONCILIATION.EXCESSFORTERM", 0.85);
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

double GulfLiabilityReconciliationRater::rateBrokerageForPeril(const GulfLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RECONCILIATION.BROKERAGEFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityReconciliationRater::rateCommissionByClass(const GulfLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RECONCILIATION.COMMISSIONBYCLASS", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityReconciliationRater::rateDiscountByRoute(const GulfLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RECONCILIATION.DISCOUNTBYROUTE", 1.10);
    if (in.quantity > 1000) {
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
