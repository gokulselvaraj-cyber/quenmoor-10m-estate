// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineReconciliationRater::EmeaMarineReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine reconciliation");
    }
}

double EmeaMarineReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineReconciliationRater::baseRate(const EmeaMarineReconciliationInput& in) const {
    const double rate = lookup("EMEA_MARINE_RECONCILIATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaMarineReconciliationRater::validate(const EmeaMarineReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaMarineReconciliationRater::rateLevy(const EmeaMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RECONCILIATION.LEVY", 0.85);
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

double EmeaMarineReconciliationRater::rateCommissionByClass(const EmeaMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RECONCILIATION.COMMISSIONBYCLASS", 0.95);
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

double EmeaMarineReconciliationRater::rateReserveForTerm(const EmeaMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RECONCILIATION.RESERVEFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineReconciliationRater::rateBrokerageByRoute(const EmeaMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RECONCILIATION.BROKERAGEBYROUTE", 0.95);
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

double EmeaMarineReconciliationRater::rateSurchargeByClass(const EmeaMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RECONCILIATION.SURCHARGEBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineReconciliationRater::rateSurchargeByAge(const EmeaMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RECONCILIATION.SURCHARGEBYAGE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineReconciliationRater::rateBrokerageForTerm(const EmeaMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RECONCILIATION.BROKERAGEFORTERM", 0.85);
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

double EmeaMarineReconciliationRater::rateLoadingByRoute(const EmeaMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RECONCILIATION.LOADINGBYROUTE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
