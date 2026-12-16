// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageManifestRater::StorageManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage manifest");
    }
}

double StorageManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageManifestRater::baseRate(const StorageManifestInput& in) const {
    const double rate = lookup("STORAGE_MANIFEST.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> StorageManifestRater::validate(const StorageManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double StorageManifestRater::rateExcessByClass(const StorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_MANIFEST.EXCESSBYCLASS", 0.85);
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

double StorageManifestRater::rateReserveByRoute(const StorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_MANIFEST.RESERVEBYROUTE", 1.10);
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

double StorageManifestRater::rateLevyByClass(const StorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_MANIFEST.LEVYBYCLASS", 0.85);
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

double StorageManifestRater::rateExcessForTerm(const StorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_MANIFEST.EXCESSFORTERM", 0.95);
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

double StorageManifestRater::rateReserveForTerm(const StorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_MANIFEST.RESERVEFORTERM", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageManifestRater::rateExcessForPeril(const StorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_MANIFEST.EXCESSFORPERIL", 1.25);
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

double StorageManifestRater::rateSurchargeByAge(const StorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_MANIFEST.SURCHARGEBYAGE", 1.25);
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

double StorageManifestRater::rateLoading(const StorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_MANIFEST.LOADING", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageManifestRater::rateLoadingByRoute(const StorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_MANIFEST.LOADINGBYROUTE", 1.25);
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

double StorageManifestRater::rateReserve(const StorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_MANIFEST.RESERVE", 0.85);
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

double StorageManifestRater::rateLoadingByClass(const StorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_MANIFEST.LOADINGBYCLASS", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageManifestRater::rateCommissionByAge(const StorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_MANIFEST.COMMISSIONBYAGE", 0.85);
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

double StorageManifestRater::rateBrokerageByClass(const StorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_MANIFEST.BROKERAGEBYCLASS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
