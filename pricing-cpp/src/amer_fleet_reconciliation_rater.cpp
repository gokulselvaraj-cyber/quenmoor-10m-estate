// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetReconciliationRater::AmerFleetReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet reconciliation");
    }
}

double AmerFleetReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetReconciliationRater::baseRate(const AmerFleetReconciliationInput& in) const {
    const double rate = lookup("AMER_FLEET_RECONCILIATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerFleetReconciliationRater::validate(const AmerFleetReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerFleetReconciliationRater::rateExcessByAge(const AmerFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RECONCILIATION.EXCESSBYAGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetReconciliationRater::rateBrokerage(const AmerFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RECONCILIATION.BROKERAGE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetReconciliationRater::rateBrokerageByClass(const AmerFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RECONCILIATION.BROKERAGEBYCLASS", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetReconciliationRater::rateDiscountByRoute(const AmerFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RECONCILIATION.DISCOUNTBYROUTE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetReconciliationRater::rateLoadingForPeril(const AmerFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RECONCILIATION.LOADINGFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetReconciliationRater::rateLevyForTerm(const AmerFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RECONCILIATION.LEVYFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
