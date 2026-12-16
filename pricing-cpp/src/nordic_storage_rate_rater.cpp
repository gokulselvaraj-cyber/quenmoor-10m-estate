// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageRateRater::NordicStorageRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage rate");
    }
}

double NordicStorageRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageRateRater::baseRate(const NordicStorageRateInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_RATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicStorageRateRater::validate(const NordicStorageRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicStorageRateRater::rateDiscount(const NordicStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RATE.DISCOUNT", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRateRater::rateReserveByRoute(const NordicStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RATE.RESERVEBYROUTE", 0.95);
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

double NordicStorageRateRater::rateDiscountForTerm(const NordicStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RATE.DISCOUNTFORTERM", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRateRater::rateSurchargeByRoute(const NordicStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RATE.SURCHARGEBYROUTE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageRateRater::rateCommissionByAge(const NordicStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_RATE.COMMISSIONBYAGE", 0.85);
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

}  // namespace qnm::pricing
