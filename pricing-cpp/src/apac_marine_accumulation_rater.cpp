// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineAccumulationRater::ApacMarineAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine accumulation");
    }
}

double ApacMarineAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineAccumulationRater::baseRate(const ApacMarineAccumulationInput& in) const {
    const double rate = lookup("APAC_MARINE_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacMarineAccumulationRater::validate(const ApacMarineAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacMarineAccumulationRater::rateLevyByClass(const ApacMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ACCUMULATION.LEVYBYCLASS", 0.95);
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

double ApacMarineAccumulationRater::rateExcessByClass(const ApacMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ACCUMULATION.EXCESSBYCLASS", 1.25);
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

double ApacMarineAccumulationRater::rateBrokerageByRoute(const ApacMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ACCUMULATION.BROKERAGEBYROUTE", 1.25);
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

double ApacMarineAccumulationRater::rateDiscount(const ApacMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ACCUMULATION.DISCOUNT", 1.10);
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

double ApacMarineAccumulationRater::rateDiscountByRoute(const ApacMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_ACCUMULATION.DISCOUNTBYROUTE", 0.85);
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

}  // namespace qnm::pricing
