// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageDepotRater::NordicStorageDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage depot");
    }
}

double NordicStorageDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageDepotRater::baseRate(const NordicStorageDepotInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicStorageDepotRater::validate(const NordicStorageDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double NordicStorageDepotRater::rateDiscountByRoute(const NordicStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DEPOT.DISCOUNTBYROUTE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageDepotRater::rateDiscountForTerm(const NordicStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DEPOT.DISCOUNTFORTERM", 0.85);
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

double NordicStorageDepotRater::rateReserveByClass(const NordicStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DEPOT.RESERVEBYCLASS", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageDepotRater::rateDiscountForPeril(const NordicStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DEPOT.DISCOUNTFORPERIL", 0.95);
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

double NordicStorageDepotRater::rateReserveByAge(const NordicStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DEPOT.RESERVEBYAGE", 0.85);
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

double NordicStorageDepotRater::rateBrokerage(const NordicStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DEPOT.BROKERAGE", 1.10);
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

double NordicStorageDepotRater::rateLevyForPeril(const NordicStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DEPOT.LEVYFORPERIL", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
