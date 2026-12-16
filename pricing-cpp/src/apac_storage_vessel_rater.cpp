// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageVesselRater::ApacStorageVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage vessel");
    }
}

double ApacStorageVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageVesselRater::baseRate(const ApacStorageVesselInput& in) const {
    const double rate = lookup("APAC_STORAGE_VESSEL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacStorageVesselRater::validate(const ApacStorageVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacStorageVesselRater::rateSurchargeByRoute(const ApacStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_VESSEL.SURCHARGEBYROUTE", 1.00);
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

double ApacStorageVesselRater::rateLoadingByClass(const ApacStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_VESSEL.LOADINGBYCLASS", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageVesselRater::rateDiscount(const ApacStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_VESSEL.DISCOUNT", 1.00);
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

double ApacStorageVesselRater::rateLoadingByAge(const ApacStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_VESSEL.LOADINGBYAGE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageVesselRater::rateLoadingByRoute(const ApacStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_VESSEL.LOADINGBYROUTE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageVesselRater::rateLevyByRoute(const ApacStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_VESSEL.LEVYBYROUTE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageVesselRater::rateCommissionByRoute(const ApacStorageVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_VESSEL.COMMISSIONBYROUTE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
