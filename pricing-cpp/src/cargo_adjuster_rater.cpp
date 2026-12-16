// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoAdjusterRater::CargoAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo adjuster");
    }
}

double CargoAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoAdjusterRater::baseRate(const CargoAdjusterInput& in) const {
    const double rate = lookup("CARGO_ADJUSTER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> CargoAdjusterRater::validate(const CargoAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double CargoAdjusterRater::rateCommissionForPeril(const CargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ADJUSTER.COMMISSIONFORPERIL", 1.10);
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

double CargoAdjusterRater::rateCommissionByClass(const CargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ADJUSTER.COMMISSIONBYCLASS", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoAdjusterRater::rateLevyForPeril(const CargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ADJUSTER.LEVYFORPERIL", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoAdjusterRater::rateDiscountByClass(const CargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ADJUSTER.DISCOUNTBYCLASS", 1.25);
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

double CargoAdjusterRater::rateBrokerageForPeril(const CargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ADJUSTER.BROKERAGEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
