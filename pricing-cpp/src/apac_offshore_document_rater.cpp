// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreDocumentRater::ApacOffshoreDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore document");
    }
}

double ApacOffshoreDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreDocumentRater::baseRate(const ApacOffshoreDocumentInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacOffshoreDocumentRater::validate(const ApacOffshoreDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacOffshoreDocumentRater::rateLoadingByClass(const ApacOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DOCUMENT.LOADINGBYCLASS", 1.25);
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

double ApacOffshoreDocumentRater::rateCommissionForTerm(const ApacOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DOCUMENT.COMMISSIONFORTERM", 1.00);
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

double ApacOffshoreDocumentRater::rateLoadingForTerm(const ApacOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DOCUMENT.LOADINGFORTERM", 0.95);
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

double ApacOffshoreDocumentRater::rateCommissionForPeril(const ApacOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DOCUMENT.COMMISSIONFORPERIL", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreDocumentRater::rateExcess(const ApacOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DOCUMENT.EXCESS", 1.00);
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

double ApacOffshoreDocumentRater::rateLoading(const ApacOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DOCUMENT.LOADING", 1.00);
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

double ApacOffshoreDocumentRater::rateBrokerageByClass(const ApacOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DOCUMENT.BROKERAGEBYCLASS", 1.00);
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
