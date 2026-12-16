// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityManifestRater::NordicLiabilityManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability manifest");
    }
}

double NordicLiabilityManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityManifestRater::baseRate(const NordicLiabilityManifestInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_MANIFEST.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicLiabilityManifestRater::validate(const NordicLiabilityManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicLiabilityManifestRater::rateLevyByRoute(const NordicLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_MANIFEST.LEVYBYROUTE", 1.00);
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

double NordicLiabilityManifestRater::rateSurchargeByClass(const NordicLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_MANIFEST.SURCHARGEBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityManifestRater::rateReserveByAge(const NordicLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_MANIFEST.RESERVEBYAGE", 1.00);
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

double NordicLiabilityManifestRater::rateExcessForTerm(const NordicLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_MANIFEST.EXCESSFORTERM", 0.85);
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

double NordicLiabilityManifestRater::rateDiscount(const NordicLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_MANIFEST.DISCOUNT", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityManifestRater::rateReserveByRoute(const NordicLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_MANIFEST.RESERVEBYROUTE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityManifestRater::rateLevy(const NordicLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_MANIFEST.LEVY", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityManifestRater::rateExcessByAge(const NordicLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_MANIFEST.EXCESSBYAGE", 1.25);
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

double NordicLiabilityManifestRater::rateCommissionForTerm(const NordicLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_MANIFEST.COMMISSIONFORTERM", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityManifestRater::rateBrokerageByRoute(const NordicLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_MANIFEST.BROKERAGEBYROUTE", 1.00);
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

}  // namespace qnm::pricing
