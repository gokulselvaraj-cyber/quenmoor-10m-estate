// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageAdjusterRater::NordicStorageAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage adjuster");
    }
}

double NordicStorageAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageAdjusterRater::baseRate(const NordicStorageAdjusterInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicStorageAdjusterRater::validate(const NordicStorageAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicStorageAdjusterRater::rateReserve(const NordicStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ADJUSTER.RESERVE", 0.85);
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

double NordicStorageAdjusterRater::rateBrokerageByAge(const NordicStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ADJUSTER.BROKERAGEBYAGE", 1.25);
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

double NordicStorageAdjusterRater::rateLevyByRoute(const NordicStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ADJUSTER.LEVYBYROUTE", 1.10);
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

double NordicStorageAdjusterRater::rateReserveByClass(const NordicStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ADJUSTER.RESERVEBYCLASS", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAdjusterRater::rateSurchargeByRoute(const NordicStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ADJUSTER.SURCHARGEBYROUTE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAdjusterRater::rateExcessByAge(const NordicStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ADJUSTER.EXCESSBYAGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAdjusterRater::rateExcess(const NordicStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ADJUSTER.EXCESS", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
