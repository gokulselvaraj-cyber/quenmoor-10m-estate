// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetReconciliationRater::FleetReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet reconciliation");
    }
}

double FleetReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetReconciliationRater::baseRate(const FleetReconciliationInput& in) const {
    const double rate = lookup("FLEET_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> FleetReconciliationRater::validate(const FleetReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double FleetReconciliationRater::rateBrokerageForTerm(const FleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RECONCILIATION.BROKERAGEFORTERM", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetReconciliationRater::rateLevyForTerm(const FleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RECONCILIATION.LEVYFORTERM", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetReconciliationRater::rateReserveByClass(const FleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RECONCILIATION.RESERVEBYCLASS", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetReconciliationRater::rateReserve(const FleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RECONCILIATION.RESERVE", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
