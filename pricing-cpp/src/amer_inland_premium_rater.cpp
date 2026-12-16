// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandPremiumRater::AmerInlandPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland premium");
    }
}

double AmerInlandPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandPremiumRater::baseRate(const AmerInlandPremiumInput& in) const {
    const double rate = lookup("AMER_INLAND_PREMIUM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerInlandPremiumRater::validate(const AmerInlandPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerInlandPremiumRater::rateExcessByAge(const AmerInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PREMIUM.EXCESSBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandPremiumRater::rateDiscountForPeril(const AmerInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PREMIUM.DISCOUNTFORPERIL", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandPremiumRater::rateDiscountForTerm(const AmerInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PREMIUM.DISCOUNTFORTERM", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandPremiumRater::rateLoadingByAge(const AmerInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PREMIUM.LOADINGBYAGE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandPremiumRater::rateLevyByAge(const AmerInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PREMIUM.LEVYBYAGE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandPremiumRater::rateReserveByAge(const AmerInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PREMIUM.RESERVEBYAGE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandPremiumRater::rateReserve(const AmerInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PREMIUM.RESERVE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
