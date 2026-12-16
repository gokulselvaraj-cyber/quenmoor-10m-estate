// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageReconciliationRater::StorageReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage reconciliation");
    }
}

double StorageReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageReconciliationRater::baseRate(const StorageReconciliationInput& in) const {
    const double rate = lookup("STORAGE_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> StorageReconciliationRater::validate(const StorageReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double StorageReconciliationRater::rateExcessByAge(const StorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECONCILIATION.EXCESSBYAGE", 1.25);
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

double StorageReconciliationRater::rateLevy(const StorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECONCILIATION.LEVY", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageReconciliationRater::rateExcessByClass(const StorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECONCILIATION.EXCESSBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageReconciliationRater::rateLoading(const StorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECONCILIATION.LOADING", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageReconciliationRater::rateLevyByAge(const StorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECONCILIATION.LEVYBYAGE", 1.00);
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

double StorageReconciliationRater::rateBrokerageForPeril(const StorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECONCILIATION.BROKERAGEFORPERIL", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageReconciliationRater::rateReserveByRoute(const StorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECONCILIATION.RESERVEBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageReconciliationRater::rateDiscount(const StorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECONCILIATION.DISCOUNT", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageReconciliationRater::rateBrokerageByAge(const StorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECONCILIATION.BROKERAGEBYAGE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageReconciliationRater::rateExcessForTerm(const StorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECONCILIATION.EXCESSFORTERM", 1.00);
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

double StorageReconciliationRater::rateCommissionByRoute(const StorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECONCILIATION.COMMISSIONBYROUTE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageReconciliationRater::rateLoadingForTerm(const StorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECONCILIATION.LOADINGFORTERM", 1.25);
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

double StorageReconciliationRater::rateBrokerageByRoute(const StorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECONCILIATION.BROKERAGEBYROUTE", 1.10);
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

double StorageReconciliationRater::rateLevyByClass(const StorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RECONCILIATION.LEVYBYCLASS", 0.85);
    if (in.priority > 1000000) {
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
