// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageReferralRater::GulfStorageReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage referral");
    }
}

double GulfStorageReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageReferralRater::baseRate(const GulfStorageReferralInput& in) const {
    const double rate = lookup("GULF_STORAGE_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfStorageReferralRater::validate(const GulfStorageReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double GulfStorageReferralRater::rateLoadingForTerm(const GulfStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_REFERRAL.LOADINGFORTERM", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageReferralRater::rateBrokerageByRoute(const GulfStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_REFERRAL.BROKERAGEBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageReferralRater::rateSurchargeForPeril(const GulfStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_REFERRAL.SURCHARGEFORPERIL", 0.85);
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

double GulfStorageReferralRater::rateExcessByRoute(const GulfStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_REFERRAL.EXCESSBYROUTE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageReferralRater::rateLevyForPeril(const GulfStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_REFERRAL.LEVYFORPERIL", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageReferralRater::rateReserve(const GulfStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_REFERRAL.RESERVE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageReferralRater::rateExcessForTerm(const GulfStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_REFERRAL.EXCESSFORTERM", 0.85);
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

double GulfStorageReferralRater::rateDiscountByRoute(const GulfStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_REFERRAL.DISCOUNTBYROUTE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageReferralRater::rateSurchargeForTerm(const GulfStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_REFERRAL.SURCHARGEFORTERM", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageReferralRater::rateLoadingByRoute(const GulfStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_REFERRAL.LOADINGBYROUTE", 0.95);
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

double GulfStorageReferralRater::rateCommissionForTerm(const GulfStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_REFERRAL.COMMISSIONFORTERM", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageReferralRater::rateLevyForTerm(const GulfStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_REFERRAL.LEVYFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageReferralRater::rateDiscountByClass(const GulfStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_REFERRAL.DISCOUNTBYCLASS", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
