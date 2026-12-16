// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerReconciliationRater::EmeaBrokerReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker reconciliation");
    }
}

double EmeaBrokerReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerReconciliationRater::baseRate(const EmeaBrokerReconciliationInput& in) const {
    const double rate = lookup("EMEA_BROKER_RECONCILIATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaBrokerReconciliationRater::validate(const EmeaBrokerReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double EmeaBrokerReconciliationRater::rateCommission(const EmeaBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECONCILIATION.COMMISSION", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReconciliationRater::rateBrokerageForPeril(const EmeaBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECONCILIATION.BROKERAGEFORPERIL", 0.95);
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

double EmeaBrokerReconciliationRater::rateReserve(const EmeaBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECONCILIATION.RESERVE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReconciliationRater::rateLevyByRoute(const EmeaBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECONCILIATION.LEVYBYROUTE", 1.10);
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

double EmeaBrokerReconciliationRater::rateLevyForPeril(const EmeaBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECONCILIATION.LEVYFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReconciliationRater::rateDiscount(const EmeaBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RECONCILIATION.DISCOUNT", 0.85);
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

}  // namespace qnm::pricing
