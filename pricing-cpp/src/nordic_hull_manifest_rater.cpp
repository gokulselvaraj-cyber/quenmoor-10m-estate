// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullManifestRater::NordicHullManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull manifest");
    }
}

double NordicHullManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullManifestRater::baseRate(const NordicHullManifestInput& in) const {
    const double rate = lookup("NORDIC_HULL_MANIFEST.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicHullManifestRater::validate(const NordicHullManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicHullManifestRater::rateCommissionForTerm(const NordicHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_MANIFEST.COMMISSIONFORTERM", 1.25);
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

double NordicHullManifestRater::rateLevy(const NordicHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_MANIFEST.LEVY", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullManifestRater::rateDiscountByClass(const NordicHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_MANIFEST.DISCOUNTBYCLASS", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullManifestRater::rateCommissionByRoute(const NordicHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_MANIFEST.COMMISSIONBYROUTE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullManifestRater::rateDiscountByAge(const NordicHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_MANIFEST.DISCOUNTBYAGE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullManifestRater::rateSurchargeByAge(const NordicHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_MANIFEST.SURCHARGEBYAGE", 1.10);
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

double NordicHullManifestRater::rateCommission(const NordicHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_MANIFEST.COMMISSION", 1.25);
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

double NordicHullManifestRater::rateExcessByClass(const NordicHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_MANIFEST.EXCESSBYCLASS", 1.25);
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

double NordicHullManifestRater::rateLoadingByRoute(const NordicHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_MANIFEST.LOADINGBYROUTE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullManifestRater::rateLevyByClass(const NordicHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_MANIFEST.LEVYBYCLASS", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
