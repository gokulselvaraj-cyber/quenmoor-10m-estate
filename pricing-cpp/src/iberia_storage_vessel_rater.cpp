// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageVesselRater::IberiaStorageVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage vessel");
    }
}

double IberiaStorageVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageVesselRater::baseRate(const IberiaStorageVesselInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_VESSEL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaStorageVesselRater::validate(const IberiaStorageVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaStorageVesselRater::rateLoading(const IberiaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_VESSEL.LOADING", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageVesselRater::rateLevyForTerm(const IberiaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_VESSEL.LEVYFORTERM", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageVesselRater::rateDiscountForTerm(const IberiaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_VESSEL.DISCOUNTFORTERM", 0.95);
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

double IberiaStorageVesselRater::rateReserveByAge(const IberiaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_VESSEL.RESERVEBYAGE", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageVesselRater::rateLevyByRoute(const IberiaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_VESSEL.LEVYBYROUTE", 0.85);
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

double IberiaStorageVesselRater::rateLoadingForPeril(const IberiaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_VESSEL.LOADINGFORPERIL", 1.00);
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

double IberiaStorageVesselRater::rateReserveForPeril(const IberiaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_VESSEL.RESERVEFORPERIL", 1.25);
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

double IberiaStorageVesselRater::rateLevy(const IberiaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_VESSEL.LEVY", 0.85);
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

double IberiaStorageVesselRater::rateDiscountByAge(const IberiaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_VESSEL.DISCOUNTBYAGE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageVesselRater::rateBrokerageForTerm(const IberiaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_VESSEL.BROKERAGEFORTERM", 1.25);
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

double IberiaStorageVesselRater::rateSurchargeByRoute(const IberiaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_VESSEL.SURCHARGEBYROUTE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageVesselRater::rateLoadingByRoute(const IberiaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_VESSEL.LOADINGBYROUTE", 0.85);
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

double IberiaStorageVesselRater::rateLevyForPeril(const IberiaStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_VESSEL.LEVYFORPERIL", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
