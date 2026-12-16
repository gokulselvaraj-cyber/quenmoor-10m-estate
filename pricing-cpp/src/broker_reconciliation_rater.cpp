// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerReconciliationRater::BrokerReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker reconciliation");
    }
}

double BrokerReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerReconciliationRater::baseRate(const BrokerReconciliationInput& in) const {
    const double rate = lookup("BROKER_RECONCILIATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> BrokerReconciliationRater::validate(const BrokerReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double BrokerReconciliationRater::rateCommissionForTerm(const BrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECONCILIATION.COMMISSIONFORTERM", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReconciliationRater::rateLoadingForPeril(const BrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECONCILIATION.LOADINGFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReconciliationRater::rateLevyForTerm(const BrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECONCILIATION.LEVYFORTERM", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReconciliationRater::rateBrokerage(const BrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECONCILIATION.BROKERAGE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReconciliationRater::rateLoadingForTerm(const BrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECONCILIATION.LOADINGFORTERM", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReconciliationRater::rateExcessByAge(const BrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECONCILIATION.EXCESSBYAGE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
