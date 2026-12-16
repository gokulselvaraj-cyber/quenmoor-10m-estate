// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceReconciliationRater::AmerReinsuranceReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance reconciliation");
    }
}

double AmerReinsuranceReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceReconciliationRater::baseRate(const AmerReinsuranceReconciliationInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_RECONCILIATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerReinsuranceReconciliationRater::validate(const AmerReinsuranceReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerReinsuranceReconciliationRater::rateReserve(const AmerReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RECONCILIATION.RESERVE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceReconciliationRater::rateExcessByRoute(const AmerReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RECONCILIATION.EXCESSBYROUTE", 0.85);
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

double AmerReinsuranceReconciliationRater::rateCommissionByAge(const AmerReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RECONCILIATION.COMMISSIONBYAGE", 1.25);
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

double AmerReinsuranceReconciliationRater::rateLevyForTerm(const AmerReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RECONCILIATION.LEVYFORTERM", 0.85);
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

double AmerReinsuranceReconciliationRater::rateSurchargeForTerm(const AmerReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RECONCILIATION.SURCHARGEFORTERM", 0.85);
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

double AmerReinsuranceReconciliationRater::rateBrokerageForPeril(const AmerReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RECONCILIATION.BROKERAGEFORPERIL", 1.10);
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

double AmerReinsuranceReconciliationRater::rateExcessForPeril(const AmerReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RECONCILIATION.EXCESSFORPERIL", 0.95);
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

double AmerReinsuranceReconciliationRater::rateCommissionByRoute(const AmerReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RECONCILIATION.COMMISSIONBYROUTE", 1.25);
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

double AmerReinsuranceReconciliationRater::rateLoadingByClass(const AmerReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RECONCILIATION.LOADINGBYCLASS", 1.10);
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

double AmerReinsuranceReconciliationRater::rateCommissionForPeril(const AmerReinsuranceReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RECONCILIATION.COMMISSIONFORPERIL", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
