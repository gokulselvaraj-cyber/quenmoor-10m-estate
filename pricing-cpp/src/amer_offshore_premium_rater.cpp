// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshorePremiumRater::AmerOffshorePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore premium");
    }
}

double AmerOffshorePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshorePremiumRater::baseRate(const AmerOffshorePremiumInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerOffshorePremiumRater::validate(const AmerOffshorePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double AmerOffshorePremiumRater::rateExcess(const AmerOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PREMIUM.EXCESS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePremiumRater::rateLevyByAge(const AmerOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PREMIUM.LEVYBYAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePremiumRater::rateCommissionByRoute(const AmerOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PREMIUM.COMMISSIONBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePremiumRater::rateLoadingByRoute(const AmerOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PREMIUM.LOADINGBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePremiumRater::rateLevyForPeril(const AmerOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PREMIUM.LEVYFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
