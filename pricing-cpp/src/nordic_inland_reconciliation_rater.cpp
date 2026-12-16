// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandReconciliationRater::NordicInlandReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland reconciliation");
    }
}

double NordicInlandReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandReconciliationRater::baseRate(const NordicInlandReconciliationInput& in) const {
    const double rate = lookup("NORDIC_INLAND_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicInlandReconciliationRater::validate(const NordicInlandReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double NordicInlandReconciliationRater::rateLevy(const NordicInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RECONCILIATION.LEVY", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandReconciliationRater::rateLevyByClass(const NordicInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RECONCILIATION.LEVYBYCLASS", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandReconciliationRater::rateReserve(const NordicInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RECONCILIATION.RESERVE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandReconciliationRater::rateReserveByClass(const NordicInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RECONCILIATION.RESERVEBYCLASS", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandReconciliationRater::rateBrokerage(const NordicInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RECONCILIATION.BROKERAGE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
