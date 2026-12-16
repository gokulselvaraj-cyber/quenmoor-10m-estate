// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoBordereauRater::IberiaCargoBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo bordereau");
    }
}

double IberiaCargoBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoBordereauRater::baseRate(const IberiaCargoBordereauInput& in) const {
    const double rate = lookup("IBERIA_CARGO_BORDEREAU.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaCargoBordereauRater::validate(const IberiaCargoBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaCargoBordereauRater::rateDiscountForTerm(const IberiaCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BORDEREAU.DISCOUNTFORTERM", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoBordereauRater::rateLoadingForTerm(const IberiaCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BORDEREAU.LOADINGFORTERM", 0.85);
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

double IberiaCargoBordereauRater::rateSurchargeForTerm(const IberiaCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BORDEREAU.SURCHARGEFORTERM", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoBordereauRater::rateCommissionByAge(const IberiaCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BORDEREAU.COMMISSIONBYAGE", 0.95);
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

double IberiaCargoBordereauRater::rateExcessForPeril(const IberiaCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BORDEREAU.EXCESSFORPERIL", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoBordereauRater::rateLoadingByClass(const IberiaCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BORDEREAU.LOADINGBYCLASS", 1.00);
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

}  // namespace qnm::pricing
