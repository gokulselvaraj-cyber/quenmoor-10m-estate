// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreLimitRater::GulfOffshoreLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore limit");
    }
}

double GulfOffshoreLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreLimitRater::baseRate(const GulfOffshoreLimitInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_LIMIT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfOffshoreLimitRater::validate(const GulfOffshoreLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double GulfOffshoreLimitRater::rateCommission(const GulfOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LIMIT.COMMISSION", 1.00);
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

double GulfOffshoreLimitRater::rateExcess(const GulfOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LIMIT.EXCESS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreLimitRater::rateDiscountByAge(const GulfOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LIMIT.DISCOUNTBYAGE", 1.10);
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

double GulfOffshoreLimitRater::rateReserveByAge(const GulfOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LIMIT.RESERVEBYAGE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreLimitRater::rateReserveByRoute(const GulfOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LIMIT.RESERVEBYROUTE", 0.85);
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

double GulfOffshoreLimitRater::rateDiscount(const GulfOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LIMIT.DISCOUNT", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreLimitRater::rateBrokerage(const GulfOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LIMIT.BROKERAGE", 1.00);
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

double GulfOffshoreLimitRater::rateReserveForPeril(const GulfOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LIMIT.RESERVEFORPERIL", 1.25);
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

double GulfOffshoreLimitRater::rateLoadingByAge(const GulfOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LIMIT.LOADINGBYAGE", 0.85);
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

double GulfOffshoreLimitRater::rateSurchargeByRoute(const GulfOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LIMIT.SURCHARGEBYROUTE", 0.85);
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

double GulfOffshoreLimitRater::rateBrokerageByAge(const GulfOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LIMIT.BROKERAGEBYAGE", 1.25);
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

double GulfOffshoreLimitRater::rateLoadingByClass(const GulfOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LIMIT.LOADINGBYCLASS", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
