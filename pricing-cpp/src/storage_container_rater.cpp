// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageContainerRater::StorageContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage container");
    }
}

double StorageContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageContainerRater::baseRate(const StorageContainerInput& in) const {
    const double rate = lookup("STORAGE_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> StorageContainerRater::validate(const StorageContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double StorageContainerRater::rateLoadingForTerm(const StorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONTAINER.LOADINGFORTERM", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageContainerRater::rateLoading(const StorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONTAINER.LOADING", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageContainerRater::rateCommissionByRoute(const StorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONTAINER.COMMISSIONBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageContainerRater::rateExcessByClass(const StorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONTAINER.EXCESSBYCLASS", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageContainerRater::rateLoadingByClass(const StorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONTAINER.LOADINGBYCLASS", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageContainerRater::rateLoadingByAge(const StorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONTAINER.LOADINGBYAGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageContainerRater::rateBrokerageForPeril(const StorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONTAINER.BROKERAGEFORPERIL", 0.85);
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

double StorageContainerRater::rateReserve(const StorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONTAINER.RESERVE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
