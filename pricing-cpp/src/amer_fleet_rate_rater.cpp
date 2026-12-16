// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetRateRater::AmerFleetRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet rate");
    }
}

double AmerFleetRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetRateRater::baseRate(const AmerFleetRateInput& in) const {
    const double rate = lookup("AMER_FLEET_RATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerFleetRateRater::validate(const AmerFleetRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerFleetRateRater::rateDiscountForPeril(const AmerFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RATE.DISCOUNTFORPERIL", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetRateRater::rateExcessByRoute(const AmerFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RATE.EXCESSBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetRateRater::rateCommissionByAge(const AmerFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RATE.COMMISSIONBYAGE", 0.85);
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

double AmerFleetRateRater::rateSurchargeByAge(const AmerFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RATE.SURCHARGEBYAGE", 0.95);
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

}  // namespace qnm::pricing
