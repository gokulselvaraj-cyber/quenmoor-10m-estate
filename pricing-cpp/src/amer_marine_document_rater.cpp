// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineDocumentRater::AmerMarineDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine document");
    }
}

double AmerMarineDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineDocumentRater::baseRate(const AmerMarineDocumentInput& in) const {
    const double rate = lookup("AMER_MARINE_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerMarineDocumentRater::validate(const AmerMarineDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerMarineDocumentRater::rateLoading(const AmerMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DOCUMENT.LOADING", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineDocumentRater::rateLevyForPeril(const AmerMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DOCUMENT.LEVYFORPERIL", 1.25);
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

double AmerMarineDocumentRater::rateExcessForTerm(const AmerMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DOCUMENT.EXCESSFORTERM", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineDocumentRater::rateExcessByAge(const AmerMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DOCUMENT.EXCESSBYAGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineDocumentRater::rateExcessForPeril(const AmerMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DOCUMENT.EXCESSFORPERIL", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineDocumentRater::rateCommissionByAge(const AmerMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DOCUMENT.COMMISSIONBYAGE", 1.00);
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

double AmerMarineDocumentRater::rateBrokerageForPeril(const AmerMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DOCUMENT.BROKERAGEFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineDocumentRater::rateLevyByAge(const AmerMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DOCUMENT.LEVYBYAGE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineDocumentRater::rateExcess(const AmerMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DOCUMENT.EXCESS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineDocumentRater::rateBrokerageByAge(const AmerMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DOCUMENT.BROKERAGEBYAGE", 0.95);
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

double AmerMarineDocumentRater::rateLevyForTerm(const AmerMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DOCUMENT.LEVYFORTERM", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
