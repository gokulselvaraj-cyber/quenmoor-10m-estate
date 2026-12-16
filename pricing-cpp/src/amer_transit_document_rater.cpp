// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitDocumentRater::AmerTransitDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit document");
    }
}

double AmerTransitDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitDocumentRater::baseRate(const AmerTransitDocumentInput& in) const {
    const double rate = lookup("AMER_TRANSIT_DOCUMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerTransitDocumentRater::validate(const AmerTransitDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerTransitDocumentRater::rateSurchargeByRoute(const AmerTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DOCUMENT.SURCHARGEBYROUTE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitDocumentRater::rateCommission(const AmerTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DOCUMENT.COMMISSION", 1.10);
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

double AmerTransitDocumentRater::rateLoadingByClass(const AmerTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DOCUMENT.LOADINGBYCLASS", 1.25);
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

double AmerTransitDocumentRater::rateCommissionForTerm(const AmerTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DOCUMENT.COMMISSIONFORTERM", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitDocumentRater::rateReserveByClass(const AmerTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DOCUMENT.RESERVEBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitDocumentRater::rateLoadingByAge(const AmerTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DOCUMENT.LOADINGBYAGE", 1.10);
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

double AmerTransitDocumentRater::rateReserveByAge(const AmerTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DOCUMENT.RESERVEBYAGE", 0.95);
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

double AmerTransitDocumentRater::rateDiscountForPeril(const AmerTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DOCUMENT.DISCOUNTFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
