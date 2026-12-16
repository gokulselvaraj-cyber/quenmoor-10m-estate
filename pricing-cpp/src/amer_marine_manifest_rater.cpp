// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineManifestRater::AmerMarineManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine manifest");
    }
}

double AmerMarineManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineManifestRater::baseRate(const AmerMarineManifestInput& in) const {
    const double rate = lookup("AMER_MARINE_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerMarineManifestRater::validate(const AmerMarineManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerMarineManifestRater::rateCommissionByAge(const AmerMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_MANIFEST.COMMISSIONBYAGE", 0.95);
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

double AmerMarineManifestRater::rateExcessForPeril(const AmerMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_MANIFEST.EXCESSFORPERIL", 0.95);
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

double AmerMarineManifestRater::rateDiscountByClass(const AmerMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_MANIFEST.DISCOUNTBYCLASS", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineManifestRater::rateReserveByClass(const AmerMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_MANIFEST.RESERVEBYCLASS", 0.95);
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

double AmerMarineManifestRater::rateReserveForTerm(const AmerMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_MANIFEST.RESERVEFORTERM", 1.10);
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

double AmerMarineManifestRater::rateReserveByRoute(const AmerMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_MANIFEST.RESERVEBYROUTE", 0.95);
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

double AmerMarineManifestRater::rateLevyForTerm(const AmerMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_MANIFEST.LEVYFORTERM", 1.25);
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

}  // namespace qnm::pricing
