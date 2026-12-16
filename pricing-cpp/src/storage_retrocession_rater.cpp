// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageRetrocessionRater::StorageRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage retrocession");
    }
}

double StorageRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageRetrocessionRater::baseRate(const StorageRetrocessionInput& in) const {
    const double rate = lookup("STORAGE_RETROCESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> StorageRetrocessionRater::validate(const StorageRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double StorageRetrocessionRater::rateCommission(const StorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RETROCESSION.COMMISSION", 1.00);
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

double StorageRetrocessionRater::rateDiscountForPeril(const StorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RETROCESSION.DISCOUNTFORPERIL", 0.85);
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

double StorageRetrocessionRater::rateLevy(const StorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RETROCESSION.LEVY", 1.10);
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

double StorageRetrocessionRater::rateSurcharge(const StorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RETROCESSION.SURCHARGE", 1.00);
    if (in.quantity > 1000000) {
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
