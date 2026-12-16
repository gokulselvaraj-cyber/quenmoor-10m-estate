// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageReconciliationRater::EmeaStorageReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage reconciliation");
    }
}

double EmeaStorageReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageReconciliationRater::baseRate(const EmeaStorageReconciliationInput& in) const {
    const double rate = lookup("EMEA_STORAGE_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaStorageReconciliationRater::validate(const EmeaStorageReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaStorageReconciliationRater::rateSurchargeForTerm(const EmeaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RECONCILIATION.SURCHARGEFORTERM", 1.10);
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

double EmeaStorageReconciliationRater::rateBrokerageByClass(const EmeaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RECONCILIATION.BROKERAGEBYCLASS", 0.85);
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

double EmeaStorageReconciliationRater::rateSurchargeByClass(const EmeaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RECONCILIATION.SURCHARGEBYCLASS", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageReconciliationRater::rateLevyByClass(const EmeaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RECONCILIATION.LEVYBYCLASS", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageReconciliationRater::rateReserveForPeril(const EmeaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RECONCILIATION.RESERVEFORPERIL", 0.85);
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

double EmeaStorageReconciliationRater::rateLevyByRoute(const EmeaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RECONCILIATION.LEVYBYROUTE", 1.10);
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

double EmeaStorageReconciliationRater::rateReserve(const EmeaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RECONCILIATION.RESERVE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageReconciliationRater::rateReserveByClass(const EmeaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RECONCILIATION.RESERVEBYCLASS", 0.85);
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

double EmeaStorageReconciliationRater::rateBrokerageByRoute(const EmeaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RECONCILIATION.BROKERAGEBYROUTE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageReconciliationRater::rateBrokerage(const EmeaStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RECONCILIATION.BROKERAGE", 0.95);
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

}  // namespace qnm::pricing
