// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityManifestRater::EmeaLiabilityManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability manifest");
    }
}

double EmeaLiabilityManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityManifestRater::baseRate(const EmeaLiabilityManifestInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_MANIFEST.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaLiabilityManifestRater::validate(const EmeaLiabilityManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaLiabilityManifestRater::rateCommission(const EmeaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_MANIFEST.COMMISSION", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityManifestRater::rateBrokerageForTerm(const EmeaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_MANIFEST.BROKERAGEFORTERM", 1.25);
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

double EmeaLiabilityManifestRater::rateLoadingForTerm(const EmeaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_MANIFEST.LOADINGFORTERM", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityManifestRater::rateLevyForPeril(const EmeaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_MANIFEST.LEVYFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityManifestRater::rateDiscountByAge(const EmeaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_MANIFEST.DISCOUNTBYAGE", 0.95);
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

double EmeaLiabilityManifestRater::rateExcessByAge(const EmeaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_MANIFEST.EXCESSBYAGE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityManifestRater::rateLoadingByRoute(const EmeaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_MANIFEST.LOADINGBYROUTE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityManifestRater::rateLevyForTerm(const EmeaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_MANIFEST.LEVYFORTERM", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityManifestRater::rateExcessForPeril(const EmeaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_MANIFEST.EXCESSFORPERIL", 1.00);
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

double EmeaLiabilityManifestRater::rateLoadingForPeril(const EmeaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_MANIFEST.LOADINGFORPERIL", 1.25);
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

double EmeaLiabilityManifestRater::rateLevyByClass(const EmeaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_MANIFEST.LEVYBYCLASS", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityManifestRater::rateCommissionByRoute(const EmeaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_MANIFEST.COMMISSIONBYROUTE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityManifestRater::rateSurchargeByRoute(const EmeaLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_MANIFEST.SURCHARGEBYROUTE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
