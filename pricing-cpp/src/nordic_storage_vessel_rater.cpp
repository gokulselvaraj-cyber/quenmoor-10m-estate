// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageVesselRater::NordicStorageVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage vessel");
    }
}

double NordicStorageVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageVesselRater::baseRate(const NordicStorageVesselInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicStorageVesselRater::validate(const NordicStorageVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double NordicStorageVesselRater::rateReserveForPeril(const NordicStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_VESSEL.RESERVEFORPERIL", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageVesselRater::rateLoading(const NordicStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_VESSEL.LOADING", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageVesselRater::rateLevyForTerm(const NordicStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_VESSEL.LEVYFORTERM", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageVesselRater::rateBrokerageByRoute(const NordicStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_VESSEL.BROKERAGEBYROUTE", 0.85);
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

double NordicStorageVesselRater::rateReserveForTerm(const NordicStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_VESSEL.RESERVEFORTERM", 1.25);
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

double NordicStorageVesselRater::rateCommission(const NordicStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_VESSEL.COMMISSION", 1.10);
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

double NordicStorageVesselRater::rateLevyByAge(const NordicStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_VESSEL.LEVYBYAGE", 1.25);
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
