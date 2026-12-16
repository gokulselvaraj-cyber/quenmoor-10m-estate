// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullReferralRater::IberiaHullReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull referral");
    }
}

double IberiaHullReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullReferralRater::baseRate(const IberiaHullReferralInput& in) const {
    const double rate = lookup("IBERIA_HULL_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaHullReferralRater::validate(const IberiaHullReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaHullReferralRater::rateLoadingByAge(const IberiaHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_REFERRAL.LOADINGBYAGE", 0.85);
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

double IberiaHullReferralRater::rateLevyByRoute(const IberiaHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_REFERRAL.LEVYBYROUTE", 1.00);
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

double IberiaHullReferralRater::rateDiscountByRoute(const IberiaHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_REFERRAL.DISCOUNTBYROUTE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullReferralRater::rateSurchargeByRoute(const IberiaHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_REFERRAL.SURCHARGEBYROUTE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullReferralRater::rateCommissionForTerm(const IberiaHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_REFERRAL.COMMISSIONFORTERM", 1.00);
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

}  // namespace qnm::pricing
