// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageCancellationRater::StorageCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage cancellation");
    }
}

double StorageCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageCancellationRater::baseRate(const StorageCancellationInput& in) const {
    const double rate = lookup("STORAGE_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> StorageCancellationRater::validate(const StorageCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double StorageCancellationRater::rateCommissionByClass(const StorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CANCELLATION.COMMISSIONBYCLASS", 1.25);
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

double StorageCancellationRater::rateReserve(const StorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CANCELLATION.RESERVE", 1.25);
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

double StorageCancellationRater::rateLoading(const StorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CANCELLATION.LOADING", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCancellationRater::rateExcessByClass(const StorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CANCELLATION.EXCESSBYCLASS", 0.85);
    if (in.quantity > 50000) {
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
