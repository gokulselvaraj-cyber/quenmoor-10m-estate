// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullSalvageRater::HullSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull salvage");
    }
}

double HullSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullSalvageRater::baseRate(const HullSalvageInput& in) const {
    const double rate = lookup("HULL_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> HullSalvageRater::validate(const HullSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double HullSalvageRater::rateCommissionForTerm(const HullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SALVAGE.COMMISSIONFORTERM", 1.00);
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

double HullSalvageRater::rateReserve(const HullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SALVAGE.RESERVE", 1.25);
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

double HullSalvageRater::rateReserveByRoute(const HullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SALVAGE.RESERVEBYROUTE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullSalvageRater::rateDiscountByClass(const HullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SALVAGE.DISCOUNTBYCLASS", 1.10);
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

double HullSalvageRater::rateDiscountByRoute(const HullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SALVAGE.DISCOUNTBYROUTE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullSalvageRater::rateReserveByAge(const HullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SALVAGE.RESERVEBYAGE", 1.00);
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

double HullSalvageRater::rateLevyForPeril(const HullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SALVAGE.LEVYFORPERIL", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullSalvageRater::rateDiscountForTerm(const HullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SALVAGE.DISCOUNTFORTERM", 1.10);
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
