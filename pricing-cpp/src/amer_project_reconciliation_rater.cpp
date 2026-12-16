// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectReconciliationRater::AmerProjectReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project reconciliation");
    }
}

double AmerProjectReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectReconciliationRater::baseRate(const AmerProjectReconciliationInput& in) const {
    const double rate = lookup("AMER_PROJECT_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerProjectReconciliationRater::validate(const AmerProjectReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerProjectReconciliationRater::rateCommissionForPeril(const AmerProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECONCILIATION.COMMISSIONFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectReconciliationRater::rateBrokerageByAge(const AmerProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECONCILIATION.BROKERAGEBYAGE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectReconciliationRater::rateExcessByRoute(const AmerProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECONCILIATION.EXCESSBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectReconciliationRater::rateLoadingByAge(const AmerProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECONCILIATION.LOADINGBYAGE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectReconciliationRater::rateReserveForTerm(const AmerProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECONCILIATION.RESERVEFORTERM", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectReconciliationRater::rateLoadingForTerm(const AmerProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECONCILIATION.LOADINGFORTERM", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectReconciliationRater::rateDiscountForTerm(const AmerProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECONCILIATION.DISCOUNTFORTERM", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectReconciliationRater::rateSurchargeByClass(const AmerProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECONCILIATION.SURCHARGEBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectReconciliationRater::rateExcessForTerm(const AmerProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECONCILIATION.EXCESSFORTERM", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectReconciliationRater::rateExcessByClass(const AmerProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECONCILIATION.EXCESSBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectReconciliationRater::rateLevyForTerm(const AmerProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECONCILIATION.LEVYFORTERM", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectReconciliationRater::rateLevyForPeril(const AmerProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECONCILIATION.LEVYFORPERIL", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
