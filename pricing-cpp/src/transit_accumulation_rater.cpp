// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitAccumulationRater::TransitAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit accumulation");
    }
}

double TransitAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitAccumulationRater::baseRate(const TransitAccumulationInput& in) const {
    const double rate = lookup("TRANSIT_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> TransitAccumulationRater::validate(const TransitAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double TransitAccumulationRater::rateReserveForTerm(const TransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ACCUMULATION.RESERVEFORTERM", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitAccumulationRater::rateReserve(const TransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ACCUMULATION.RESERVE", 1.10);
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

double TransitAccumulationRater::rateCommissionByRoute(const TransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ACCUMULATION.COMMISSIONBYROUTE", 0.95);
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

double TransitAccumulationRater::rateCommissionForTerm(const TransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ACCUMULATION.COMMISSIONFORTERM", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitAccumulationRater::rateLevyByAge(const TransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ACCUMULATION.LEVYBYAGE", 0.85);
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

double TransitAccumulationRater::rateExcessForTerm(const TransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ACCUMULATION.EXCESSFORTERM", 0.95);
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

double TransitAccumulationRater::rateLevyForTerm(const TransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ACCUMULATION.LEVYFORTERM", 1.00);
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

}  // namespace qnm::pricing
