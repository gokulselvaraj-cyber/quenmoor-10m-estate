// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitCoverageRater::AmerTransitCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit coverage");
    }
}

double AmerTransitCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitCoverageRater::baseRate(const AmerTransitCoverageInput& in) const {
    const double rate = lookup("AMER_TRANSIT_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerTransitCoverageRater::validate(const AmerTransitCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerTransitCoverageRater::rateSurchargeByRoute(const AmerTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COVERAGE.SURCHARGEBYROUTE", 1.10);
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

double AmerTransitCoverageRater::rateSurchargeByClass(const AmerTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COVERAGE.SURCHARGEBYCLASS", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCoverageRater::rateReserve(const AmerTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COVERAGE.RESERVE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCoverageRater::rateLoadingByRoute(const AmerTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COVERAGE.LOADINGBYROUTE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCoverageRater::rateDiscountByAge(const AmerTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COVERAGE.DISCOUNTBYAGE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCoverageRater::rateReserveByRoute(const AmerTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COVERAGE.RESERVEBYROUTE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCoverageRater::rateDiscount(const AmerTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_COVERAGE.DISCOUNT", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
