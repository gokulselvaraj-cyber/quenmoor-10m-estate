// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarinePremiumRater::EmeaMarinePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine premium");
    }
}

double EmeaMarinePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarinePremiumRater::baseRate(const EmeaMarinePremiumInput& in) const {
    const double rate = lookup("EMEA_MARINE_PREMIUM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaMarinePremiumRater::validate(const EmeaMarinePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaMarinePremiumRater::rateReserveForTerm(const EmeaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PREMIUM.RESERVEFORTERM", 0.95);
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

double EmeaMarinePremiumRater::rateDiscountByRoute(const EmeaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PREMIUM.DISCOUNTBYROUTE", 1.25);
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

double EmeaMarinePremiumRater::rateBrokerageByRoute(const EmeaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PREMIUM.BROKERAGEBYROUTE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePremiumRater::rateSurchargeForTerm(const EmeaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PREMIUM.SURCHARGEFORTERM", 0.95);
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

double EmeaMarinePremiumRater::rateCommissionForTerm(const EmeaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PREMIUM.COMMISSIONFORTERM", 0.85);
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

double EmeaMarinePremiumRater::rateSurchargeByRoute(const EmeaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PREMIUM.SURCHARGEBYROUTE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePremiumRater::rateCommissionByClass(const EmeaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PREMIUM.COMMISSIONBYCLASS", 1.00);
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

double EmeaMarinePremiumRater::rateDiscountByAge(const EmeaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PREMIUM.DISCOUNTBYAGE", 1.00);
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

double EmeaMarinePremiumRater::rateLoadingByClass(const EmeaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PREMIUM.LOADINGBYCLASS", 0.95);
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

double EmeaMarinePremiumRater::rateLevyForTerm(const EmeaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PREMIUM.LEVYFORTERM", 1.00);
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

}  // namespace qnm::pricing
