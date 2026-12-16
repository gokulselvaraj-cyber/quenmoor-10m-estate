// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectManifestRater::NordicProjectManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project manifest");
    }
}

double NordicProjectManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectManifestRater::baseRate(const NordicProjectManifestInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_MANIFEST.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicProjectManifestRater::validate(const NordicProjectManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicProjectManifestRater::rateReserveByAge(const NordicProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_MANIFEST.RESERVEBYAGE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectManifestRater::rateReserveByClass(const NordicProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_MANIFEST.RESERVEBYCLASS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectManifestRater::rateBrokerageByAge(const NordicProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_MANIFEST.BROKERAGEBYAGE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectManifestRater::rateReserve(const NordicProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_MANIFEST.RESERVE", 1.10);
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

}  // namespace qnm::pricing
