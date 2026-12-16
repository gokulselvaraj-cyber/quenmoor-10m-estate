// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitReconciliationRater::EmeaTransitReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit reconciliation");
    }
}

double EmeaTransitReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitReconciliationRater::baseRate(const EmeaTransitReconciliationInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_RECONCILIATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaTransitReconciliationRater::validate(const EmeaTransitReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double EmeaTransitReconciliationRater::rateLoadingForTerm(const EmeaTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RECONCILIATION.LOADINGFORTERM", 0.95);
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

double EmeaTransitReconciliationRater::rateLoadingByAge(const EmeaTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RECONCILIATION.LOADINGBYAGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitReconciliationRater::rateCommission(const EmeaTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RECONCILIATION.COMMISSION", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitReconciliationRater::rateDiscountByAge(const EmeaTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RECONCILIATION.DISCOUNTBYAGE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitReconciliationRater::rateDiscount(const EmeaTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RECONCILIATION.DISCOUNT", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
