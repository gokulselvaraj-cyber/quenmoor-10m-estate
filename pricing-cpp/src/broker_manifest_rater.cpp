// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerManifestRater::BrokerManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker manifest");
    }
}

double BrokerManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerManifestRater::baseRate(const BrokerManifestInput& in) const {
    const double rate = lookup("BROKER_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> BrokerManifestRater::validate(const BrokerManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double BrokerManifestRater::rateLoadingByAge(const BrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_MANIFEST.LOADINGBYAGE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerManifestRater::rateSurchargeByRoute(const BrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_MANIFEST.SURCHARGEBYROUTE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerManifestRater::rateSurchargeForPeril(const BrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_MANIFEST.SURCHARGEFORPERIL", 1.00);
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

double BrokerManifestRater::rateBrokerageByClass(const BrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_MANIFEST.BROKERAGEBYCLASS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerManifestRater::rateExcessForTerm(const BrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_MANIFEST.EXCESSFORTERM", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerManifestRater::rateDiscountForPeril(const BrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_MANIFEST.DISCOUNTFORPERIL", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerManifestRater::rateReserveForTerm(const BrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_MANIFEST.RESERVEFORTERM", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerManifestRater::rateLoadingByClass(const BrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_MANIFEST.LOADINGBYCLASS", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
