// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetManifestRater::NordicFleetManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet manifest");
    }
}

double NordicFleetManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetManifestRater::baseRate(const NordicFleetManifestInput& in) const {
    const double rate = lookup("NORDIC_FLEET_MANIFEST.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicFleetManifestRater::validate(const NordicFleetManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicFleetManifestRater::rateExcessForPeril(const NordicFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_MANIFEST.EXCESSFORPERIL", 1.10);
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

double NordicFleetManifestRater::rateSurcharge(const NordicFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_MANIFEST.SURCHARGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetManifestRater::rateExcessForTerm(const NordicFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_MANIFEST.EXCESSFORTERM", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetManifestRater::rateExcessByRoute(const NordicFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_MANIFEST.EXCESSBYROUTE", 1.00);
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

double NordicFleetManifestRater::rateLevyByAge(const NordicFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_MANIFEST.LEVYBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetManifestRater::rateBrokerage(const NordicFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_MANIFEST.BROKERAGE", 0.95);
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

double NordicFleetManifestRater::rateLevy(const NordicFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_MANIFEST.LEVY", 0.95);
    if (in.reserve_amount > 50000) {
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
