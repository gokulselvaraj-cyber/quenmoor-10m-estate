// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageReferralRater::NordicStorageReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage referral");
    }
}

double NordicStorageReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageReferralRater::baseRate(const NordicStorageReferralInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicStorageReferralRater::validate(const NordicStorageReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double NordicStorageReferralRater::rateDiscountByAge(const NordicStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_REFERRAL.DISCOUNTBYAGE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageReferralRater::rateCommissionForTerm(const NordicStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_REFERRAL.COMMISSIONFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageReferralRater::rateExcessByAge(const NordicStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_REFERRAL.EXCESSBYAGE", 1.10);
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

double NordicStorageReferralRater::rateLevyForPeril(const NordicStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_REFERRAL.LEVYFORPERIL", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageReferralRater::rateLevyByRoute(const NordicStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_REFERRAL.LEVYBYROUTE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageReferralRater::rateLoadingByRoute(const NordicStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_REFERRAL.LOADINGBYROUTE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageReferralRater::rateCommission(const NordicStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_REFERRAL.COMMISSION", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
