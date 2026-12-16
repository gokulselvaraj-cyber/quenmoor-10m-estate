// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullManifestRater::AmerHullManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull manifest");
    }
}

double AmerHullManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullManifestRater::baseRate(const AmerHullManifestInput& in) const {
    const double rate = lookup("AMER_HULL_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerHullManifestRater::validate(const AmerHullManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerHullManifestRater::rateSurchargeByAge(const AmerHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_MANIFEST.SURCHARGEBYAGE", 1.25);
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

double AmerHullManifestRater::rateSurcharge(const AmerHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_MANIFEST.SURCHARGE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullManifestRater::rateBrokerageByClass(const AmerHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_MANIFEST.BROKERAGEBYCLASS", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullManifestRater::rateCommission(const AmerHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_MANIFEST.COMMISSION", 1.00);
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

double AmerHullManifestRater::rateLoadingForTerm(const AmerHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_MANIFEST.LOADINGFORTERM", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullManifestRater::rateExcessByClass(const AmerHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_MANIFEST.EXCESSBYCLASS", 0.95);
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

double AmerHullManifestRater::rateBrokerage(const AmerHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_MANIFEST.BROKERAGE", 1.00);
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

}  // namespace qnm::pricing
