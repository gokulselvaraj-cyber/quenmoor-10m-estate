// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectManifestRater::ApacProjectManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project manifest");
    }
}

double ApacProjectManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectManifestRater::baseRate(const ApacProjectManifestInput& in) const {
    const double rate = lookup("APAC_PROJECT_MANIFEST.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacProjectManifestRater::validate(const ApacProjectManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacProjectManifestRater::rateBrokerageByClass(const ApacProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_MANIFEST.BROKERAGEBYCLASS", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectManifestRater::rateBrokerageByAge(const ApacProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_MANIFEST.BROKERAGEBYAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectManifestRater::rateLevyByAge(const ApacProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_MANIFEST.LEVYBYAGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectManifestRater::rateReserveByRoute(const ApacProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_MANIFEST.RESERVEBYROUTE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectManifestRater::rateDiscountForPeril(const ApacProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_MANIFEST.DISCOUNTFORPERIL", 1.00);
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

}  // namespace qnm::pricing
