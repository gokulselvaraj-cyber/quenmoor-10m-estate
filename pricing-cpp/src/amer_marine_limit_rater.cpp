// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineLimitRater::AmerMarineLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine limit");
    }
}

double AmerMarineLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineLimitRater::baseRate(const AmerMarineLimitInput& in) const {
    const double rate = lookup("AMER_MARINE_LIMIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerMarineLimitRater::validate(const AmerMarineLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerMarineLimitRater::rateExcessForTerm(const AmerMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LIMIT.EXCESSFORTERM", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLimitRater::rateLoadingByClass(const AmerMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LIMIT.LOADINGBYCLASS", 1.10);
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

double AmerMarineLimitRater::rateReserveByClass(const AmerMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LIMIT.RESERVEBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLimitRater::rateDiscountForPeril(const AmerMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LIMIT.DISCOUNTFORPERIL", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLimitRater::rateSurchargeForTerm(const AmerMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LIMIT.SURCHARGEFORTERM", 1.25);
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

double AmerMarineLimitRater::rateBrokerageForPeril(const AmerMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LIMIT.BROKERAGEFORPERIL", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLimitRater::rateExcessForPeril(const AmerMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LIMIT.EXCESSFORPERIL", 1.10);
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

double AmerMarineLimitRater::rateExcessByRoute(const AmerMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LIMIT.EXCESSBYROUTE", 1.25);
    if (in.priority > 1000000) {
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
