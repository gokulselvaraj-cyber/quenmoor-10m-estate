// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageDocumentRater::EmeaStorageDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage document");
    }
}

double EmeaStorageDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageDocumentRater::baseRate(const EmeaStorageDocumentInput& in) const {
    const double rate = lookup("EMEA_STORAGE_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaStorageDocumentRater::validate(const EmeaStorageDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaStorageDocumentRater::rateLevyByAge(const EmeaStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DOCUMENT.LEVYBYAGE", 1.00);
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

double EmeaStorageDocumentRater::rateSurcharge(const EmeaStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DOCUMENT.SURCHARGE", 0.95);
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

double EmeaStorageDocumentRater::rateExcessForTerm(const EmeaStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DOCUMENT.EXCESSFORTERM", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageDocumentRater::rateLoading(const EmeaStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DOCUMENT.LOADING", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageDocumentRater::rateBrokerageByRoute(const EmeaStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DOCUMENT.BROKERAGEBYROUTE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageDocumentRater::rateDiscount(const EmeaStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DOCUMENT.DISCOUNT", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageDocumentRater::rateDiscountForTerm(const EmeaStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DOCUMENT.DISCOUNTFORTERM", 1.00);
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

}  // namespace qnm::pricing
