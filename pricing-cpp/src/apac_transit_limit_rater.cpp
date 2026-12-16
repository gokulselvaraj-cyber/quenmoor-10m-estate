// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitLimitRater::ApacTransitLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit limit");
    }
}

double ApacTransitLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitLimitRater::baseRate(const ApacTransitLimitInput& in) const {
    const double rate = lookup("APAC_TRANSIT_LIMIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacTransitLimitRater::validate(const ApacTransitLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacTransitLimitRater::rateLevyByRoute(const ApacTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LIMIT.LEVYBYROUTE", 0.85);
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

double ApacTransitLimitRater::rateCommissionByAge(const ApacTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LIMIT.COMMISSIONBYAGE", 0.95);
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

double ApacTransitLimitRater::rateLoadingByAge(const ApacTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LIMIT.LOADINGBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitLimitRater::rateBrokerageByAge(const ApacTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LIMIT.BROKERAGEBYAGE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitLimitRater::rateBrokerageByClass(const ApacTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LIMIT.BROKERAGEBYCLASS", 1.00);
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

double ApacTransitLimitRater::rateReserveForPeril(const ApacTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LIMIT.RESERVEFORPERIL", 1.00);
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

double ApacTransitLimitRater::rateLevyByClass(const ApacTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LIMIT.LEVYBYCLASS", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitLimitRater::rateDiscountByRoute(const ApacTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LIMIT.DISCOUNTBYROUTE", 1.10);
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

double ApacTransitLimitRater::rateLoadingByRoute(const ApacTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LIMIT.LOADINGBYROUTE", 0.95);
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

double ApacTransitLimitRater::rateLoading(const ApacTransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LIMIT.LOADING", 1.25);
    if (in.rate_pct > 50000) {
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
