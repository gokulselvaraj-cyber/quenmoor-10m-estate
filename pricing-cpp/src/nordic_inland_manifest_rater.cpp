// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandManifestRater::NordicInlandManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland manifest");
    }
}

double NordicInlandManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandManifestRater::baseRate(const NordicInlandManifestInput& in) const {
    const double rate = lookup("NORDIC_INLAND_MANIFEST.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicInlandManifestRater::validate(const NordicInlandManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicInlandManifestRater::rateLoadingByAge(const NordicInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_MANIFEST.LOADINGBYAGE", 1.10);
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

double NordicInlandManifestRater::rateLevyByRoute(const NordicInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_MANIFEST.LEVYBYROUTE", 1.10);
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

double NordicInlandManifestRater::rateCommissionByAge(const NordicInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_MANIFEST.COMMISSIONBYAGE", 0.85);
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

double NordicInlandManifestRater::rateExcessByAge(const NordicInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_MANIFEST.EXCESSBYAGE", 0.95);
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

double NordicInlandManifestRater::rateDiscount(const NordicInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_MANIFEST.DISCOUNT", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandManifestRater::rateLevyForTerm(const NordicInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_MANIFEST.LEVYFORTERM", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandManifestRater::rateExcessForPeril(const NordicInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_MANIFEST.EXCESSFORPERIL", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandManifestRater::rateExcessByClass(const NordicInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_MANIFEST.EXCESSBYCLASS", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandManifestRater::rateCommissionForTerm(const NordicInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_MANIFEST.COMMISSIONFORTERM", 0.85);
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

double NordicInlandManifestRater::rateLoadingByClass(const NordicInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_MANIFEST.LOADINGBYCLASS", 1.10);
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

}  // namespace qnm::pricing
