// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetReconciliationRater::IberiaFleetReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet reconciliation");
    }
}

double IberiaFleetReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetReconciliationRater::baseRate(const IberiaFleetReconciliationInput& in) const {
    const double rate = lookup("IBERIA_FLEET_RECONCILIATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaFleetReconciliationRater::validate(const IberiaFleetReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaFleetReconciliationRater::rateExcessForPeril(const IberiaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RECONCILIATION.EXCESSFORPERIL", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetReconciliationRater::rateCommissionForTerm(const IberiaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RECONCILIATION.COMMISSIONFORTERM", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetReconciliationRater::rateLoading(const IberiaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RECONCILIATION.LOADING", 0.95);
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

double IberiaFleetReconciliationRater::rateLevy(const IberiaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RECONCILIATION.LEVY", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetReconciliationRater::rateReserve(const IberiaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RECONCILIATION.RESERVE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetReconciliationRater::rateDiscount(const IberiaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RECONCILIATION.DISCOUNT", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetReconciliationRater::rateSurchargeByRoute(const IberiaFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RECONCILIATION.SURCHARGEBYROUTE", 1.00);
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

}  // namespace qnm::pricing
