// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitReconciliationRater::NordicTransitReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit reconciliation");
    }
}

double NordicTransitReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitReconciliationRater::baseRate(const NordicTransitReconciliationInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_RECONCILIATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicTransitReconciliationRater::validate(const NordicTransitReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicTransitReconciliationRater::rateLoading(const NordicTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RECONCILIATION.LOADING", 1.00);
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

double NordicTransitReconciliationRater::rateDiscount(const NordicTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RECONCILIATION.DISCOUNT", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitReconciliationRater::rateCommissionByClass(const NordicTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RECONCILIATION.COMMISSIONBYCLASS", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitReconciliationRater::rateBrokerageByAge(const NordicTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RECONCILIATION.BROKERAGEBYAGE", 0.85);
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

double NordicTransitReconciliationRater::rateDiscountForPeril(const NordicTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RECONCILIATION.DISCOUNTFORPERIL", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
