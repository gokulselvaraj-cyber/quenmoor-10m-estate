// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageManifestRater::IberiaStorageManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage manifest");
    }
}

double IberiaStorageManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageManifestRater::baseRate(const IberiaStorageManifestInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_MANIFEST.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaStorageManifestRater::validate(const IberiaStorageManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double IberiaStorageManifestRater::rateLevyByClass(const IberiaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_MANIFEST.LEVYBYCLASS", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageManifestRater::rateExcessByClass(const IberiaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_MANIFEST.EXCESSBYCLASS", 1.25);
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

double IberiaStorageManifestRater::rateDiscountForPeril(const IberiaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_MANIFEST.DISCOUNTFORPERIL", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageManifestRater::rateLoadingByRoute(const IberiaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_MANIFEST.LOADINGBYROUTE", 0.95);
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

double IberiaStorageManifestRater::rateReserveByAge(const IberiaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_MANIFEST.RESERVEBYAGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageManifestRater::rateDiscount(const IberiaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_MANIFEST.DISCOUNT", 1.25);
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

double IberiaStorageManifestRater::rateDiscountForTerm(const IberiaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_MANIFEST.DISCOUNTFORTERM", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageManifestRater::rateBrokerageForPeril(const IberiaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_MANIFEST.BROKERAGEFORPERIL", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageManifestRater::rateLevy(const IberiaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_MANIFEST.LEVY", 0.95);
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

double IberiaStorageManifestRater::rateReserveForPeril(const IberiaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_MANIFEST.RESERVEFORPERIL", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageManifestRater::rateSurchargeForTerm(const IberiaStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_MANIFEST.SURCHARGEFORTERM", 0.95);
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

}  // namespace qnm::pricing
