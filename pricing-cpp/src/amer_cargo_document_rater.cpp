// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoDocumentRater::AmerCargoDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo document");
    }
}

double AmerCargoDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoDocumentRater::baseRate(const AmerCargoDocumentInput& in) const {
    const double rate = lookup("AMER_CARGO_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerCargoDocumentRater::validate(const AmerCargoDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerCargoDocumentRater::rateReserve(const AmerCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_DOCUMENT.RESERVE", 0.85);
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

double AmerCargoDocumentRater::rateLoading(const AmerCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_DOCUMENT.LOADING", 1.00);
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

double AmerCargoDocumentRater::rateBrokerageByAge(const AmerCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_DOCUMENT.BROKERAGEBYAGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoDocumentRater::rateCommissionByClass(const AmerCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_DOCUMENT.COMMISSIONBYCLASS", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoDocumentRater::rateExcessByAge(const AmerCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_DOCUMENT.EXCESSBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
