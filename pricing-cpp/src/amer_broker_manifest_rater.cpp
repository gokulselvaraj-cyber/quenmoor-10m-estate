// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerManifestRater::AmerBrokerManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker manifest");
    }
}

double AmerBrokerManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerManifestRater::baseRate(const AmerBrokerManifestInput& in) const {
    const double rate = lookup("AMER_BROKER_MANIFEST.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerBrokerManifestRater::validate(const AmerBrokerManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerBrokerManifestRater::rateLoadingByAge(const AmerBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_MANIFEST.LOADINGBYAGE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerManifestRater::rateLevyByAge(const AmerBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_MANIFEST.LEVYBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerManifestRater::rateReserveByClass(const AmerBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_MANIFEST.RESERVEBYCLASS", 0.85);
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

double AmerBrokerManifestRater::rateCommissionByClass(const AmerBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_MANIFEST.COMMISSIONBYCLASS", 1.10);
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

double AmerBrokerManifestRater::rateCommission(const AmerBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_MANIFEST.COMMISSION", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerManifestRater::rateBrokerageByRoute(const AmerBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_MANIFEST.BROKERAGEBYROUTE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerManifestRater::rateDiscountByRoute(const AmerBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_MANIFEST.DISCOUNTBYROUTE", 1.10);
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

double AmerBrokerManifestRater::rateReserveForPeril(const AmerBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_MANIFEST.RESERVEFORPERIL", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
