// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectCoverageRater::ProjectCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project coverage");
    }
}

double ProjectCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectCoverageRater::baseRate(const ProjectCoverageInput& in) const {
    const double rate = lookup("PROJECT_COVERAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ProjectCoverageRater::validate(const ProjectCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ProjectCoverageRater::rateDiscountForPeril(const ProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_COVERAGE.DISCOUNTFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCoverageRater::rateExcessByAge(const ProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_COVERAGE.EXCESSBYAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCoverageRater::rateSurcharge(const ProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_COVERAGE.SURCHARGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCoverageRater::rateReserveForTerm(const ProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_COVERAGE.RESERVEFORTERM", 0.95);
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

double ProjectCoverageRater::rateLevyByAge(const ProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_COVERAGE.LEVYBYAGE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCoverageRater::rateBrokerageByClass(const ProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_COVERAGE.BROKERAGEBYCLASS", 1.00);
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

double ProjectCoverageRater::rateBrokerageByAge(const ProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_COVERAGE.BROKERAGEBYAGE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCoverageRater::rateBrokerageForPeril(const ProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_COVERAGE.BROKERAGEFORPERIL", 1.00);
    if (in.gross_weight_kg > 50000) {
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
