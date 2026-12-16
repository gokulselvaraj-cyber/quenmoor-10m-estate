// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineReferralRater::MarineReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine referral");
    }
}

double MarineReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineReferralRater::baseRate(const MarineReferralInput& in) const {
    const double rate = lookup("MARINE_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> MarineReferralRater::validate(const MarineReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double MarineReferralRater::rateDiscountForTerm(const MarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_REFERRAL.DISCOUNTFORTERM", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineReferralRater::rateCommissionForTerm(const MarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_REFERRAL.COMMISSIONFORTERM", 1.10);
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

double MarineReferralRater::rateCommissionByAge(const MarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_REFERRAL.COMMISSIONBYAGE", 1.00);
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

double MarineReferralRater::rateCommissionByRoute(const MarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_REFERRAL.COMMISSIONBYROUTE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineReferralRater::rateDiscount(const MarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_REFERRAL.DISCOUNT", 0.95);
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

double MarineReferralRater::rateLoadingByAge(const MarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_REFERRAL.LOADINGBYAGE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineReferralRater::rateDiscountByClass(const MarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_REFERRAL.DISCOUNTBYCLASS", 1.00);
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

}  // namespace qnm::pricing
