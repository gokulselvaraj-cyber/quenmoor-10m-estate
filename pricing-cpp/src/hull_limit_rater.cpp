// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullLimitRater::HullLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull limit");
    }
}

double HullLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullLimitRater::baseRate(const HullLimitInput& in) const {
    const double rate = lookup("HULL_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> HullLimitRater::validate(const HullLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double HullLimitRater::rateCommissionForPeril(const HullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LIMIT.COMMISSIONFORPERIL", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullLimitRater::rateLoadingByClass(const HullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LIMIT.LOADINGBYCLASS", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullLimitRater::rateLoadingForTerm(const HullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LIMIT.LOADINGFORTERM", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullLimitRater::rateLoadingByAge(const HullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LIMIT.LOADINGBYAGE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullLimitRater::rateLevyByClass(const HullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LIMIT.LEVYBYCLASS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullLimitRater::rateDiscountByAge(const HullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LIMIT.DISCOUNTBYAGE", 1.25);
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

double HullLimitRater::rateReserveForPeril(const HullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LIMIT.RESERVEFORPERIL", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
