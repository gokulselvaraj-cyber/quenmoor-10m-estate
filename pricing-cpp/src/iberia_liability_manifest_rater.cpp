// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityManifestRater::IberiaLiabilityManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability manifest");
    }
}

double IberiaLiabilityManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityManifestRater::baseRate(const IberiaLiabilityManifestInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_MANIFEST.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaLiabilityManifestRater::validate(const IberiaLiabilityManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double IberiaLiabilityManifestRater::rateDiscountForTerm(const IberiaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_MANIFEST.DISCOUNTFORTERM", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityManifestRater::rateBrokerageByAge(const IberiaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_MANIFEST.BROKERAGEBYAGE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityManifestRater::rateReserveByRoute(const IberiaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_MANIFEST.RESERVEBYROUTE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityManifestRater::rateDiscount(const IberiaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_MANIFEST.DISCOUNT", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityManifestRater::rateExcessForTerm(const IberiaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_MANIFEST.EXCESSFORTERM", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityManifestRater::rateLoadingByRoute(const IberiaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_MANIFEST.LOADINGBYROUTE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityManifestRater::rateCommissionForPeril(const IberiaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_MANIFEST.COMMISSIONFORPERIL", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
