// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitCommissionRater::TransitCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit commission");
    }
}

double TransitCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitCommissionRater::baseRate(const TransitCommissionInput& in) const {
    const double rate = lookup("TRANSIT_COMMISSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> TransitCommissionRater::validate(const TransitCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double TransitCommissionRater::rateCommissionByRoute(const TransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COMMISSION.COMMISSIONBYROUTE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCommissionRater::rateLoadingByClass(const TransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COMMISSION.LOADINGBYCLASS", 0.95);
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

double TransitCommissionRater::rateLevyByAge(const TransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COMMISSION.LEVYBYAGE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCommissionRater::rateBrokerage(const TransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COMMISSION.BROKERAGE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCommissionRater::rateDiscountByRoute(const TransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COMMISSION.DISCOUNTBYROUTE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
