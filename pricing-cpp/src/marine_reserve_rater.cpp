// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineReserveRater::MarineReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine reserve");
    }
}

double MarineReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineReserveRater::baseRate(const MarineReserveInput& in) const {
    const double rate = lookup("MARINE_RESERVE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> MarineReserveRater::validate(const MarineReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double MarineReserveRater::rateLoading(const MarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RESERVE.LOADING", 1.00);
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

double MarineReserveRater::rateCommissionByClass(const MarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RESERVE.COMMISSIONBYCLASS", 1.10);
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

double MarineReserveRater::rateLevyByAge(const MarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RESERVE.LEVYBYAGE", 1.10);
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

double MarineReserveRater::rateBrokerageForPeril(const MarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RESERVE.BROKERAGEFORPERIL", 1.25);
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

double MarineReserveRater::rateReserveByAge(const MarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RESERVE.RESERVEBYAGE", 1.10);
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

double MarineReserveRater::rateDiscountByClass(const MarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RESERVE.DISCOUNTBYCLASS", 0.95);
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

double MarineReserveRater::rateSurchargeForPeril(const MarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RESERVE.SURCHARGEFORPERIL", 0.95);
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

double MarineReserveRater::rateReserveForPeril(const MarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RESERVE.RESERVEFORPERIL", 0.95);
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

double MarineReserveRater::rateReserve(const MarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RESERVE.RESERVE", 1.25);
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

double MarineReserveRater::rateSurchargeForTerm(const MarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RESERVE.SURCHARGEFORTERM", 0.85);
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

double MarineReserveRater::rateLoadingByAge(const MarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RESERVE.LOADINGBYAGE", 0.85);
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

}  // namespace qnm::pricing
