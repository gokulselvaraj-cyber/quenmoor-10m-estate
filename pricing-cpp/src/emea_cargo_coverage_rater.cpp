// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoCoverageRater::EmeaCargoCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo coverage");
    }
}

double EmeaCargoCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoCoverageRater::baseRate(const EmeaCargoCoverageInput& in) const {
    const double rate = lookup("EMEA_CARGO_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaCargoCoverageRater::validate(const EmeaCargoCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaCargoCoverageRater::rateCommissionByClass(const EmeaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COVERAGE.COMMISSIONBYCLASS", 1.00);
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

double EmeaCargoCoverageRater::rateExcessByRoute(const EmeaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COVERAGE.EXCESSBYROUTE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCoverageRater::rateSurchargeByRoute(const EmeaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COVERAGE.SURCHARGEBYROUTE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCoverageRater::rateReserve(const EmeaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COVERAGE.RESERVE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCoverageRater::rateBrokerage(const EmeaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COVERAGE.BROKERAGE", 1.10);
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

double EmeaCargoCoverageRater::rateSurchargeByClass(const EmeaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COVERAGE.SURCHARGEBYCLASS", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCoverageRater::rateLoading(const EmeaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COVERAGE.LOADING", 1.00);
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

double EmeaCargoCoverageRater::rateCommission(const EmeaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COVERAGE.COMMISSION", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCoverageRater::rateSurcharge(const EmeaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COVERAGE.SURCHARGE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCoverageRater::rateDiscountByClass(const EmeaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COVERAGE.DISCOUNTBYCLASS", 1.00);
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

double EmeaCargoCoverageRater::rateReserveByAge(const EmeaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COVERAGE.RESERVEBYAGE", 0.85);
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

double EmeaCargoCoverageRater::rateLoadingForTerm(const EmeaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COVERAGE.LOADINGFORTERM", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCoverageRater::rateDiscountForTerm(const EmeaCargoCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COVERAGE.DISCOUNTFORTERM", 1.00);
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

}  // namespace qnm::pricing
