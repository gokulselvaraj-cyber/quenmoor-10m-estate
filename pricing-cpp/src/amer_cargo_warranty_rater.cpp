// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoWarrantyRater::AmerCargoWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo warranty");
    }
}

double AmerCargoWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoWarrantyRater::baseRate(const AmerCargoWarrantyInput& in) const {
    const double rate = lookup("AMER_CARGO_WARRANTY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerCargoWarrantyRater::validate(const AmerCargoWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerCargoWarrantyRater::rateLevyForTerm(const AmerCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_WARRANTY.LEVYFORTERM", 0.95);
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

double AmerCargoWarrantyRater::rateDiscountByRoute(const AmerCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_WARRANTY.DISCOUNTBYROUTE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoWarrantyRater::rateLevyByAge(const AmerCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_WARRANTY.LEVYBYAGE", 1.00);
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

double AmerCargoWarrantyRater::rateReserveByRoute(const AmerCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_WARRANTY.RESERVEBYROUTE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoWarrantyRater::rateDiscount(const AmerCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_WARRANTY.DISCOUNT", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoWarrantyRater::rateExcessByAge(const AmerCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_WARRANTY.EXCESSBYAGE", 1.00);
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

}  // namespace qnm::pricing
