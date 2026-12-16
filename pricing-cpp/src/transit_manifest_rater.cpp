// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitManifestRater::TransitManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit manifest");
    }
}

double TransitManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitManifestRater::baseRate(const TransitManifestInput& in) const {
    const double rate = lookup("TRANSIT_MANIFEST.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> TransitManifestRater::validate(const TransitManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double TransitManifestRater::rateReserveByAge(const TransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_MANIFEST.RESERVEBYAGE", 1.10);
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

double TransitManifestRater::rateLevy(const TransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_MANIFEST.LEVY", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitManifestRater::rateReserveForPeril(const TransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_MANIFEST.RESERVEFORPERIL", 1.25);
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

double TransitManifestRater::rateSurchargeByClass(const TransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_MANIFEST.SURCHARGEBYCLASS", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitManifestRater::rateDiscountByRoute(const TransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_MANIFEST.DISCOUNTBYROUTE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitManifestRater::rateExcessForPeril(const TransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_MANIFEST.EXCESSFORPERIL", 0.95);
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

double TransitManifestRater::rateBrokerageForPeril(const TransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_MANIFEST.BROKERAGEFORPERIL", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitManifestRater::rateCommissionByAge(const TransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_MANIFEST.COMMISSIONBYAGE", 0.95);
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

}  // namespace qnm::pricing
