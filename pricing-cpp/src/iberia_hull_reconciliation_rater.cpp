// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullReconciliationRater::IberiaHullReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull reconciliation");
    }
}

double IberiaHullReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullReconciliationRater::baseRate(const IberiaHullReconciliationInput& in) const {
    const double rate = lookup("IBERIA_HULL_RECONCILIATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaHullReconciliationRater::validate(const IberiaHullReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaHullReconciliationRater::rateSurchargeByAge(const IberiaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECONCILIATION.SURCHARGEBYAGE", 1.25);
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

double IberiaHullReconciliationRater::rateReserveByRoute(const IberiaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECONCILIATION.RESERVEBYROUTE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullReconciliationRater::rateCommission(const IberiaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECONCILIATION.COMMISSION", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullReconciliationRater::rateDiscountForTerm(const IberiaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECONCILIATION.DISCOUNTFORTERM", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullReconciliationRater::rateReserveByAge(const IberiaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECONCILIATION.RESERVEBYAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullReconciliationRater::rateCommissionByRoute(const IberiaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECONCILIATION.COMMISSIONBYROUTE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullReconciliationRater::rateBrokerageForTerm(const IberiaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECONCILIATION.BROKERAGEFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullReconciliationRater::rateLoadingByRoute(const IberiaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECONCILIATION.LOADINGBYROUTE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullReconciliationRater::rateSurchargeForTerm(const IberiaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECONCILIATION.SURCHARGEFORTERM", 1.00);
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

double IberiaHullReconciliationRater::rateLevyForPeril(const IberiaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECONCILIATION.LEVYFORPERIL", 1.00);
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

double IberiaHullReconciliationRater::rateSurchargeForPeril(const IberiaHullReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECONCILIATION.SURCHARGEFORPERIL", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
