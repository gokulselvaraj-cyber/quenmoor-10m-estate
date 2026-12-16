// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandClaimRater::NordicInlandClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland claim");
    }
}

double NordicInlandClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandClaimRater::baseRate(const NordicInlandClaimInput& in) const {
    const double rate = lookup("NORDIC_INLAND_CLAIM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicInlandClaimRater::validate(const NordicInlandClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicInlandClaimRater::rateSurcharge(const NordicInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CLAIM.SURCHARGE", 1.10);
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

double NordicInlandClaimRater::rateExcessByRoute(const NordicInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CLAIM.EXCESSBYROUTE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandClaimRater::rateReserveByClass(const NordicInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CLAIM.RESERVEBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandClaimRater::rateDiscount(const NordicInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CLAIM.DISCOUNT", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandClaimRater::rateExcessByClass(const NordicInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CLAIM.EXCESSBYCLASS", 0.85);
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

double NordicInlandClaimRater::rateLoadingByRoute(const NordicInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CLAIM.LOADINGBYROUTE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandClaimRater::rateExcessForPeril(const NordicInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CLAIM.EXCESSFORPERIL", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
