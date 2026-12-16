// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullReconciliationRater::NordicHullReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull reconciliation");
    }
}

double NordicHullReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullReconciliationRater::baseRate(const NordicHullReconciliationInput& in) const {
    const double rate = lookup("NORDIC_HULL_RECONCILIATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicHullReconciliationRater::validate(const NordicHullReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicHullReconciliationRater::rateReserveByAge(const NordicHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RECONCILIATION.RESERVEBYAGE", 0.85);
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

double NordicHullReconciliationRater::rateBrokerage(const NordicHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RECONCILIATION.BROKERAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullReconciliationRater::rateCommissionByRoute(const NordicHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RECONCILIATION.COMMISSIONBYROUTE", 0.85);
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

double NordicHullReconciliationRater::rateReserveForTerm(const NordicHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RECONCILIATION.RESERVEFORTERM", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullReconciliationRater::rateExcessByAge(const NordicHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RECONCILIATION.EXCESSBYAGE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullReconciliationRater::rateReserveByClass(const NordicHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RECONCILIATION.RESERVEBYCLASS", 1.00);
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

double NordicHullReconciliationRater::rateSurcharge(const NordicHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RECONCILIATION.SURCHARGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullReconciliationRater::rateLevy(const NordicHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RECONCILIATION.LEVY", 1.10);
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

double NordicHullReconciliationRater::rateBrokerageByRoute(const NordicHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RECONCILIATION.BROKERAGEBYROUTE", 0.85);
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

}  // namespace qnm::pricing
