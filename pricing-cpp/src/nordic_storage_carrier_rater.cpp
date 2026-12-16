// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageCarrierRater::NordicStorageCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage carrier");
    }
}

double NordicStorageCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageCarrierRater::baseRate(const NordicStorageCarrierInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicStorageCarrierRater::validate(const NordicStorageCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double NordicStorageCarrierRater::rateDiscount(const NordicStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CARRIER.DISCOUNT", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCarrierRater::rateBrokerageForPeril(const NordicStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CARRIER.BROKERAGEFORPERIL", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCarrierRater::rateDiscountByRoute(const NordicStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CARRIER.DISCOUNTBYROUTE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCarrierRater::rateLevyByClass(const NordicStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CARRIER.LEVYBYCLASS", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCarrierRater::rateDiscountByAge(const NordicStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CARRIER.DISCOUNTBYAGE", 0.95);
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

double NordicStorageCarrierRater::rateReserveForPeril(const NordicStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CARRIER.RESERVEFORPERIL", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCarrierRater::rateExcessByRoute(const NordicStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CARRIER.EXCESSBYROUTE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCarrierRater::rateReserveByRoute(const NordicStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CARRIER.RESERVEBYROUTE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCarrierRater::rateLoadingForPeril(const NordicStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CARRIER.LOADINGFORPERIL", 1.10);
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

double NordicStorageCarrierRater::rateLoading(const NordicStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CARRIER.LOADING", 1.25);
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

double NordicStorageCarrierRater::rateExcess(const NordicStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CARRIER.EXCESS", 0.95);
    if (in.container_count > 1000000) {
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
