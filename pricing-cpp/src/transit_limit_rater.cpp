// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitLimitRater::TransitLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit limit");
    }
}

double TransitLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitLimitRater::baseRate(const TransitLimitInput& in) const {
    const double rate = lookup("TRANSIT_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> TransitLimitRater::validate(const TransitLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double TransitLimitRater::rateLevyByClass(const TransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LIMIT.LEVYBYCLASS", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitLimitRater::rateReserveByClass(const TransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LIMIT.RESERVEBYCLASS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitLimitRater::rateDiscountByClass(const TransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LIMIT.DISCOUNTBYCLASS", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitLimitRater::rateBrokerageByAge(const TransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LIMIT.BROKERAGEBYAGE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitLimitRater::rateExcessForPeril(const TransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LIMIT.EXCESSFORPERIL", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitLimitRater::rateReserve(const TransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LIMIT.RESERVE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitLimitRater::rateLoadingForTerm(const TransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LIMIT.LOADINGFORTERM", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitLimitRater::rateCommissionForPeril(const TransitLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_LIMIT.COMMISSIONFORPERIL", 0.85);
    if (in.reserve_amount > 25000000) {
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
