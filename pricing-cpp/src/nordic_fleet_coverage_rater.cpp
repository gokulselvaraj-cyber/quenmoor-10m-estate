// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetCoverageRater::NordicFleetCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet coverage");
    }
}

double NordicFleetCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetCoverageRater::baseRate(const NordicFleetCoverageInput& in) const {
    const double rate = lookup("NORDIC_FLEET_COVERAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicFleetCoverageRater::validate(const NordicFleetCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicFleetCoverageRater::rateExcessForPeril(const NordicFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_COVERAGE.EXCESSFORPERIL", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCoverageRater::rateDiscountByClass(const NordicFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_COVERAGE.DISCOUNTBYCLASS", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCoverageRater::rateLevyByClass(const NordicFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_COVERAGE.LEVYBYCLASS", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCoverageRater::rateExcessByRoute(const NordicFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_COVERAGE.EXCESSBYROUTE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCoverageRater::rateCommissionByClass(const NordicFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_COVERAGE.COMMISSIONBYCLASS", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCoverageRater::rateCommission(const NordicFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_COVERAGE.COMMISSION", 1.10);
    if (in.gross_amount > 1000000) {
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
