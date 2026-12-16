// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageReserveRater::StorageReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage reserve");
    }
}

double StorageReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageReserveRater::baseRate(const StorageReserveInput& in) const {
    const double rate = lookup("STORAGE_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> StorageReserveRater::validate(const StorageReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double StorageReserveRater::rateLevyByAge(const StorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RESERVE.LEVYBYAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageReserveRater::rateLoading(const StorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RESERVE.LOADING", 0.95);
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

double StorageReserveRater::rateLevyByRoute(const StorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RESERVE.LEVYBYROUTE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageReserveRater::rateLevyForPeril(const StorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RESERVE.LEVYFORPERIL", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageReserveRater::rateDiscount(const StorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RESERVE.DISCOUNT", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageReserveRater::rateSurchargeForPeril(const StorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RESERVE.SURCHARGEFORPERIL", 0.85);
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

double StorageReserveRater::rateSurchargeByClass(const StorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RESERVE.SURCHARGEBYCLASS", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageReserveRater::rateExcess(const StorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_RESERVE.EXCESS", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
