// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageRouteRater::NordicStorageRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage route");
    }
}

double NordicStorageRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageRouteRater::baseRate(const NordicStorageRouteInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> NordicStorageRouteRater::validate(const NordicStorageRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicStorageRouteRater::rateCommission(const NordicStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ROUTE.COMMISSION", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRouteRater::rateSurchargeByRoute(const NordicStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ROUTE.SURCHARGEBYROUTE", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRouteRater::rateReserveForTerm(const NordicStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ROUTE.RESERVEFORTERM", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRouteRater::rateLoading(const NordicStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ROUTE.LOADING", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRouteRater::rateLevyByClass(const NordicStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ROUTE.LEVYBYCLASS", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRouteRater::rateCommissionByAge(const NordicStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ROUTE.COMMISSIONBYAGE", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRouteRater::rateExcessByRoute(const NordicStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ROUTE.EXCESSBYROUTE", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRouteRater::rateExcessByClass(const NordicStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ROUTE.EXCESSBYCLASS", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
