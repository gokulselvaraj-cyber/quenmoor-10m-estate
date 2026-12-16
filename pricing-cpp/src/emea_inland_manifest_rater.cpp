// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandManifestRater::EmeaInlandManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland manifest");
    }
}

double EmeaInlandManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandManifestRater::baseRate(const EmeaInlandManifestInput& in) const {
    const double rate = lookup("EMEA_INLAND_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaInlandManifestRater::validate(const EmeaInlandManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaInlandManifestRater::rateDiscountForTerm(const EmeaInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_MANIFEST.DISCOUNTFORTERM", 1.00);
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

double EmeaInlandManifestRater::rateExcessByRoute(const EmeaInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_MANIFEST.EXCESSBYROUTE", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandManifestRater::rateExcessByClass(const EmeaInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_MANIFEST.EXCESSBYCLASS", 0.85);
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

double EmeaInlandManifestRater::rateReserveForPeril(const EmeaInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_MANIFEST.RESERVEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
