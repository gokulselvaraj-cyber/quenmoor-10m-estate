// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreLimitRater::AmerOffshoreLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore limit");
    }
}

double AmerOffshoreLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreLimitRater::baseRate(const AmerOffshoreLimitInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_LIMIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerOffshoreLimitRater::validate(const AmerOffshoreLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double AmerOffshoreLimitRater::rateSurchargeByClass(const AmerOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_LIMIT.SURCHARGEBYCLASS", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreLimitRater::rateDiscountByAge(const AmerOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_LIMIT.DISCOUNTBYAGE", 1.25);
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

double AmerOffshoreLimitRater::rateBrokerageByAge(const AmerOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_LIMIT.BROKERAGEBYAGE", 1.25);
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

double AmerOffshoreLimitRater::rateLevy(const AmerOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_LIMIT.LEVY", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreLimitRater::rateReserveForPeril(const AmerOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_LIMIT.RESERVEFORPERIL", 0.85);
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

double AmerOffshoreLimitRater::rateSurchargeForTerm(const AmerOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_LIMIT.SURCHARGEFORTERM", 1.10);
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

double AmerOffshoreLimitRater::rateExcessForPeril(const AmerOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_LIMIT.EXCESSFORPERIL", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreLimitRater::rateReserveByAge(const AmerOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_LIMIT.RESERVEBYAGE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreLimitRater::rateExcessForTerm(const AmerOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_LIMIT.EXCESSFORTERM", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
