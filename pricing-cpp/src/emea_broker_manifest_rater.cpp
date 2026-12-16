// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerManifestRater::EmeaBrokerManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker manifest");
    }
}

double EmeaBrokerManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerManifestRater::baseRate(const EmeaBrokerManifestInput& in) const {
    const double rate = lookup("EMEA_BROKER_MANIFEST.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaBrokerManifestRater::validate(const EmeaBrokerManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaBrokerManifestRater::rateReserveForPeril(const EmeaBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_MANIFEST.RESERVEFORPERIL", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerManifestRater::rateExcessByAge(const EmeaBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_MANIFEST.EXCESSBYAGE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerManifestRater::rateSurchargeByAge(const EmeaBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_MANIFEST.SURCHARGEBYAGE", 0.85);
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

double EmeaBrokerManifestRater::rateCommissionByAge(const EmeaBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_MANIFEST.COMMISSIONBYAGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerManifestRater::rateCommissionByClass(const EmeaBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_MANIFEST.COMMISSIONBYCLASS", 0.85);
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

double EmeaBrokerManifestRater::rateSurchargeForPeril(const EmeaBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_MANIFEST.SURCHARGEFORPERIL", 1.25);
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

double EmeaBrokerManifestRater::rateReserveByRoute(const EmeaBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_MANIFEST.RESERVEBYROUTE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerManifestRater::rateLoadingByAge(const EmeaBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_MANIFEST.LOADINGBYAGE", 1.10);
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

double EmeaBrokerManifestRater::rateExcessByRoute(const EmeaBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_MANIFEST.EXCESSBYROUTE", 1.10);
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

double EmeaBrokerManifestRater::rateDiscountByClass(const EmeaBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_MANIFEST.DISCOUNTBYCLASS", 1.10);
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

}  // namespace qnm::pricing
