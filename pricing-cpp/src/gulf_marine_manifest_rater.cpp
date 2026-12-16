// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineManifestRater::GulfMarineManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine manifest");
    }
}

double GulfMarineManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineManifestRater::baseRate(const GulfMarineManifestInput& in) const {
    const double rate = lookup("GULF_MARINE_MANIFEST.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfMarineManifestRater::validate(const GulfMarineManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double GulfMarineManifestRater::rateLevyByRoute(const GulfMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_MANIFEST.LEVYBYROUTE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineManifestRater::rateCommissionForPeril(const GulfMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_MANIFEST.COMMISSIONFORPERIL", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineManifestRater::rateBrokerageForPeril(const GulfMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_MANIFEST.BROKERAGEFORPERIL", 0.85);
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

double GulfMarineManifestRater::rateSurchargeByClass(const GulfMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_MANIFEST.SURCHARGEBYCLASS", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineManifestRater::rateDiscountByAge(const GulfMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_MANIFEST.DISCOUNTBYAGE", 0.85);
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

double GulfMarineManifestRater::rateLevyByAge(const GulfMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_MANIFEST.LEVYBYAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineManifestRater::rateLoadingByClass(const GulfMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_MANIFEST.LOADINGBYCLASS", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineManifestRater::rateCommissionForTerm(const GulfMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_MANIFEST.COMMISSIONFORTERM", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineManifestRater::rateLevyByClass(const GulfMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_MANIFEST.LEVYBYCLASS", 1.00);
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

double GulfMarineManifestRater::rateLoading(const GulfMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_MANIFEST.LOADING", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineManifestRater::rateCommissionByRoute(const GulfMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_MANIFEST.COMMISSIONBYROUTE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineManifestRater::rateDiscount(const GulfMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_MANIFEST.DISCOUNT", 1.10);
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

double GulfMarineManifestRater::rateReserveByClass(const GulfMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_MANIFEST.RESERVEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
