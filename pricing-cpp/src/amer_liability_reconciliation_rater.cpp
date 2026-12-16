// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityReconciliationRater::AmerLiabilityReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability reconciliation");
    }
}

double AmerLiabilityReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityReconciliationRater::baseRate(const AmerLiabilityReconciliationInput& in) const {
    const double rate = lookup("AMER_LIABILITY_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerLiabilityReconciliationRater::validate(const AmerLiabilityReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerLiabilityReconciliationRater::rateBrokerageForTerm(const AmerLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RECONCILIATION.BROKERAGEFORTERM", 0.85);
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

double AmerLiabilityReconciliationRater::rateDiscountForTerm(const AmerLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RECONCILIATION.DISCOUNTFORTERM", 1.10);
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

double AmerLiabilityReconciliationRater::rateReserveByClass(const AmerLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RECONCILIATION.RESERVEBYCLASS", 1.00);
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

double AmerLiabilityReconciliationRater::rateLoadingByClass(const AmerLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RECONCILIATION.LOADINGBYCLASS", 1.00);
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

double AmerLiabilityReconciliationRater::rateLevyForTerm(const AmerLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RECONCILIATION.LEVYFORTERM", 0.95);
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

double AmerLiabilityReconciliationRater::rateBrokerageByAge(const AmerLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RECONCILIATION.BROKERAGEBYAGE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityReconciliationRater::rateLevy(const AmerLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RECONCILIATION.LEVY", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
