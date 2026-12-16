// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceDocumentRater::EmeaReinsuranceDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance document");
    }
}

double EmeaReinsuranceDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceDocumentRater::baseRate(const EmeaReinsuranceDocumentInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_DOCUMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceDocumentRater::validate(const EmeaReinsuranceDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaReinsuranceDocumentRater::rateExcess(const EmeaReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DOCUMENT.EXCESS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceDocumentRater::rateLoadingByAge(const EmeaReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DOCUMENT.LOADINGBYAGE", 1.25);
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

double EmeaReinsuranceDocumentRater::rateReserveByClass(const EmeaReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DOCUMENT.RESERVEBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceDocumentRater::rateDiscountForPeril(const EmeaReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DOCUMENT.DISCOUNTFORPERIL", 1.00);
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

double EmeaReinsuranceDocumentRater::rateLevyForTerm(const EmeaReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DOCUMENT.LEVYFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceDocumentRater::rateDiscountByClass(const EmeaReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DOCUMENT.DISCOUNTBYCLASS", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceDocumentRater::rateLoadingByClass(const EmeaReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DOCUMENT.LOADINGBYCLASS", 0.95);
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

double EmeaReinsuranceDocumentRater::rateBrokerageForPeril(const EmeaReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DOCUMENT.BROKERAGEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
