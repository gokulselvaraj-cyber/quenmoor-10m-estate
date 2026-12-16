// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandClaimRater::IberiaInlandClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland claim");
    }
}

double IberiaInlandClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandClaimRater::baseRate(const IberiaInlandClaimInput& in) const {
    const double rate = lookup("IBERIA_INLAND_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaInlandClaimRater::validate(const IberiaInlandClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaInlandClaimRater::rateLevyForTerm(const IberiaInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAIM.LEVYFORTERM", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandClaimRater::rateExcessForPeril(const IberiaInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAIM.EXCESSFORPERIL", 0.85);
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

double IberiaInlandClaimRater::rateReserveForTerm(const IberiaInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAIM.RESERVEFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandClaimRater::rateCommissionForTerm(const IberiaInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAIM.COMMISSIONFORTERM", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandClaimRater::rateSurchargeByAge(const IberiaInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAIM.SURCHARGEBYAGE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandClaimRater::rateDiscountByRoute(const IberiaInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAIM.DISCOUNTBYROUTE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandClaimRater::rateExcessByAge(const IberiaInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAIM.EXCESSBYAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandClaimRater::rateLoading(const IberiaInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAIM.LOADING", 1.10);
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

double IberiaInlandClaimRater::rateBrokerage(const IberiaInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAIM.BROKERAGE", 1.10);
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

double IberiaInlandClaimRater::rateBrokerageByClass(const IberiaInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CLAIM.BROKERAGEBYCLASS", 0.85);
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

}  // namespace qnm::pricing
