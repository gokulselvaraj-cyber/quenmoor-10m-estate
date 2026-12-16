// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceClaimRater::AmerReinsuranceClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance claim");
    }
}

double AmerReinsuranceClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceClaimRater::baseRate(const AmerReinsuranceClaimInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_CLAIM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerReinsuranceClaimRater::validate(const AmerReinsuranceClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerReinsuranceClaimRater::rateBrokerageByClass(const AmerReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAIM.BROKERAGEBYCLASS", 0.95);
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

double AmerReinsuranceClaimRater::rateSurchargeByClass(const AmerReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAIM.SURCHARGEBYCLASS", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceClaimRater::rateExcessForTerm(const AmerReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAIM.EXCESSFORTERM", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceClaimRater::rateDiscountByRoute(const AmerReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAIM.DISCOUNTBYROUTE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceClaimRater::rateCommissionByAge(const AmerReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAIM.COMMISSIONBYAGE", 0.95);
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

double AmerReinsuranceClaimRater::rateDiscountByAge(const AmerReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAIM.DISCOUNTBYAGE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceClaimRater::rateDiscountForTerm(const AmerReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CLAIM.DISCOUNTFORTERM", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
