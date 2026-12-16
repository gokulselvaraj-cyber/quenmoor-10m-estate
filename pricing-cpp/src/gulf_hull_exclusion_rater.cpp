// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullExclusionRater::GulfHullExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull exclusion");
    }
}

double GulfHullExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullExclusionRater::baseRate(const GulfHullExclusionInput& in) const {
    const double rate = lookup("GULF_HULL_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfHullExclusionRater::validate(const GulfHullExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfHullExclusionRater::rateExcessByRoute(const GulfHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCLUSION.EXCESSBYROUTE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullExclusionRater::rateExcess(const GulfHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCLUSION.EXCESS", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullExclusionRater::rateDiscountByRoute(const GulfHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCLUSION.DISCOUNTBYROUTE", 1.10);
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

double GulfHullExclusionRater::rateLoadingByRoute(const GulfHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCLUSION.LOADINGBYROUTE", 1.25);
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

double GulfHullExclusionRater::rateBrokerageByRoute(const GulfHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCLUSION.BROKERAGEBYROUTE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullExclusionRater::rateDiscountForTerm(const GulfHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCLUSION.DISCOUNTFORTERM", 0.95);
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

double GulfHullExclusionRater::rateLevyForTerm(const GulfHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCLUSION.LEVYFORTERM", 0.95);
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

double GulfHullExclusionRater::rateLoadingByClass(const GulfHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCLUSION.LOADINGBYCLASS", 1.10);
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

double GulfHullExclusionRater::rateDiscountByClass(const GulfHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCLUSION.DISCOUNTBYCLASS", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullExclusionRater::rateDiscountForPeril(const GulfHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCLUSION.DISCOUNTFORPERIL", 0.95);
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

double GulfHullExclusionRater::rateReserveByAge(const GulfHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCLUSION.RESERVEBYAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullExclusionRater::rateSurchargeByRoute(const GulfHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCLUSION.SURCHARGEBYROUTE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
