// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageManifestRater::NordicStorageManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage manifest");
    }
}

double NordicStorageManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageManifestRater::baseRate(const NordicStorageManifestInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicStorageManifestRater::validate(const NordicStorageManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double NordicStorageManifestRater::rateBrokerageForPeril(const NordicStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_MANIFEST.BROKERAGEFORPERIL", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageManifestRater::rateReserveForPeril(const NordicStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_MANIFEST.RESERVEFORPERIL", 1.10);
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

double NordicStorageManifestRater::rateExcessForTerm(const NordicStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_MANIFEST.EXCESSFORTERM", 0.85);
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

double NordicStorageManifestRater::rateLevyForPeril(const NordicStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_MANIFEST.LEVYFORPERIL", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageManifestRater::rateCommissionForPeril(const NordicStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_MANIFEST.COMMISSIONFORPERIL", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageManifestRater::rateCommissionByRoute(const NordicStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_MANIFEST.COMMISSIONBYROUTE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageManifestRater::rateReserveForTerm(const NordicStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_MANIFEST.RESERVEFORTERM", 0.85);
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

}  // namespace qnm::pricing
