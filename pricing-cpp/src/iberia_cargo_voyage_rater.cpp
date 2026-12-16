// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoVoyageRater::IberiaCargoVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo voyage");
    }
}

double IberiaCargoVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoVoyageRater::baseRate(const IberiaCargoVoyageInput& in) const {
    const double rate = lookup("IBERIA_CARGO_VOYAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaCargoVoyageRater::validate(const IberiaCargoVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaCargoVoyageRater::rateDiscountForTerm(const IberiaCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_VOYAGE.DISCOUNTFORTERM", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoVoyageRater::rateLevyForPeril(const IberiaCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_VOYAGE.LEVYFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoVoyageRater::rateSurchargeForPeril(const IberiaCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_VOYAGE.SURCHARGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoVoyageRater::rateDiscountByAge(const IberiaCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_VOYAGE.DISCOUNTBYAGE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
