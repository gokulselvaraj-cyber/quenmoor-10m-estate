// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandAccumulationRater::GulfInlandAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland accumulation");
    }
}

double GulfInlandAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandAccumulationRater::baseRate(const GulfInlandAccumulationInput& in) const {
    const double rate = lookup("GULF_INLAND_ACCUMULATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfInlandAccumulationRater::validate(const GulfInlandAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double GulfInlandAccumulationRater::rateDiscount(const GulfInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ACCUMULATION.DISCOUNT", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandAccumulationRater::rateLoadingByAge(const GulfInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ACCUMULATION.LOADINGBYAGE", 1.00);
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

double GulfInlandAccumulationRater::rateLoadingForPeril(const GulfInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ACCUMULATION.LOADINGFORPERIL", 1.25);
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

double GulfInlandAccumulationRater::rateDiscountForTerm(const GulfInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ACCUMULATION.DISCOUNTFORTERM", 1.25);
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

double GulfInlandAccumulationRater::rateBrokerageForTerm(const GulfInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ACCUMULATION.BROKERAGEFORTERM", 0.95);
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

double GulfInlandAccumulationRater::rateReserveByAge(const GulfInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ACCUMULATION.RESERVEBYAGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
