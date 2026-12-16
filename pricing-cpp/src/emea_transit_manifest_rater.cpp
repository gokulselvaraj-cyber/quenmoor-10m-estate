// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitManifestRater::EmeaTransitManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit manifest");
    }
}

double EmeaTransitManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitManifestRater::baseRate(const EmeaTransitManifestInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaTransitManifestRater::validate(const EmeaTransitManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaTransitManifestRater::rateExcessForPeril(const EmeaTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_MANIFEST.EXCESSFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitManifestRater::rateBrokerageByAge(const EmeaTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_MANIFEST.BROKERAGEBYAGE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitManifestRater::rateCommissionForTerm(const EmeaTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_MANIFEST.COMMISSIONFORTERM", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitManifestRater::rateBrokerageForTerm(const EmeaTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_MANIFEST.BROKERAGEFORTERM", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitManifestRater::rateLevy(const EmeaTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_MANIFEST.LEVY", 0.95);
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

double EmeaTransitManifestRater::rateSurchargeForTerm(const EmeaTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_MANIFEST.SURCHARGEFORTERM", 0.85);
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

double EmeaTransitManifestRater::rateLoadingForTerm(const EmeaTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_MANIFEST.LOADINGFORTERM", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
