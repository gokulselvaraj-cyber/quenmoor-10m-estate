// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageManifestRater::EmeaStorageManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage manifest");
    }
}

double EmeaStorageManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageManifestRater::baseRate(const EmeaStorageManifestInput& in) const {
    const double rate = lookup("EMEA_STORAGE_MANIFEST.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaStorageManifestRater::validate(const EmeaStorageManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaStorageManifestRater::rateBrokerageByClass(const EmeaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_MANIFEST.BROKERAGEBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageManifestRater::rateCommissionByAge(const EmeaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_MANIFEST.COMMISSIONBYAGE", 1.25);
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

double EmeaStorageManifestRater::rateLevyForTerm(const EmeaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_MANIFEST.LEVYFORTERM", 0.85);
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

double EmeaStorageManifestRater::rateReserveForPeril(const EmeaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_MANIFEST.RESERVEFORPERIL", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageManifestRater::rateSurcharge(const EmeaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_MANIFEST.SURCHARGE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageManifestRater::rateBrokerageForTerm(const EmeaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_MANIFEST.BROKERAGEFORTERM", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageManifestRater::rateSurchargeByClass(const EmeaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_MANIFEST.SURCHARGEBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageManifestRater::rateLevyByAge(const EmeaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_MANIFEST.LEVYBYAGE", 0.85);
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

double EmeaStorageManifestRater::rateExcessByRoute(const EmeaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_MANIFEST.EXCESSBYROUTE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
