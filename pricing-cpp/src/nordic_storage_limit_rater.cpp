// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageLimitRater::NordicStorageLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage limit");
    }
}

double NordicStorageLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageLimitRater::baseRate(const NordicStorageLimitInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_LIMIT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicStorageLimitRater::validate(const NordicStorageLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicStorageLimitRater::rateDiscountByRoute(const NordicStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LIMIT.DISCOUNTBYROUTE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageLimitRater::rateExcessByRoute(const NordicStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LIMIT.EXCESSBYROUTE", 0.95);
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

double NordicStorageLimitRater::rateLoadingByRoute(const NordicStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LIMIT.LOADINGBYROUTE", 0.85);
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

double NordicStorageLimitRater::rateLevyForTerm(const NordicStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_LIMIT.LEVYFORTERM", 1.00);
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

}  // namespace qnm::pricing
