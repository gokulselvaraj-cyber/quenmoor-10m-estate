// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitReconciliationRater::GulfTransitReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit reconciliation");
    }
}

double GulfTransitReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitReconciliationRater::baseRate(const GulfTransitReconciliationInput& in) const {
    const double rate = lookup("GULF_TRANSIT_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfTransitReconciliationRater::validate(const GulfTransitReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double GulfTransitReconciliationRater::rateCommissionByAge(const GulfTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECONCILIATION.COMMISSIONBYAGE", 1.25);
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

double GulfTransitReconciliationRater::rateCommissionByClass(const GulfTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECONCILIATION.COMMISSIONBYCLASS", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitReconciliationRater::rateLevyByClass(const GulfTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECONCILIATION.LEVYBYCLASS", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitReconciliationRater::rateLevy(const GulfTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECONCILIATION.LEVY", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitReconciliationRater::rateLevyByRoute(const GulfTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECONCILIATION.LEVYBYROUTE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitReconciliationRater::rateBrokerageByRoute(const GulfTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECONCILIATION.BROKERAGEBYROUTE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitReconciliationRater::rateDiscountByClass(const GulfTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECONCILIATION.DISCOUNTBYCLASS", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitReconciliationRater::rateBrokerageForTerm(const GulfTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECONCILIATION.BROKERAGEFORTERM", 1.10);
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

double GulfTransitReconciliationRater::rateExcessForPeril(const GulfTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECONCILIATION.EXCESSFORPERIL", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitReconciliationRater::rateLevyForPeril(const GulfTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECONCILIATION.LEVYFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
