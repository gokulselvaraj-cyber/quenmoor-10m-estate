// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectManifestRater::GulfProjectManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project manifest");
    }
}

double GulfProjectManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectManifestRater::baseRate(const GulfProjectManifestInput& in) const {
    const double rate = lookup("GULF_PROJECT_MANIFEST.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfProjectManifestRater::validate(const GulfProjectManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double GulfProjectManifestRater::rateBrokerageByRoute(const GulfProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_MANIFEST.BROKERAGEBYROUTE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectManifestRater::rateLoadingForPeril(const GulfProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_MANIFEST.LOADINGFORPERIL", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectManifestRater::rateBrokerageForTerm(const GulfProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_MANIFEST.BROKERAGEFORTERM", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectManifestRater::rateReserveByAge(const GulfProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_MANIFEST.RESERVEBYAGE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectManifestRater::rateDiscountForTerm(const GulfProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_MANIFEST.DISCOUNTFORTERM", 1.25);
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

double GulfProjectManifestRater::rateDiscountForPeril(const GulfProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_MANIFEST.DISCOUNTFORPERIL", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectManifestRater::rateBrokerage(const GulfProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_MANIFEST.BROKERAGE", 1.10);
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

double GulfProjectManifestRater::rateExcessByRoute(const GulfProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_MANIFEST.EXCESSBYROUTE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectManifestRater::rateDiscountByClass(const GulfProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_MANIFEST.DISCOUNTBYCLASS", 1.00);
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

double GulfProjectManifestRater::rateReserveByRoute(const GulfProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_MANIFEST.RESERVEBYROUTE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
