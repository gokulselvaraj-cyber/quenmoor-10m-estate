// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandDocumentRater::InlandDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland document");
    }
}

double InlandDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandDocumentRater::baseRate(const InlandDocumentInput& in) const {
    const double rate = lookup("INLAND_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> InlandDocumentRater::validate(const InlandDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double InlandDocumentRater::rateBrokerageByClass(const InlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DOCUMENT.BROKERAGEBYCLASS", 0.95);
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

double InlandDocumentRater::rateLevyForTerm(const InlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DOCUMENT.LEVYFORTERM", 1.00);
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

double InlandDocumentRater::rateLevy(const InlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DOCUMENT.LEVY", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandDocumentRater::rateBrokerage(const InlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DOCUMENT.BROKERAGE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandDocumentRater::rateSurchargeForPeril(const InlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DOCUMENT.SURCHARGEFORPERIL", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandDocumentRater::rateLoadingByClass(const InlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DOCUMENT.LOADINGBYCLASS", 1.10);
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

double InlandDocumentRater::rateExcessForTerm(const InlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DOCUMENT.EXCESSFORTERM", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandDocumentRater::rateLevyForPeril(const InlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DOCUMENT.LEVYFORPERIL", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
