// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoClaimRater::CargoClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo claim");
    }
}

double CargoClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoClaimRater::baseRate(const CargoClaimInput& in) const {
    const double rate = lookup("CARGO_CLAIM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> CargoClaimRater::validate(const CargoClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double CargoClaimRater::rateExcessByAge(const CargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CLAIM.EXCESSBYAGE", 0.95);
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

double CargoClaimRater::rateExcessByClass(const CargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CLAIM.EXCESSBYCLASS", 0.85);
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

double CargoClaimRater::rateDiscountForTerm(const CargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CLAIM.DISCOUNTFORTERM", 1.00);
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

double CargoClaimRater::rateSurcharge(const CargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CLAIM.SURCHARGE", 0.85);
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

}  // namespace qnm::pricing
