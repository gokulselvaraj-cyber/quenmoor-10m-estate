// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineManifestRater::EmeaMarineManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine manifest");
    }
}

double EmeaMarineManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineManifestRater::baseRate(const EmeaMarineManifestInput& in) const {
    const double rate = lookup("EMEA_MARINE_MANIFEST.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaMarineManifestRater::validate(const EmeaMarineManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaMarineManifestRater::rateLoadingByClass(const EmeaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_MANIFEST.LOADINGBYCLASS", 1.10);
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

double EmeaMarineManifestRater::rateExcessByAge(const EmeaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_MANIFEST.EXCESSBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineManifestRater::rateExcessForPeril(const EmeaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_MANIFEST.EXCESSFORPERIL", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineManifestRater::rateDiscountByAge(const EmeaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_MANIFEST.DISCOUNTBYAGE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineManifestRater::rateBrokerageForTerm(const EmeaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_MANIFEST.BROKERAGEFORTERM", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineManifestRater::rateSurchargeByAge(const EmeaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_MANIFEST.SURCHARGEBYAGE", 1.00);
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

double EmeaMarineManifestRater::rateDiscountByRoute(const EmeaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_MANIFEST.DISCOUNTBYROUTE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineManifestRater::rateCommissionForTerm(const EmeaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_MANIFEST.COMMISSIONFORTERM", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineManifestRater::rateLoadingForPeril(const EmeaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_MANIFEST.LOADINGFORPERIL", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineManifestRater::rateExcessByRoute(const EmeaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_MANIFEST.EXCESSBYROUTE", 1.10);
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

double EmeaMarineManifestRater::rateCommissionByAge(const EmeaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_MANIFEST.COMMISSIONBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
