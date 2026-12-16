// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineEndorsementRater::MarineEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine endorsement");
    }
}

double MarineEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineEndorsementRater::baseRate(const MarineEndorsementInput& in) const {
    const double rate = lookup("MARINE_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> MarineEndorsementRater::validate(const MarineEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double MarineEndorsementRater::rateDiscountByRoute(const MarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ENDORSEMENT.DISCOUNTBYROUTE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineEndorsementRater::rateLevy(const MarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ENDORSEMENT.LEVY", 0.95);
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

double MarineEndorsementRater::rateExcessForTerm(const MarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ENDORSEMENT.EXCESSFORTERM", 1.25);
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

double MarineEndorsementRater::rateLevyForTerm(const MarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ENDORSEMENT.LEVYFORTERM", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineEndorsementRater::rateLoadingByAge(const MarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ENDORSEMENT.LOADINGBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineEndorsementRater::rateReserveByClass(const MarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_ENDORSEMENT.RESERVEBYCLASS", 0.95);
    if (in.deductible_amount > 1000000) {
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
