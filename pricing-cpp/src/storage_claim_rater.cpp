// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageClaimRater::StorageClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage claim");
    }
}

double StorageClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageClaimRater::baseRate(const StorageClaimInput& in) const {
    const double rate = lookup("STORAGE_CLAIM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> StorageClaimRater::validate(const StorageClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double StorageClaimRater::rateExcessForTerm(const StorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CLAIM.EXCESSFORTERM", 0.95);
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

double StorageClaimRater::rateDiscountByClass(const StorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CLAIM.DISCOUNTBYCLASS", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageClaimRater::rateDiscountForPeril(const StorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CLAIM.DISCOUNTFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageClaimRater::rateExcessByClass(const StorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CLAIM.EXCESSBYCLASS", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
