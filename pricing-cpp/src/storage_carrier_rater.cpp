// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageCarrierRater::StorageCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage carrier");
    }
}

double StorageCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageCarrierRater::baseRate(const StorageCarrierInput& in) const {
    const double rate = lookup("STORAGE_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> StorageCarrierRater::validate(const StorageCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double StorageCarrierRater::rateExcessByRoute(const StorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CARRIER.EXCESSBYROUTE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCarrierRater::rateLoadingByClass(const StorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CARRIER.LOADINGBYCLASS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCarrierRater::rateLevyByAge(const StorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CARRIER.LEVYBYAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCarrierRater::rateLoadingByRoute(const StorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CARRIER.LOADINGBYROUTE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCarrierRater::rateLevyByClass(const StorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CARRIER.LEVYBYCLASS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCarrierRater::rateReserveForTerm(const StorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CARRIER.RESERVEFORTERM", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
