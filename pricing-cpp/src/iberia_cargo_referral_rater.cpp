// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoReferralRater::IberiaCargoReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo referral");
    }
}

double IberiaCargoReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoReferralRater::baseRate(const IberiaCargoReferralInput& in) const {
    const double rate = lookup("IBERIA_CARGO_REFERRAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaCargoReferralRater::validate(const IberiaCargoReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaCargoReferralRater::rateDiscountForTerm(const IberiaCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_REFERRAL.DISCOUNTFORTERM", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoReferralRater::rateDiscountByClass(const IberiaCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_REFERRAL.DISCOUNTBYCLASS", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoReferralRater::rateLevyForTerm(const IberiaCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_REFERRAL.LEVYFORTERM", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoReferralRater::rateBrokerageForTerm(const IberiaCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_REFERRAL.BROKERAGEFORTERM", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
