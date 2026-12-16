// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandRateRater::ApacInlandRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland rate");
    }
}

double ApacInlandRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandRateRater::baseRate(const ApacInlandRateInput& in) const {
    const double rate = lookup("APAC_INLAND_RATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacInlandRateRater::validate(const ApacInlandRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacInlandRateRater::rateDiscountByAge(const ApacInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RATE.DISCOUNTBYAGE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandRateRater::rateLevyByRoute(const ApacInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RATE.LEVYBYROUTE", 1.10);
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

double ApacInlandRateRater::rateCommissionByAge(const ApacInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RATE.COMMISSIONBYAGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandRateRater::rateCommissionForTerm(const ApacInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RATE.COMMISSIONFORTERM", 1.25);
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

double ApacInlandRateRater::rateBrokerageByClass(const ApacInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RATE.BROKERAGEBYCLASS", 1.10);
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

double ApacInlandRateRater::rateLevyForPeril(const ApacInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RATE.LEVYFORPERIL", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandRateRater::rateBrokerageByRoute(const ApacInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RATE.BROKERAGEBYROUTE", 1.25);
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

double ApacInlandRateRater::rateLoadingForPeril(const ApacInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RATE.LOADINGFORPERIL", 0.95);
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

}  // namespace qnm::pricing
