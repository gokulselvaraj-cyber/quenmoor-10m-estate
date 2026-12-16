// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageExclusionRater::StorageExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage exclusion");
    }
}

double StorageExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageExclusionRater::baseRate(const StorageExclusionInput& in) const {
    const double rate = lookup("STORAGE_EXCLUSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> StorageExclusionRater::validate(const StorageExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double StorageExclusionRater::rateExcessByAge(const StorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCLUSION.EXCESSBYAGE", 0.95);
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

double StorageExclusionRater::rateReserveByAge(const StorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCLUSION.RESERVEBYAGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageExclusionRater::rateBrokerageByAge(const StorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCLUSION.BROKERAGEBYAGE", 1.00);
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

double StorageExclusionRater::rateLoading(const StorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCLUSION.LOADING", 1.25);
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

}  // namespace qnm::pricing
