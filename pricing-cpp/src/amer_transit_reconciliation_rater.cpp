// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitReconciliationRater::AmerTransitReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit reconciliation");
    }
}

double AmerTransitReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitReconciliationRater::baseRate(const AmerTransitReconciliationInput& in) const {
    const double rate = lookup("AMER_TRANSIT_RECONCILIATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerTransitReconciliationRater::validate(const AmerTransitReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerTransitReconciliationRater::rateLoadingForTerm(const AmerTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECONCILIATION.LOADINGFORTERM", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitReconciliationRater::rateExcessByAge(const AmerTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECONCILIATION.EXCESSBYAGE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitReconciliationRater::rateReserveByRoute(const AmerTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECONCILIATION.RESERVEBYROUTE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitReconciliationRater::rateCommissionByAge(const AmerTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECONCILIATION.COMMISSIONBYAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitReconciliationRater::rateCommissionForPeril(const AmerTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECONCILIATION.COMMISSIONFORPERIL", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitReconciliationRater::rateExcessByClass(const AmerTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECONCILIATION.EXCESSBYCLASS", 0.85);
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

double AmerTransitReconciliationRater::rateLevyByRoute(const AmerTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECONCILIATION.LEVYBYROUTE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitReconciliationRater::rateCommission(const AmerTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECONCILIATION.COMMISSION", 1.25);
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

double AmerTransitReconciliationRater::rateSurchargeByRoute(const AmerTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECONCILIATION.SURCHARGEBYROUTE", 0.95);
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

double AmerTransitReconciliationRater::rateLoading(const AmerTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECONCILIATION.LOADING", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitReconciliationRater::rateReserveByClass(const AmerTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECONCILIATION.RESERVEBYCLASS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitReconciliationRater::rateLoadingByClass(const AmerTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECONCILIATION.LOADINGBYCLASS", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitReconciliationRater::rateCommissionByRoute(const AmerTransitReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECONCILIATION.COMMISSIONBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
