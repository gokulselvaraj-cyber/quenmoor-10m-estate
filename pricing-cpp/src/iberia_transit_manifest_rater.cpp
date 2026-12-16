// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitManifestRater::IberiaTransitManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit manifest");
    }
}

double IberiaTransitManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitManifestRater::baseRate(const IberiaTransitManifestInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_MANIFEST.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaTransitManifestRater::validate(const IberiaTransitManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaTransitManifestRater::rateExcessByClass(const IberiaTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_MANIFEST.EXCESSBYCLASS", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitManifestRater::rateSurchargeByRoute(const IberiaTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_MANIFEST.SURCHARGEBYROUTE", 0.95);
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

double IberiaTransitManifestRater::rateLevyByClass(const IberiaTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_MANIFEST.LEVYBYCLASS", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitManifestRater::rateLevyByAge(const IberiaTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_MANIFEST.LEVYBYAGE", 0.95);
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

double IberiaTransitManifestRater::rateReserveByClass(const IberiaTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_MANIFEST.RESERVEBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitManifestRater::rateDiscountForPeril(const IberiaTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_MANIFEST.DISCOUNTFORPERIL", 1.00);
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

double IberiaTransitManifestRater::rateDiscountByRoute(const IberiaTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_MANIFEST.DISCOUNTBYROUTE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitManifestRater::rateReserve(const IberiaTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_MANIFEST.RESERVE", 0.95);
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

double IberiaTransitManifestRater::rateLoadingByRoute(const IberiaTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_MANIFEST.LOADINGBYROUTE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitManifestRater::rateExcess(const IberiaTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_MANIFEST.EXCESS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
