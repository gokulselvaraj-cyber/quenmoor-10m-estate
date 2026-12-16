// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_offshore_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaOffshoreManifestRater::IberiaOffshoreManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia offshore manifest");
    }
}

double IberiaOffshoreManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaOffshoreManifestRater::baseRate(const IberiaOffshoreManifestInput& in) const {
    const double rate = lookup("IBERIA_OFFSHORE_MANIFEST.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaOffshoreManifestRater::validate(const IberiaOffshoreManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaOffshoreManifestRater::rateDiscount(const IberiaOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_MANIFEST.DISCOUNT", 0.95);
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

double IberiaOffshoreManifestRater::rateLoadingByAge(const IberiaOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_MANIFEST.LOADINGBYAGE", 0.95);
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

double IberiaOffshoreManifestRater::rateSurchargeByRoute(const IberiaOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_MANIFEST.SURCHARGEBYROUTE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreManifestRater::rateDiscountForTerm(const IberiaOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_MANIFEST.DISCOUNTFORTERM", 0.95);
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

double IberiaOffshoreManifestRater::rateLevyByRoute(const IberiaOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_MANIFEST.LEVYBYROUTE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreManifestRater::rateCommissionForPeril(const IberiaOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_MANIFEST.COMMISSIONFORPERIL", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreManifestRater::rateLoadingByClass(const IberiaOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_MANIFEST.LOADINGBYCLASS", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreManifestRater::rateExcessByAge(const IberiaOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_MANIFEST.EXCESSBYAGE", 1.25);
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

double IberiaOffshoreManifestRater::rateBrokerageByAge(const IberiaOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_MANIFEST.BROKERAGEBYAGE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreManifestRater::rateExcess(const IberiaOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_MANIFEST.EXCESS", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
