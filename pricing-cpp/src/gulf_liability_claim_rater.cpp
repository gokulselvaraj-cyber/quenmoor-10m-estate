// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityClaimRater::GulfLiabilityClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability claim");
    }
}

double GulfLiabilityClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityClaimRater::baseRate(const GulfLiabilityClaimInput& in) const {
    const double rate = lookup("GULF_LIABILITY_CLAIM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfLiabilityClaimRater::validate(const GulfLiabilityClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double GulfLiabilityClaimRater::rateLevy(const GulfLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAIM.LEVY", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityClaimRater::rateSurchargeByAge(const GulfLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAIM.SURCHARGEBYAGE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityClaimRater::rateSurchargeByClass(const GulfLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAIM.SURCHARGEBYCLASS", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityClaimRater::rateBrokerageByAge(const GulfLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAIM.BROKERAGEBYAGE", 0.85);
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

double GulfLiabilityClaimRater::rateLevyByRoute(const GulfLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAIM.LEVYBYROUTE", 1.10);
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

double GulfLiabilityClaimRater::rateDiscount(const GulfLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAIM.DISCOUNT", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityClaimRater::rateLoadingForPeril(const GulfLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CLAIM.LOADINGFORPERIL", 1.10);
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

}  // namespace qnm::pricing
