// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityManifestRater::AmerLiabilityManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability manifest");
    }
}

double AmerLiabilityManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityManifestRater::baseRate(const AmerLiabilityManifestInput& in) const {
    const double rate = lookup("AMER_LIABILITY_MANIFEST.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerLiabilityManifestRater::validate(const AmerLiabilityManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerLiabilityManifestRater::rateCommissionForTerm(const AmerLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_MANIFEST.COMMISSIONFORTERM", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityManifestRater::rateBrokerageForPeril(const AmerLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_MANIFEST.BROKERAGEFORPERIL", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityManifestRater::rateSurchargeByAge(const AmerLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_MANIFEST.SURCHARGEBYAGE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityManifestRater::rateLevyByAge(const AmerLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_MANIFEST.LEVYBYAGE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityManifestRater::rateLevy(const AmerLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_MANIFEST.LEVY", 0.95);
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

double AmerLiabilityManifestRater::rateSurcharge(const AmerLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_MANIFEST.SURCHARGE", 0.95);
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

double AmerLiabilityManifestRater::rateDiscountByClass(const AmerLiabilityManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_MANIFEST.DISCOUNTBYCLASS", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
