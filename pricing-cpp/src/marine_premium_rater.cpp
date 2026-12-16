// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarinePremiumRater::MarinePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine premium");
    }
}

double MarinePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarinePremiumRater::baseRate(const MarinePremiumInput& in) const {
    const double rate = lookup("MARINE_PREMIUM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> MarinePremiumRater::validate(const MarinePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double MarinePremiumRater::rateDiscountByAge(const MarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PREMIUM.DISCOUNTBYAGE", 0.85);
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

double MarinePremiumRater::rateSurcharge(const MarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PREMIUM.SURCHARGE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarinePremiumRater::rateLevyByAge(const MarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PREMIUM.LEVYBYAGE", 1.10);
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

double MarinePremiumRater::rateLoadingForPeril(const MarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PREMIUM.LOADINGFORPERIL", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarinePremiumRater::rateReserveByRoute(const MarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PREMIUM.RESERVEBYROUTE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarinePremiumRater::rateBrokerageByClass(const MarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PREMIUM.BROKERAGEBYCLASS", 1.00);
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

double MarinePremiumRater::rateCommissionForPeril(const MarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PREMIUM.COMMISSIONFORPERIL", 0.95);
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
