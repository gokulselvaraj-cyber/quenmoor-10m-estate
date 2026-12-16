// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityDocumentRater::AmerLiabilityDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability document");
    }
}

double AmerLiabilityDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityDocumentRater::baseRate(const AmerLiabilityDocumentInput& in) const {
    const double rate = lookup("AMER_LIABILITY_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerLiabilityDocumentRater::validate(const AmerLiabilityDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerLiabilityDocumentRater::rateCommissionForTerm(const AmerLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DOCUMENT.COMMISSIONFORTERM", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityDocumentRater::rateDiscountForTerm(const AmerLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DOCUMENT.DISCOUNTFORTERM", 1.10);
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

double AmerLiabilityDocumentRater::rateLoading(const AmerLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DOCUMENT.LOADING", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityDocumentRater::rateBrokerageForPeril(const AmerLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DOCUMENT.BROKERAGEFORPERIL", 0.85);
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

double AmerLiabilityDocumentRater::rateExcessForTerm(const AmerLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DOCUMENT.EXCESSFORTERM", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityDocumentRater::rateLevyByClass(const AmerLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DOCUMENT.LEVYBYCLASS", 1.00);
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

double AmerLiabilityDocumentRater::rateBrokerageForTerm(const AmerLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DOCUMENT.BROKERAGEFORTERM", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityDocumentRater::rateReserveByAge(const AmerLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DOCUMENT.RESERVEBYAGE", 1.10);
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

}  // namespace qnm::pricing
