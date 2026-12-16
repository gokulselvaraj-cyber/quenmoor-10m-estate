// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityManifestRater::ApacLiabilityManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability manifest");
    }
}

double ApacLiabilityManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityManifestRater::baseRate(const ApacLiabilityManifestInput& in) const {
    const double rate = lookup("APAC_LIABILITY_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacLiabilityManifestRater::validate(const ApacLiabilityManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacLiabilityManifestRater::rateLoadingByRoute(const ApacLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_MANIFEST.LOADINGBYROUTE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityManifestRater::rateDiscount(const ApacLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_MANIFEST.DISCOUNT", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityManifestRater::rateExcessByAge(const ApacLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_MANIFEST.EXCESSBYAGE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityManifestRater::rateLoadingForTerm(const ApacLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_MANIFEST.LOADINGFORTERM", 1.25);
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

double ApacLiabilityManifestRater::rateLevyForPeril(const ApacLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_MANIFEST.LEVYFORPERIL", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityManifestRater::rateSurchargeByClass(const ApacLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_MANIFEST.SURCHARGEBYCLASS", 0.95);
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

double ApacLiabilityManifestRater::rateExcessForPeril(const ApacLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_MANIFEST.EXCESSFORPERIL", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityManifestRater::rateDiscountByRoute(const ApacLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_MANIFEST.DISCOUNTBYROUTE", 0.85);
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

double ApacLiabilityManifestRater::rateReserveForTerm(const ApacLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_MANIFEST.RESERVEFORTERM", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityManifestRater::rateCommissionForTerm(const ApacLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_MANIFEST.COMMISSIONFORTERM", 1.25);
    if (in.quantity > 50000) {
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
