// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitCoverageRater::GulfTransitCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit coverage");
    }
}

double GulfTransitCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitCoverageRater::baseRate(const GulfTransitCoverageInput& in) const {
    const double rate = lookup("GULF_TRANSIT_COVERAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfTransitCoverageRater::validate(const GulfTransitCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double GulfTransitCoverageRater::rateSurcharge(const GulfTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COVERAGE.SURCHARGE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitCoverageRater::rateReserveByRoute(const GulfTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COVERAGE.RESERVEBYROUTE", 0.85);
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

double GulfTransitCoverageRater::rateCommissionByClass(const GulfTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COVERAGE.COMMISSIONBYCLASS", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitCoverageRater::rateDiscountForTerm(const GulfTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COVERAGE.DISCOUNTFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitCoverageRater::rateDiscountByAge(const GulfTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COVERAGE.DISCOUNTBYAGE", 1.25);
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

double GulfTransitCoverageRater::rateLevyByAge(const GulfTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COVERAGE.LEVYBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitCoverageRater::rateSurchargeForPeril(const GulfTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COVERAGE.SURCHARGEFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitCoverageRater::rateLoading(const GulfTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COVERAGE.LOADING", 1.25);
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

double GulfTransitCoverageRater::rateExcessByClass(const GulfTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COVERAGE.EXCESSBYCLASS", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitCoverageRater::rateLoadingByRoute(const GulfTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COVERAGE.LOADINGBYROUTE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitCoverageRater::rateLevyForTerm(const GulfTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COVERAGE.LEVYFORTERM", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
