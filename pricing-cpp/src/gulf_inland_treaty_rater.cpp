// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandTreatyRater::GulfInlandTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland treaty");
    }
}

double GulfInlandTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandTreatyRater::baseRate(const GulfInlandTreatyInput& in) const {
    const double rate = lookup("GULF_INLAND_TREATY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfInlandTreatyRater::validate(const GulfInlandTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double GulfInlandTreatyRater::rateLevyForTerm(const GulfInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_TREATY.LEVYFORTERM", 1.25);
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

double GulfInlandTreatyRater::rateLevyByAge(const GulfInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_TREATY.LEVYBYAGE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandTreatyRater::rateSurcharge(const GulfInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_TREATY.SURCHARGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandTreatyRater::rateDiscountForTerm(const GulfInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_TREATY.DISCOUNTFORTERM", 0.85);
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

double GulfInlandTreatyRater::rateLoadingByRoute(const GulfInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_TREATY.LOADINGBYROUTE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandTreatyRater::rateDiscount(const GulfInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_TREATY.DISCOUNT", 1.10);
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

double GulfInlandTreatyRater::rateCommissionForPeril(const GulfInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_TREATY.COMMISSIONFORPERIL", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandTreatyRater::rateBrokerage(const GulfInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_TREATY.BROKERAGE", 1.10);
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

double GulfInlandTreatyRater::rateDiscountByRoute(const GulfInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_TREATY.DISCOUNTBYROUTE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandTreatyRater::rateLoadingByClass(const GulfInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_TREATY.LOADINGBYCLASS", 0.95);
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

double GulfInlandTreatyRater::rateLoadingByAge(const GulfInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_TREATY.LOADINGBYAGE", 0.85);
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

}  // namespace qnm::pricing
