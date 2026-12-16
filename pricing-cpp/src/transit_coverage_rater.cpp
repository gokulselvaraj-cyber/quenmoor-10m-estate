// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitCoverageRater::TransitCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit coverage");
    }
}

double TransitCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitCoverageRater::baseRate(const TransitCoverageInput& in) const {
    const double rate = lookup("TRANSIT_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> TransitCoverageRater::validate(const TransitCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double TransitCoverageRater::rateLoading(const TransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COVERAGE.LOADING", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCoverageRater::rateSurchargeByAge(const TransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COVERAGE.SURCHARGEBYAGE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCoverageRater::rateCommissionForPeril(const TransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COVERAGE.COMMISSIONFORPERIL", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCoverageRater::rateCommission(const TransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COVERAGE.COMMISSION", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCoverageRater::rateLevyForPeril(const TransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COVERAGE.LEVYFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCoverageRater::rateLoadingByAge(const TransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COVERAGE.LOADINGBYAGE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCoverageRater::rateLevy(const TransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COVERAGE.LEVY", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCoverageRater::rateCommissionByRoute(const TransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COVERAGE.COMMISSIONBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCoverageRater::rateLoadingForPeril(const TransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COVERAGE.LOADINGFORPERIL", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCoverageRater::rateBrokerage(const TransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COVERAGE.BROKERAGE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCoverageRater::rateCommissionByClass(const TransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COVERAGE.COMMISSIONBYCLASS", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCoverageRater::rateDiscount(const TransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COVERAGE.DISCOUNT", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCoverageRater::rateSurchargeByRoute(const TransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_COVERAGE.SURCHARGEBYROUTE", 1.00);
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

}  // namespace qnm::pricing
