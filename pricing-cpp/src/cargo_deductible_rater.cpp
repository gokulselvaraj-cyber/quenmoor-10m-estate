// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoDeductibleRater::CargoDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo deductible");
    }
}

double CargoDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoDeductibleRater::baseRate(const CargoDeductibleInput& in) const {
    const double rate = lookup("CARGO_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> CargoDeductibleRater::validate(const CargoDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double CargoDeductibleRater::rateDiscountByRoute(const CargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DEDUCTIBLE.DISCOUNTBYROUTE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoDeductibleRater::rateReserveByAge(const CargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DEDUCTIBLE.RESERVEBYAGE", 0.95);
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

double CargoDeductibleRater::rateDiscountByClass(const CargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DEDUCTIBLE.DISCOUNTBYCLASS", 1.10);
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

double CargoDeductibleRater::rateExcessByRoute(const CargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DEDUCTIBLE.EXCESSBYROUTE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
