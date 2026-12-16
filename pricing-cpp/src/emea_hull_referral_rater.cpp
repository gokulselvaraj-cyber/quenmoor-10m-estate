// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullReferralRater::EmeaHullReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull referral");
    }
}

double EmeaHullReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullReferralRater::baseRate(const EmeaHullReferralInput& in) const {
    const double rate = lookup("EMEA_HULL_REFERRAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaHullReferralRater::validate(const EmeaHullReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaHullReferralRater::rateLoadingByRoute(const EmeaHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_REFERRAL.LOADINGBYROUTE", 0.85);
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

double EmeaHullReferralRater::rateReserveByAge(const EmeaHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_REFERRAL.RESERVEBYAGE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullReferralRater::rateSurchargeByAge(const EmeaHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_REFERRAL.SURCHARGEBYAGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullReferralRater::rateReserve(const EmeaHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_REFERRAL.RESERVE", 0.95);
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

double EmeaHullReferralRater::rateLevyByAge(const EmeaHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_REFERRAL.LEVYBYAGE", 0.95);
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

double EmeaHullReferralRater::rateCommission(const EmeaHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_REFERRAL.COMMISSION", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullReferralRater::rateSurchargeByRoute(const EmeaHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_REFERRAL.SURCHARGEBYROUTE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullReferralRater::rateDiscountByClass(const EmeaHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_REFERRAL.DISCOUNTBYCLASS", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
