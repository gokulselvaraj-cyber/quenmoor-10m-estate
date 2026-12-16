// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullLimitRater::IberiaHullLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull limit");
    }
}

double IberiaHullLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullLimitRater::baseRate(const IberiaHullLimitInput& in) const {
    const double rate = lookup("IBERIA_HULL_LIMIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaHullLimitRater::validate(const IberiaHullLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaHullLimitRater::rateExcess(const IberiaHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LIMIT.EXCESS", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLimitRater::rateLevyForPeril(const IberiaHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LIMIT.LEVYFORPERIL", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLimitRater::rateDiscountForPeril(const IberiaHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LIMIT.DISCOUNTFORPERIL", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLimitRater::rateExcessForPeril(const IberiaHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LIMIT.EXCESSFORPERIL", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLimitRater::rateSurchargeByAge(const IberiaHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LIMIT.SURCHARGEBYAGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLimitRater::rateSurchargeForPeril(const IberiaHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LIMIT.SURCHARGEFORPERIL", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLimitRater::rateBrokerage(const IberiaHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LIMIT.BROKERAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLimitRater::rateSurchargeByClass(const IberiaHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LIMIT.SURCHARGEBYCLASS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLimitRater::rateExcessForTerm(const IberiaHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LIMIT.EXCESSFORTERM", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLimitRater::rateSurchargeByRoute(const IberiaHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LIMIT.SURCHARGEBYROUTE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLimitRater::rateDiscount(const IberiaHullLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LIMIT.DISCOUNT", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
