// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineClaimRater::AmerMarineClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine claim");
    }
}

double AmerMarineClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineClaimRater::baseRate(const AmerMarineClaimInput& in) const {
    const double rate = lookup("AMER_MARINE_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerMarineClaimRater::validate(const AmerMarineClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double AmerMarineClaimRater::rateReserveByRoute(const AmerMarineClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CLAIM.RESERVEBYROUTE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineClaimRater::rateLevyForPeril(const AmerMarineClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CLAIM.LEVYFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineClaimRater::rateLoading(const AmerMarineClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CLAIM.LOADING", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineClaimRater::rateExcessByAge(const AmerMarineClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CLAIM.EXCESSBYAGE", 1.00);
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

double AmerMarineClaimRater::rateCommissionForPeril(const AmerMarineClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CLAIM.COMMISSIONFORPERIL", 1.25);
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

double AmerMarineClaimRater::rateLevy(const AmerMarineClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CLAIM.LEVY", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineClaimRater::rateCommission(const AmerMarineClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CLAIM.COMMISSION", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineClaimRater::rateLoadingForPeril(const AmerMarineClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CLAIM.LOADINGFORPERIL", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
