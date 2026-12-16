// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoManifestRater::EmeaCargoManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo manifest");
    }
}

double EmeaCargoManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoManifestRater::baseRate(const EmeaCargoManifestInput& in) const {
    const double rate = lookup("EMEA_CARGO_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaCargoManifestRater::validate(const EmeaCargoManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaCargoManifestRater::rateLoadingByClass(const EmeaCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_MANIFEST.LOADINGBYCLASS", 1.25);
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

double EmeaCargoManifestRater::rateDiscountForTerm(const EmeaCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_MANIFEST.DISCOUNTFORTERM", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoManifestRater::rateExcessByRoute(const EmeaCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_MANIFEST.EXCESSBYROUTE", 1.10);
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

double EmeaCargoManifestRater::rateCommissionByAge(const EmeaCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_MANIFEST.COMMISSIONBYAGE", 1.10);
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

double EmeaCargoManifestRater::rateCommissionForTerm(const EmeaCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_MANIFEST.COMMISSIONFORTERM", 1.25);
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

double EmeaCargoManifestRater::rateReserveByAge(const EmeaCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_MANIFEST.RESERVEBYAGE", 1.25);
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

double EmeaCargoManifestRater::rateSurchargeByRoute(const EmeaCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_MANIFEST.SURCHARGEBYROUTE", 0.85);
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

double EmeaCargoManifestRater::rateBrokerageForPeril(const EmeaCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_MANIFEST.BROKERAGEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
