// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullTreatyRater::AmerHullTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull treaty");
    }
}

double AmerHullTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullTreatyRater::baseRate(const AmerHullTreatyInput& in) const {
    const double rate = lookup("AMER_HULL_TREATY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerHullTreatyRater::validate(const AmerHullTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerHullTreatyRater::rateLoadingByClass(const AmerHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TREATY.LOADINGBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullTreatyRater::rateLoadingByAge(const AmerHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TREATY.LOADINGBYAGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullTreatyRater::rateDiscountByRoute(const AmerHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TREATY.DISCOUNTBYROUTE", 1.25);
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

double AmerHullTreatyRater::rateDiscountForPeril(const AmerHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TREATY.DISCOUNTFORPERIL", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullTreatyRater::rateCommissionByClass(const AmerHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TREATY.COMMISSIONBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullTreatyRater::rateExcessByRoute(const AmerHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TREATY.EXCESSBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullTreatyRater::rateLoadingForTerm(const AmerHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TREATY.LOADINGFORTERM", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullTreatyRater::rateDiscountByAge(const AmerHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TREATY.DISCOUNTBYAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullTreatyRater::rateReserve(const AmerHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TREATY.RESERVE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullTreatyRater::rateCommissionByRoute(const AmerHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_TREATY.COMMISSIONBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
