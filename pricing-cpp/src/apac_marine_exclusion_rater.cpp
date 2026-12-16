// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineExclusionRater::ApacMarineExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine exclusion");
    }
}

double ApacMarineExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineExclusionRater::baseRate(const ApacMarineExclusionInput& in) const {
    const double rate = lookup("APAC_MARINE_EXCLUSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacMarineExclusionRater::validate(const ApacMarineExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacMarineExclusionRater::rateSurchargeForTerm(const ApacMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCLUSION.SURCHARGEFORTERM", 0.85);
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

double ApacMarineExclusionRater::rateReserveByAge(const ApacMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCLUSION.RESERVEBYAGE", 0.85);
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

double ApacMarineExclusionRater::rateReserveForTerm(const ApacMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCLUSION.RESERVEFORTERM", 0.85);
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

double ApacMarineExclusionRater::rateExcessForTerm(const ApacMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCLUSION.EXCESSFORTERM", 0.85);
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

double ApacMarineExclusionRater::rateLevyForPeril(const ApacMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCLUSION.LEVYFORPERIL", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineExclusionRater::rateBrokerageByClass(const ApacMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCLUSION.BROKERAGEBYCLASS", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineExclusionRater::rateDiscount(const ApacMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCLUSION.DISCOUNT", 1.00);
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

double ApacMarineExclusionRater::rateDiscountByRoute(const ApacMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCLUSION.DISCOUNTBYROUTE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineExclusionRater::rateCommission(const ApacMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCLUSION.COMMISSION", 1.00);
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

double ApacMarineExclusionRater::rateBrokerageForPeril(const ApacMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCLUSION.BROKERAGEFORPERIL", 1.10);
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

double ApacMarineExclusionRater::rateExcessForPeril(const ApacMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCLUSION.EXCESSFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineExclusionRater::rateLoadingByRoute(const ApacMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCLUSION.LOADINGBYROUTE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineExclusionRater::rateReserveForPeril(const ApacMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCLUSION.RESERVEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
