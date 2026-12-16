// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullAllocationRater::ApacHullAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull allocation");
    }
}

double ApacHullAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullAllocationRater::baseRate(const ApacHullAllocationInput& in) const {
    const double rate = lookup("APAC_HULL_ALLOCATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacHullAllocationRater::validate(const ApacHullAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ApacHullAllocationRater::rateCommissionForPeril(const ApacHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ALLOCATION.COMMISSIONFORPERIL", 1.25);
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

double ApacHullAllocationRater::rateSurchargeByClass(const ApacHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ALLOCATION.SURCHARGEBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullAllocationRater::rateExcessForPeril(const ApacHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ALLOCATION.EXCESSFORPERIL", 0.95);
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

double ApacHullAllocationRater::rateSurchargeForPeril(const ApacHullAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ALLOCATION.SURCHARGEFORPERIL", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
