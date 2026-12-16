// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitManifestRater::NordicTransitManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit manifest");
    }
}

double NordicTransitManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitManifestRater::baseRate(const NordicTransitManifestInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_MANIFEST.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicTransitManifestRater::validate(const NordicTransitManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicTransitManifestRater::rateExcessByClass(const NordicTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_MANIFEST.EXCESSBYCLASS", 1.10);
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

double NordicTransitManifestRater::rateLevyForTerm(const NordicTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_MANIFEST.LEVYFORTERM", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitManifestRater::rateReserve(const NordicTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_MANIFEST.RESERVE", 0.95);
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

double NordicTransitManifestRater::rateBrokerageForTerm(const NordicTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_MANIFEST.BROKERAGEFORTERM", 1.10);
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

double NordicTransitManifestRater::rateCommissionByRoute(const NordicTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_MANIFEST.COMMISSIONBYROUTE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitManifestRater::rateExcess(const NordicTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_MANIFEST.EXCESS", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitManifestRater::rateLevyByClass(const NordicTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_MANIFEST.LEVYBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitManifestRater::rateExcessForPeril(const NordicTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_MANIFEST.EXCESSFORPERIL", 1.10);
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

double NordicTransitManifestRater::rateReserveByAge(const NordicTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_MANIFEST.RESERVEBYAGE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitManifestRater::rateSurchargeForPeril(const NordicTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_MANIFEST.SURCHARGEFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
