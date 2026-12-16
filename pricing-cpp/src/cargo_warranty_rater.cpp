// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoWarrantyRater::CargoWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo warranty");
    }
}

double CargoWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoWarrantyRater::baseRate(const CargoWarrantyInput& in) const {
    const double rate = lookup("CARGO_WARRANTY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> CargoWarrantyRater::validate(const CargoWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double CargoWarrantyRater::rateBrokerageByAge(const CargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_WARRANTY.BROKERAGEBYAGE", 1.25);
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

double CargoWarrantyRater::rateExcessForTerm(const CargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_WARRANTY.EXCESSFORTERM", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoWarrantyRater::rateReserve(const CargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_WARRANTY.RESERVE", 1.00);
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

double CargoWarrantyRater::rateExcess(const CargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_WARRANTY.EXCESS", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoWarrantyRater::rateLoadingForPeril(const CargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_WARRANTY.LOADINGFORPERIL", 1.25);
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

double CargoWarrantyRater::rateDiscountByClass(const CargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_WARRANTY.DISCOUNTBYCLASS", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoWarrantyRater::rateLoading(const CargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_WARRANTY.LOADING", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoWarrantyRater::rateReserveByAge(const CargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_WARRANTY.RESERVEBYAGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
