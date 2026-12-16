// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageManifestRater::GulfStorageManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage manifest");
    }
}

double GulfStorageManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageManifestRater::baseRate(const GulfStorageManifestInput& in) const {
    const double rate = lookup("GULF_STORAGE_MANIFEST.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfStorageManifestRater::validate(const GulfStorageManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double GulfStorageManifestRater::rateSurcharge(const GulfStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_MANIFEST.SURCHARGE", 0.95);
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

double GulfStorageManifestRater::rateReserveForTerm(const GulfStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_MANIFEST.RESERVEFORTERM", 0.85);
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

double GulfStorageManifestRater::rateBrokerageForTerm(const GulfStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_MANIFEST.BROKERAGEFORTERM", 1.25);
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

double GulfStorageManifestRater::rateCommissionByClass(const GulfStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_MANIFEST.COMMISSIONBYCLASS", 0.85);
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

double GulfStorageManifestRater::rateReserveByAge(const GulfStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_MANIFEST.RESERVEBYAGE", 1.25);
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

double GulfStorageManifestRater::rateLevyForPeril(const GulfStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_MANIFEST.LEVYFORPERIL", 1.00);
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

double GulfStorageManifestRater::rateLoadingForTerm(const GulfStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_MANIFEST.LOADINGFORTERM", 1.10);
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

double GulfStorageManifestRater::rateLevy(const GulfStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_MANIFEST.LEVY", 0.95);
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

double GulfStorageManifestRater::rateLevyByRoute(const GulfStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_MANIFEST.LEVYBYROUTE", 0.85);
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

double GulfStorageManifestRater::rateLevyForTerm(const GulfStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_MANIFEST.LEVYFORTERM", 1.00);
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

double GulfStorageManifestRater::rateDiscountForPeril(const GulfStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_MANIFEST.DISCOUNTFORPERIL", 0.85);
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

double GulfStorageManifestRater::rateReserveForPeril(const GulfStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_MANIFEST.RESERVEFORPERIL", 1.25);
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

}  // namespace qnm::pricing
