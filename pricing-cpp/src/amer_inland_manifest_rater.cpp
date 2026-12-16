// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandManifestRater::AmerInlandManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland manifest");
    }
}

double AmerInlandManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandManifestRater::baseRate(const AmerInlandManifestInput& in) const {
    const double rate = lookup("AMER_INLAND_MANIFEST.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerInlandManifestRater::validate(const AmerInlandManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerInlandManifestRater::rateExcessByAge(const AmerInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_MANIFEST.EXCESSBYAGE", 1.25);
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

double AmerInlandManifestRater::rateReserveForPeril(const AmerInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_MANIFEST.RESERVEFORPERIL", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandManifestRater::rateExcess(const AmerInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_MANIFEST.EXCESS", 0.95);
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

double AmerInlandManifestRater::rateDiscountByRoute(const AmerInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_MANIFEST.DISCOUNTBYROUTE", 0.85);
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

double AmerInlandManifestRater::rateBrokerageForTerm(const AmerInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_MANIFEST.BROKERAGEFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandManifestRater::rateCommissionByAge(const AmerInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_MANIFEST.COMMISSIONBYAGE", 1.10);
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

double AmerInlandManifestRater::rateLoadingForPeril(const AmerInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_MANIFEST.LOADINGFORPERIL", 1.10);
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
