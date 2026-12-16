// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineLimitRater::MarineLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine limit");
    }
}

double MarineLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineLimitRater::baseRate(const MarineLimitInput& in) const {
    const double rate = lookup("MARINE_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> MarineLimitRater::validate(const MarineLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double MarineLimitRater::rateLevyByAge(const MarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LIMIT.LEVYBYAGE", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineLimitRater::rateReserveForTerm(const MarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LIMIT.RESERVEFORTERM", 1.00);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineLimitRater::rateCommissionByAge(const MarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LIMIT.COMMISSIONBYAGE", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineLimitRater::rateLoadingByRoute(const MarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LIMIT.LOADINGBYROUTE", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineLimitRater::rateReserveByClass(const MarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LIMIT.RESERVEBYCLASS", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineLimitRater::rateExcessByClass(const MarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LIMIT.EXCESSBYCLASS", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineLimitRater::rateExcessByAge(const MarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LIMIT.EXCESSBYAGE", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
