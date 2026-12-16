// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerReconciliationRater::NordicBrokerReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker reconciliation");
    }
}

double NordicBrokerReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerReconciliationRater::baseRate(const NordicBrokerReconciliationInput& in) const {
    const double rate = lookup("NORDIC_BROKER_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicBrokerReconciliationRater::validate(const NordicBrokerReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicBrokerReconciliationRater::rateLoadingByAge(const NordicBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RECONCILIATION.LOADINGBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerReconciliationRater::rateLevyForTerm(const NordicBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RECONCILIATION.LEVYFORTERM", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerReconciliationRater::rateCommissionByRoute(const NordicBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RECONCILIATION.COMMISSIONBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerReconciliationRater::rateSurcharge(const NordicBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RECONCILIATION.SURCHARGE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerReconciliationRater::rateExcessForTerm(const NordicBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RECONCILIATION.EXCESSFORTERM", 0.95);
    if (in.net_amount > 25000000) {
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
