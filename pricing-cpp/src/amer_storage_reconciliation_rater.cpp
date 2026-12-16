// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageReconciliationRater::AmerStorageReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage reconciliation");
    }
}

double AmerStorageReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageReconciliationRater::baseRate(const AmerStorageReconciliationInput& in) const {
    const double rate = lookup("AMER_STORAGE_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerStorageReconciliationRater::validate(const AmerStorageReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double AmerStorageReconciliationRater::rateCommission(const AmerStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECONCILIATION.COMMISSION", 0.85);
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

double AmerStorageReconciliationRater::rateBrokerageForPeril(const AmerStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECONCILIATION.BROKERAGEFORPERIL", 0.95);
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

double AmerStorageReconciliationRater::rateBrokerageByRoute(const AmerStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECONCILIATION.BROKERAGEBYROUTE", 0.95);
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

double AmerStorageReconciliationRater::rateBrokerageForTerm(const AmerStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECONCILIATION.BROKERAGEFORTERM", 1.25);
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

double AmerStorageReconciliationRater::rateCommissionByRoute(const AmerStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECONCILIATION.COMMISSIONBYROUTE", 1.10);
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

double AmerStorageReconciliationRater::rateDiscountByClass(const AmerStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECONCILIATION.DISCOUNTBYCLASS", 1.00);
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

double AmerStorageReconciliationRater::rateSurchargeForTerm(const AmerStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECONCILIATION.SURCHARGEFORTERM", 1.10);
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

double AmerStorageReconciliationRater::rateLoading(const AmerStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECONCILIATION.LOADING", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageReconciliationRater::rateSurchargeByAge(const AmerStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECONCILIATION.SURCHARGEBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageReconciliationRater::rateReserveByClass(const AmerStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RECONCILIATION.RESERVEBYCLASS", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
