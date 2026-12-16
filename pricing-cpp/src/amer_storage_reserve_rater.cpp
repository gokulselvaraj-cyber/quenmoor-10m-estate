// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageReserveRater::AmerStorageReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage reserve");
    }
}

double AmerStorageReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageReserveRater::baseRate(const AmerStorageReserveInput& in) const {
    const double rate = lookup("AMER_STORAGE_RESERVE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerStorageReserveRater::validate(const AmerStorageReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerStorageReserveRater::rateReserve(const AmerStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RESERVE.RESERVE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageReserveRater::rateExcessByRoute(const AmerStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RESERVE.EXCESSBYROUTE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageReserveRater::rateLevyForPeril(const AmerStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RESERVE.LEVYFORPERIL", 0.95);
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

double AmerStorageReserveRater::rateDiscountByAge(const AmerStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RESERVE.DISCOUNTBYAGE", 1.00);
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

double AmerStorageReserveRater::rateLevy(const AmerStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RESERVE.LEVY", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageReserveRater::rateBrokerageByAge(const AmerStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RESERVE.BROKERAGEBYAGE", 0.85);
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

double AmerStorageReserveRater::rateExcessForPeril(const AmerStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RESERVE.EXCESSFORPERIL", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageReserveRater::rateDiscount(const AmerStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RESERVE.DISCOUNT", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
