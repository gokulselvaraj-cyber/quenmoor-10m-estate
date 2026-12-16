// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageReconciliationRater::NordicStorageReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage reconciliation");
    }
}

double NordicStorageReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageReconciliationRater::baseRate(const NordicStorageReconciliationInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_RECONCILIATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicStorageReconciliationRater::validate(const NordicStorageReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicStorageReconciliationRater::rateBrokerageByRoute(const NordicStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RECONCILIATION.BROKERAGEBYROUTE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageReconciliationRater::rateDiscountByAge(const NordicStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RECONCILIATION.DISCOUNTBYAGE", 1.25);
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

double NordicStorageReconciliationRater::rateReserveByAge(const NordicStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RECONCILIATION.RESERVEBYAGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageReconciliationRater::rateReserve(const NordicStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RECONCILIATION.RESERVE", 0.85);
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

double NordicStorageReconciliationRater::rateCommissionByClass(const NordicStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RECONCILIATION.COMMISSIONBYCLASS", 1.10);
    if (in.line_count > 1000) {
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
