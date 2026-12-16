// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreReconciliationRater::EmeaOffshoreReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore reconciliation");
    }
}

double EmeaOffshoreReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreReconciliationRater::baseRate(const EmeaOffshoreReconciliationInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaOffshoreReconciliationRater::validate(const EmeaOffshoreReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaOffshoreReconciliationRater::rateLoadingForTerm(const EmeaOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RECONCILIATION.LOADINGFORTERM", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreReconciliationRater::rateLoadingForPeril(const EmeaOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RECONCILIATION.LOADINGFORPERIL", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreReconciliationRater::rateLoadingByClass(const EmeaOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RECONCILIATION.LOADINGBYCLASS", 1.00);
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

double EmeaOffshoreReconciliationRater::rateReserveByClass(const EmeaOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RECONCILIATION.RESERVEBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreReconciliationRater::rateSurcharge(const EmeaOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RECONCILIATION.SURCHARGE", 1.25);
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

double EmeaOffshoreReconciliationRater::rateDiscountForTerm(const EmeaOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RECONCILIATION.DISCOUNTFORTERM", 0.95);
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

}  // namespace qnm::pricing
