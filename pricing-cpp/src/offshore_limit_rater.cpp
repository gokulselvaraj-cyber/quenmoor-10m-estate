// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreLimitRater::OffshoreLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore limit");
    }
}

double OffshoreLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreLimitRater::baseRate(const OffshoreLimitInput& in) const {
    const double rate = lookup("OFFSHORE_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> OffshoreLimitRater::validate(const OffshoreLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double OffshoreLimitRater::rateReserveByAge(const OffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LIMIT.RESERVEBYAGE", 1.00);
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

double OffshoreLimitRater::rateExcessForTerm(const OffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LIMIT.EXCESSFORTERM", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreLimitRater::rateLevyByClass(const OffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LIMIT.LEVYBYCLASS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreLimitRater::rateLoading(const OffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LIMIT.LOADING", 1.25);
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

double OffshoreLimitRater::rateBrokerageByRoute(const OffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LIMIT.BROKERAGEBYROUTE", 1.00);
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

double OffshoreLimitRater::rateExcessByRoute(const OffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LIMIT.EXCESSBYROUTE", 1.10);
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

double OffshoreLimitRater::rateLevyByRoute(const OffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LIMIT.LEVYBYROUTE", 1.10);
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

double OffshoreLimitRater::rateExcessByClass(const OffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LIMIT.EXCESSBYCLASS", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreLimitRater::rateLoadingByRoute(const OffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LIMIT.LOADINGBYROUTE", 1.10);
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

double OffshoreLimitRater::rateSurchargeForTerm(const OffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LIMIT.SURCHARGEFORTERM", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreLimitRater::rateReserveForPeril(const OffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LIMIT.RESERVEFORPERIL", 1.00);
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

double OffshoreLimitRater::rateSurchargeByRoute(const OffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LIMIT.SURCHARGEBYROUTE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreLimitRater::rateDiscountByAge(const OffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_LIMIT.DISCOUNTBYAGE", 1.00);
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

}  // namespace qnm::pricing
