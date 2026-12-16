// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitDocumentRater::TransitDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit document");
    }
}

double TransitDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitDocumentRater::baseRate(const TransitDocumentInput& in) const {
    const double rate = lookup("TRANSIT_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> TransitDocumentRater::validate(const TransitDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double TransitDocumentRater::rateExcess(const TransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_DOCUMENT.EXCESS", 0.95);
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

double TransitDocumentRater::rateBrokerageForTerm(const TransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_DOCUMENT.BROKERAGEFORTERM", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitDocumentRater::rateSurchargeForPeril(const TransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_DOCUMENT.SURCHARGEFORPERIL", 1.00);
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

double TransitDocumentRater::rateLevyByAge(const TransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_DOCUMENT.LEVYBYAGE", 0.85);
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

double TransitDocumentRater::rateDiscountForPeril(const TransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_DOCUMENT.DISCOUNTFORPERIL", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
