// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoClaimRater::GulfCargoClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo claim");
    }
}

double GulfCargoClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoClaimRater::baseRate(const GulfCargoClaimInput& in) const {
    const double rate = lookup("GULF_CARGO_CLAIM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfCargoClaimRater::validate(const GulfCargoClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double GulfCargoClaimRater::rateLoadingForPeril(const GulfCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CLAIM.LOADINGFORPERIL", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoClaimRater::rateLevyForTerm(const GulfCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CLAIM.LEVYFORTERM", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoClaimRater::rateBrokerageByAge(const GulfCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CLAIM.BROKERAGEBYAGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoClaimRater::rateDiscountForPeril(const GulfCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CLAIM.DISCOUNTFORPERIL", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoClaimRater::rateReserveByClass(const GulfCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CLAIM.RESERVEBYCLASS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
