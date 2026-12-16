// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetManifestRater::FleetManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet manifest");
    }
}

double FleetManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetManifestRater::baseRate(const FleetManifestInput& in) const {
    const double rate = lookup("FLEET_MANIFEST.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> FleetManifestRater::validate(const FleetManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double FleetManifestRater::rateReserveForTerm(const FleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_MANIFEST.RESERVEFORTERM", 1.00);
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

double FleetManifestRater::rateCommissionByClass(const FleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_MANIFEST.COMMISSIONBYCLASS", 1.10);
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

double FleetManifestRater::rateLevyByRoute(const FleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_MANIFEST.LEVYBYROUTE", 0.95);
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

double FleetManifestRater::rateDiscountByClass(const FleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_MANIFEST.DISCOUNTBYCLASS", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetManifestRater::rateDiscountForTerm(const FleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_MANIFEST.DISCOUNTFORTERM", 0.95);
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

double FleetManifestRater::rateBrokerageByRoute(const FleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_MANIFEST.BROKERAGEBYROUTE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetManifestRater::rateSurchargeByAge(const FleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_MANIFEST.SURCHARGEBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetManifestRater::rateBrokerageForTerm(const FleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_MANIFEST.BROKERAGEFORTERM", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetManifestRater::rateLevyForPeril(const FleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_MANIFEST.LEVYFORPERIL", 1.00);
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

double FleetManifestRater::rateBrokerageForPeril(const FleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_MANIFEST.BROKERAGEFORPERIL", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
