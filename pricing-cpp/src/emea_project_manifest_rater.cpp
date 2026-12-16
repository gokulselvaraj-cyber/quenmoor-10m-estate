// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectManifestRater::EmeaProjectManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project manifest");
    }
}

double EmeaProjectManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectManifestRater::baseRate(const EmeaProjectManifestInput& in) const {
    const double rate = lookup("EMEA_PROJECT_MANIFEST.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaProjectManifestRater::validate(const EmeaProjectManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaProjectManifestRater::rateLoadingByAge(const EmeaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_MANIFEST.LOADINGBYAGE", 1.25);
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

double EmeaProjectManifestRater::rateSurchargeByClass(const EmeaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_MANIFEST.SURCHARGEBYCLASS", 1.10);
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

double EmeaProjectManifestRater::rateExcessByClass(const EmeaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_MANIFEST.EXCESSBYCLASS", 0.85);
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

double EmeaProjectManifestRater::rateCommissionForPeril(const EmeaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_MANIFEST.COMMISSIONFORPERIL", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectManifestRater::rateLevyByAge(const EmeaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_MANIFEST.LEVYBYAGE", 1.25);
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

double EmeaProjectManifestRater::rateDiscountByAge(const EmeaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_MANIFEST.DISCOUNTBYAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
