// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetClaimRater::EmeaFleetClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet claim");
    }
}

double EmeaFleetClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetClaimRater::baseRate(const EmeaFleetClaimInput& in) const {
    const double rate = lookup("EMEA_FLEET_CLAIM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaFleetClaimRater::validate(const EmeaFleetClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaFleetClaimRater::rateLevyForPeril(const EmeaFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CLAIM.LEVYFORPERIL", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetClaimRater::rateBrokerageByRoute(const EmeaFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CLAIM.BROKERAGEBYROUTE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetClaimRater::rateSurchargeForPeril(const EmeaFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CLAIM.SURCHARGEFORPERIL", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetClaimRater::rateLevyByRoute(const EmeaFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CLAIM.LEVYBYROUTE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetClaimRater::rateLoadingByRoute(const EmeaFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CLAIM.LOADINGBYROUTE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetClaimRater::rateBrokerage(const EmeaFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CLAIM.BROKERAGE", 1.10);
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

double EmeaFleetClaimRater::rateLoadingForPeril(const EmeaFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CLAIM.LOADINGFORPERIL", 1.10);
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
