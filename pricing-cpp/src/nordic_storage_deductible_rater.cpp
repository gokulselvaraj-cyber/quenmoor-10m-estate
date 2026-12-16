// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageDeductibleRater::NordicStorageDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage deductible");
    }
}

double NordicStorageDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageDeductibleRater::baseRate(const NordicStorageDeductibleInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicStorageDeductibleRater::validate(const NordicStorageDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicStorageDeductibleRater::rateDiscountForPeril(const NordicStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DEDUCTIBLE.DISCOUNTFORPERIL", 1.00);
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

double NordicStorageDeductibleRater::rateCommission(const NordicStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DEDUCTIBLE.COMMISSION", 1.00);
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

double NordicStorageDeductibleRater::rateLevy(const NordicStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DEDUCTIBLE.LEVY", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageDeductibleRater::rateSurchargeByAge(const NordicStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DEDUCTIBLE.SURCHARGEBYAGE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageDeductibleRater::rateExcessForPeril(const NordicStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DEDUCTIBLE.EXCESSFORPERIL", 0.95);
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

double NordicStorageDeductibleRater::rateLevyForTerm(const NordicStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DEDUCTIBLE.LEVYFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageDeductibleRater::rateLoading(const NordicStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DEDUCTIBLE.LOADING", 0.95);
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

double NordicStorageDeductibleRater::rateLoadingByRoute(const NordicStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DEDUCTIBLE.LOADINGBYROUTE", 1.25);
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
