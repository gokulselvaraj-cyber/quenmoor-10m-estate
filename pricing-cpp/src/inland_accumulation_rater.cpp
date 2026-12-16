// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandAccumulationRater::InlandAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland accumulation");
    }
}

double InlandAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandAccumulationRater::baseRate(const InlandAccumulationInput& in) const {
    const double rate = lookup("INLAND_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> InlandAccumulationRater::validate(const InlandAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double InlandAccumulationRater::rateLoading(const InlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ACCUMULATION.LOADING", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandAccumulationRater::rateBrokerageForTerm(const InlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ACCUMULATION.BROKERAGEFORTERM", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandAccumulationRater::rateBrokerageByAge(const InlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ACCUMULATION.BROKERAGEBYAGE", 1.10);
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

double InlandAccumulationRater::rateDiscountForTerm(const InlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ACCUMULATION.DISCOUNTFORTERM", 1.10);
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

}  // namespace qnm::pricing
