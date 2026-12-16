// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandPremiumRater::EmeaInlandPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland premium");
    }
}

double EmeaInlandPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandPremiumRater::baseRate(const EmeaInlandPremiumInput& in) const {
    const double rate = lookup("EMEA_INLAND_PREMIUM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaInlandPremiumRater::validate(const EmeaInlandPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaInlandPremiumRater::rateCommission(const EmeaInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PREMIUM.COMMISSION", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandPremiumRater::rateDiscountForTerm(const EmeaInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PREMIUM.DISCOUNTFORTERM", 1.10);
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

double EmeaInlandPremiumRater::rateLoadingByRoute(const EmeaInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PREMIUM.LOADINGBYROUTE", 1.25);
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

double EmeaInlandPremiumRater::rateLevyForPeril(const EmeaInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PREMIUM.LEVYFORPERIL", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandPremiumRater::rateCommissionByRoute(const EmeaInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PREMIUM.COMMISSIONBYROUTE", 1.00);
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

double EmeaInlandPremiumRater::rateLoading(const EmeaInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PREMIUM.LOADING", 1.00);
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
