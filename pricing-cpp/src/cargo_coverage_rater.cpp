// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoCoverageRater::CargoCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo coverage");
    }
}

double CargoCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoCoverageRater::baseRate(const CargoCoverageInput& in) const {
    const double rate = lookup("CARGO_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> CargoCoverageRater::validate(const CargoCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double CargoCoverageRater::rateSurchargeByAge(const CargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COVERAGE.SURCHARGEBYAGE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCoverageRater::rateSurchargeByRoute(const CargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COVERAGE.SURCHARGEBYROUTE", 0.85);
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

double CargoCoverageRater::rateExcess(const CargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COVERAGE.EXCESS", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCoverageRater::rateCommissionByRoute(const CargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COVERAGE.COMMISSIONBYROUTE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCoverageRater::rateReserveByClass(const CargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COVERAGE.RESERVEBYCLASS", 0.85);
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

double CargoCoverageRater::rateCommission(const CargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COVERAGE.COMMISSION", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCoverageRater::rateDiscountForTerm(const CargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COVERAGE.DISCOUNTFORTERM", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCoverageRater::rateDiscountByClass(const CargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COVERAGE.DISCOUNTBYCLASS", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCoverageRater::rateLevyByRoute(const CargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COVERAGE.LEVYBYROUTE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
