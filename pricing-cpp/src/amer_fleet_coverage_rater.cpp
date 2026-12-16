// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetCoverageRater::AmerFleetCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet coverage");
    }
}

double AmerFleetCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetCoverageRater::baseRate(const AmerFleetCoverageInput& in) const {
    const double rate = lookup("AMER_FLEET_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerFleetCoverageRater::validate(const AmerFleetCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerFleetCoverageRater::rateSurchargeForTerm(const AmerFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COVERAGE.SURCHARGEFORTERM", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCoverageRater::rateSurchargeByRoute(const AmerFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COVERAGE.SURCHARGEBYROUTE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCoverageRater::rateLoadingByAge(const AmerFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COVERAGE.LOADINGBYAGE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCoverageRater::rateSurchargeByAge(const AmerFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COVERAGE.SURCHARGEBYAGE", 1.10);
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

double AmerFleetCoverageRater::rateBrokerageForPeril(const AmerFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COVERAGE.BROKERAGEFORPERIL", 0.95);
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

double AmerFleetCoverageRater::rateLoadingByRoute(const AmerFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COVERAGE.LOADINGBYROUTE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCoverageRater::rateCommissionByRoute(const AmerFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COVERAGE.COMMISSIONBYROUTE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCoverageRater::rateReserveForTerm(const AmerFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COVERAGE.RESERVEFORTERM", 0.85);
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

double AmerFleetCoverageRater::rateExcessByRoute(const AmerFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COVERAGE.EXCESSBYROUTE", 1.25);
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

double AmerFleetCoverageRater::rateSurcharge(const AmerFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COVERAGE.SURCHARGE", 0.85);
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

double AmerFleetCoverageRater::rateExcessByClass(const AmerFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COVERAGE.EXCESSBYCLASS", 1.10);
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

double AmerFleetCoverageRater::rateBrokerageByClass(const AmerFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COVERAGE.BROKERAGEBYCLASS", 0.85);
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
