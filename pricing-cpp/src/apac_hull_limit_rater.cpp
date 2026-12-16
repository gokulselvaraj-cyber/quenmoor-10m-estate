// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullLimitRater::ApacHullLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull limit");
    }
}

double ApacHullLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullLimitRater::baseRate(const ApacHullLimitInput& in) const {
    const double rate = lookup("APAC_HULL_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacHullLimitRater::validate(const ApacHullLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double ApacHullLimitRater::rateLoadingByAge(const ApacHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LIMIT.LOADINGBYAGE", 0.85);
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

double ApacHullLimitRater::rateSurchargeForTerm(const ApacHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LIMIT.SURCHARGEFORTERM", 0.85);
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

double ApacHullLimitRater::rateLoadingForPeril(const ApacHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LIMIT.LOADINGFORPERIL", 0.85);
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

double ApacHullLimitRater::rateReserveByClass(const ApacHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LIMIT.RESERVEBYCLASS", 1.00);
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

double ApacHullLimitRater::rateLevyByRoute(const ApacHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LIMIT.LEVYBYROUTE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullLimitRater::rateExcessForPeril(const ApacHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LIMIT.EXCESSFORPERIL", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullLimitRater::rateReserve(const ApacHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LIMIT.RESERVE", 0.85);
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

double ApacHullLimitRater::rateReserveByRoute(const ApacHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LIMIT.RESERVEBYROUTE", 0.95);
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

double ApacHullLimitRater::rateLevyForTerm(const ApacHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LIMIT.LEVYFORTERM", 1.10);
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

double ApacHullLimitRater::rateLevyByAge(const ApacHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LIMIT.LEVYBYAGE", 1.00);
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

}  // namespace qnm::pricing
