// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageManifestRater::AmerStorageManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage manifest");
    }
}

double AmerStorageManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageManifestRater::baseRate(const AmerStorageManifestInput& in) const {
    const double rate = lookup("AMER_STORAGE_MANIFEST.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerStorageManifestRater::validate(const AmerStorageManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double AmerStorageManifestRater::rateLoadingByAge(const AmerStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_MANIFEST.LOADINGBYAGE", 0.95);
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

double AmerStorageManifestRater::rateExcessByAge(const AmerStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_MANIFEST.EXCESSBYAGE", 1.25);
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

double AmerStorageManifestRater::rateCommissionForTerm(const AmerStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_MANIFEST.COMMISSIONFORTERM", 1.00);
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

double AmerStorageManifestRater::rateExcessForPeril(const AmerStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_MANIFEST.EXCESSFORPERIL", 0.85);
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

double AmerStorageManifestRater::rateBrokerageByRoute(const AmerStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_MANIFEST.BROKERAGEBYROUTE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageManifestRater::rateBrokerageByClass(const AmerStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_MANIFEST.BROKERAGEBYCLASS", 0.85);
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

double AmerStorageManifestRater::rateSurchargeByAge(const AmerStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_MANIFEST.SURCHARGEBYAGE", 0.85);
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

double AmerStorageManifestRater::rateLoading(const AmerStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_MANIFEST.LOADING", 1.00);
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

double AmerStorageManifestRater::rateSurcharge(const AmerStorageManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_MANIFEST.SURCHARGE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
