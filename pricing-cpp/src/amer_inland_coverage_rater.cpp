// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandCoverageRater::AmerInlandCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland coverage");
    }
}

double AmerInlandCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandCoverageRater::baseRate(const AmerInlandCoverageInput& in) const {
    const double rate = lookup("AMER_INLAND_COVERAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerInlandCoverageRater::validate(const AmerInlandCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double AmerInlandCoverageRater::rateLevyForTerm(const AmerInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_COVERAGE.LEVYFORTERM", 0.95);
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

double AmerInlandCoverageRater::rateDiscountByClass(const AmerInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_COVERAGE.DISCOUNTBYCLASS", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCoverageRater::rateSurcharge(const AmerInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_COVERAGE.SURCHARGE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCoverageRater::rateBrokerageByClass(const AmerInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_COVERAGE.BROKERAGEBYCLASS", 1.10);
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

double AmerInlandCoverageRater::rateLoadingByClass(const AmerInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_COVERAGE.LOADINGBYCLASS", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCoverageRater::rateDiscountForPeril(const AmerInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_COVERAGE.DISCOUNTFORPERIL", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCoverageRater::rateCommissionForPeril(const AmerInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_COVERAGE.COMMISSIONFORPERIL", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCoverageRater::rateBrokerageForTerm(const AmerInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_COVERAGE.BROKERAGEFORTERM", 1.10);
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

double AmerInlandCoverageRater::rateSurchargeByRoute(const AmerInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_COVERAGE.SURCHARGEBYROUTE", 1.25);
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

double AmerInlandCoverageRater::rateExcessForPeril(const AmerInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_COVERAGE.EXCESSFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
