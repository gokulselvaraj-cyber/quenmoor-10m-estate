// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitReconciliationRater::ApacTransitReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit reconciliation");
    }
}

double ApacTransitReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitReconciliationRater::baseRate(const ApacTransitReconciliationInput& in) const {
    const double rate = lookup("APAC_TRANSIT_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacTransitReconciliationRater::validate(const ApacTransitReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacTransitReconciliationRater::rateReserveByRoute(const ApacTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RECONCILIATION.RESERVEBYROUTE", 0.85);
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

double ApacTransitReconciliationRater::rateLoadingForTerm(const ApacTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RECONCILIATION.LOADINGFORTERM", 1.25);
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

double ApacTransitReconciliationRater::rateExcessByClass(const ApacTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RECONCILIATION.EXCESSBYCLASS", 1.25);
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

double ApacTransitReconciliationRater::rateBrokerageForPeril(const ApacTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RECONCILIATION.BROKERAGEFORPERIL", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitReconciliationRater::rateLevyForPeril(const ApacTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RECONCILIATION.LEVYFORPERIL", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
