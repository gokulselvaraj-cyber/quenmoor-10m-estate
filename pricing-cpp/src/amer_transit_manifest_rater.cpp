// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitManifestRater::AmerTransitManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit manifest");
    }
}

double AmerTransitManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitManifestRater::baseRate(const AmerTransitManifestInput& in) const {
    const double rate = lookup("AMER_TRANSIT_MANIFEST.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerTransitManifestRater::validate(const AmerTransitManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerTransitManifestRater::rateExcessForPeril(const AmerTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_MANIFEST.EXCESSFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitManifestRater::rateSurchargeForTerm(const AmerTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_MANIFEST.SURCHARGEFORTERM", 1.10);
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

double AmerTransitManifestRater::rateDiscountByClass(const AmerTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_MANIFEST.DISCOUNTBYCLASS", 0.85);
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

double AmerTransitManifestRater::rateLoading(const AmerTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_MANIFEST.LOADING", 1.00);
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

double AmerTransitManifestRater::rateBrokerageByRoute(const AmerTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_MANIFEST.BROKERAGEBYROUTE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitManifestRater::rateSurchargeByRoute(const AmerTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_MANIFEST.SURCHARGEBYROUTE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitManifestRater::rateCommissionForTerm(const AmerTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_MANIFEST.COMMISSIONFORTERM", 1.00);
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

double AmerTransitManifestRater::rateExcessByRoute(const AmerTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_MANIFEST.EXCESSBYROUTE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitManifestRater::rateBrokerage(const AmerTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_MANIFEST.BROKERAGE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitManifestRater::rateSurchargeByAge(const AmerTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_MANIFEST.SURCHARGEBYAGE", 1.10);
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

}  // namespace qnm::pricing
