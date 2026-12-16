// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitReconciliationRater::IberiaTransitReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit reconciliation");
    }
}

double IberiaTransitReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitReconciliationRater::baseRate(const IberiaTransitReconciliationInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_RECONCILIATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaTransitReconciliationRater::validate(const IberiaTransitReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double IberiaTransitReconciliationRater::rateSurchargeForPeril(const IberiaTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RECONCILIATION.SURCHARGEFORPERIL", 0.95);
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

double IberiaTransitReconciliationRater::rateCommissionByRoute(const IberiaTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RECONCILIATION.COMMISSIONBYROUTE", 1.10);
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

double IberiaTransitReconciliationRater::rateDiscountForPeril(const IberiaTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RECONCILIATION.DISCOUNTFORPERIL", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitReconciliationRater::rateReserve(const IberiaTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RECONCILIATION.RESERVE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitReconciliationRater::rateBrokerageForPeril(const IberiaTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RECONCILIATION.BROKERAGEFORPERIL", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
