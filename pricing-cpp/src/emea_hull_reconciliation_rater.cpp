// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullReconciliationRater::EmeaHullReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull reconciliation");
    }
}

double EmeaHullReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullReconciliationRater::baseRate(const EmeaHullReconciliationInput& in) const {
    const double rate = lookup("EMEA_HULL_RECONCILIATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaHullReconciliationRater::validate(const EmeaHullReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaHullReconciliationRater::rateBrokerageByAge(const EmeaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECONCILIATION.BROKERAGEBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullReconciliationRater::rateCommission(const EmeaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECONCILIATION.COMMISSION", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullReconciliationRater::rateReserveByClass(const EmeaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECONCILIATION.RESERVEBYCLASS", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullReconciliationRater::rateSurchargeForTerm(const EmeaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECONCILIATION.SURCHARGEFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullReconciliationRater::rateLevyByClass(const EmeaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECONCILIATION.LEVYBYCLASS", 1.00);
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

double EmeaHullReconciliationRater::rateDiscountByClass(const EmeaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECONCILIATION.DISCOUNTBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullReconciliationRater::rateLevyByRoute(const EmeaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECONCILIATION.LEVYBYROUTE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
