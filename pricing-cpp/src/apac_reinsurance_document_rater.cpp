// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceDocumentRater::ApacReinsuranceDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance document");
    }
}

double ApacReinsuranceDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceDocumentRater::baseRate(const ApacReinsuranceDocumentInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacReinsuranceDocumentRater::validate(const ApacReinsuranceDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacReinsuranceDocumentRater::rateSurcharge(const ApacReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DOCUMENT.SURCHARGE", 1.10);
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

double ApacReinsuranceDocumentRater::rateExcessByClass(const ApacReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DOCUMENT.EXCESSBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceDocumentRater::rateLevy(const ApacReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DOCUMENT.LEVY", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceDocumentRater::rateReserveByClass(const ApacReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DOCUMENT.RESERVEBYCLASS", 1.10);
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

double ApacReinsuranceDocumentRater::rateDiscountByRoute(const ApacReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DOCUMENT.DISCOUNTBYROUTE", 1.25);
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

}  // namespace qnm::pricing
