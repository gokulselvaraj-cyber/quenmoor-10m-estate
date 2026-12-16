// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineManifestRater::MarineManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine manifest");
    }
}

double MarineManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineManifestRater::baseRate(const MarineManifestInput& in) const {
    const double rate = lookup("MARINE_MANIFEST.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> MarineManifestRater::validate(const MarineManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double MarineManifestRater::rateBrokerageByRoute(const MarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_MANIFEST.BROKERAGEBYROUTE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineManifestRater::rateLoadingByAge(const MarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_MANIFEST.LOADINGBYAGE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineManifestRater::rateDiscountForTerm(const MarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_MANIFEST.DISCOUNTFORTERM", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineManifestRater::rateBrokerage(const MarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_MANIFEST.BROKERAGE", 1.10);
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

double MarineManifestRater::rateExcessByClass(const MarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_MANIFEST.EXCESSBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineManifestRater::rateLevyByRoute(const MarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_MANIFEST.LEVYBYROUTE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineManifestRater::rateExcessForTerm(const MarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_MANIFEST.EXCESSFORTERM", 1.25);
    if (in.deductible_amount > 1000000) {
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
