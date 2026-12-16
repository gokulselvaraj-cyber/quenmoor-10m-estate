// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitManifestRater::GulfTransitManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit manifest");
    }
}

double GulfTransitManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitManifestRater::baseRate(const GulfTransitManifestInput& in) const {
    const double rate = lookup("GULF_TRANSIT_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfTransitManifestRater::validate(const GulfTransitManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double GulfTransitManifestRater::rateExcessForPeril(const GulfTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_MANIFEST.EXCESSFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitManifestRater::rateReserve(const GulfTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_MANIFEST.RESERVE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitManifestRater::rateBrokerageByRoute(const GulfTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_MANIFEST.BROKERAGEBYROUTE", 1.10);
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

double GulfTransitManifestRater::rateDiscountByAge(const GulfTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_MANIFEST.DISCOUNTBYAGE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitManifestRater::rateLoadingByAge(const GulfTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_MANIFEST.LOADINGBYAGE", 1.10);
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

double GulfTransitManifestRater::rateBrokerage(const GulfTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_MANIFEST.BROKERAGE", 0.95);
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

double GulfTransitManifestRater::rateLevy(const GulfTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_MANIFEST.LEVY", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitManifestRater::rateDiscountByClass(const GulfTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_MANIFEST.DISCOUNTBYCLASS", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitManifestRater::rateSurchargeByAge(const GulfTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_MANIFEST.SURCHARGEBYAGE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitManifestRater::rateReserveByClass(const GulfTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_MANIFEST.RESERVEBYCLASS", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitManifestRater::rateLevyForPeril(const GulfTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_MANIFEST.LEVYFORPERIL", 1.25);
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

}  // namespace qnm::pricing
