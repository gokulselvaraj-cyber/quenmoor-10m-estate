// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineManifestRater::IberiaMarineManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine manifest");
    }
}

double IberiaMarineManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineManifestRater::baseRate(const IberiaMarineManifestInput& in) const {
    const double rate = lookup("IBERIA_MARINE_MANIFEST.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaMarineManifestRater::validate(const IberiaMarineManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaMarineManifestRater::rateBrokerageByAge(const IberiaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_MANIFEST.BROKERAGEBYAGE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineManifestRater::rateLoading(const IberiaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_MANIFEST.LOADING", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineManifestRater::rateCommissionByAge(const IberiaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_MANIFEST.COMMISSIONBYAGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineManifestRater::rateReserveByClass(const IberiaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_MANIFEST.RESERVEBYCLASS", 0.95);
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

double IberiaMarineManifestRater::rateLevy(const IberiaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_MANIFEST.LEVY", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineManifestRater::rateDiscountForTerm(const IberiaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_MANIFEST.DISCOUNTFORTERM", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineManifestRater::rateCommission(const IberiaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_MANIFEST.COMMISSION", 1.00);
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

double IberiaMarineManifestRater::rateLevyByRoute(const IberiaMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_MANIFEST.LEVYBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
