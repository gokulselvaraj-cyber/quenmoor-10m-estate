// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceReconciliationRater::EmeaReinsuranceReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance reconciliation");
    }
}

double EmeaReinsuranceReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceReconciliationRater::baseRate(const EmeaReinsuranceReconciliationInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_RECONCILIATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceReconciliationRater::validate(const EmeaReinsuranceReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaReinsuranceReconciliationRater::rateBrokerageByRoute(const EmeaReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RECONCILIATION.BROKERAGEBYROUTE", 1.00);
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

double EmeaReinsuranceReconciliationRater::rateSurchargeForTerm(const EmeaReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RECONCILIATION.SURCHARGEFORTERM", 1.25);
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

double EmeaReinsuranceReconciliationRater::rateLevyByAge(const EmeaReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RECONCILIATION.LEVYBYAGE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceReconciliationRater::rateReserve(const EmeaReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RECONCILIATION.RESERVE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
