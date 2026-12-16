// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoDeductibleRater::EmeaCargoDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo deductible");
    }
}

double EmeaCargoDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoDeductibleRater::baseRate(const EmeaCargoDeductibleInput& in) const {
    const double rate = lookup("EMEA_CARGO_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaCargoDeductibleRater::validate(const EmeaCargoDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaCargoDeductibleRater::rateReserveForTerm(const EmeaCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_DEDUCTIBLE.RESERVEFORTERM", 0.95);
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

double EmeaCargoDeductibleRater::rateCommissionByRoute(const EmeaCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_DEDUCTIBLE.COMMISSIONBYROUTE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoDeductibleRater::rateLevyByClass(const EmeaCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_DEDUCTIBLE.LEVYBYCLASS", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoDeductibleRater::rateCommissionByClass(const EmeaCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_DEDUCTIBLE.COMMISSIONBYCLASS", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
