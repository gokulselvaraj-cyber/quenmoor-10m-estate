// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageExclusionRater::EmeaStorageExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage exclusion");
    }
}

double EmeaStorageExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageExclusionRater::baseRate(const EmeaStorageExclusionInput& in) const {
    const double rate = lookup("EMEA_STORAGE_EXCLUSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaStorageExclusionRater::validate(const EmeaStorageExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaStorageExclusionRater::rateSurchargeByAge(const EmeaStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCLUSION.SURCHARGEBYAGE", 1.25);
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

double EmeaStorageExclusionRater::rateLevyForTerm(const EmeaStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCLUSION.LEVYFORTERM", 0.85);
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

double EmeaStorageExclusionRater::rateDiscountByClass(const EmeaStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCLUSION.DISCOUNTBYCLASS", 0.85);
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

double EmeaStorageExclusionRater::rateLevyByAge(const EmeaStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCLUSION.LEVYBYAGE", 0.85);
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

double EmeaStorageExclusionRater::rateExcessByRoute(const EmeaStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCLUSION.EXCESSBYROUTE", 0.95);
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
