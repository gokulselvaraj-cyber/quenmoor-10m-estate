// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageDocumentRater::ApacStorageDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage document");
    }
}

double ApacStorageDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageDocumentRater::baseRate(const ApacStorageDocumentInput& in) const {
    const double rate = lookup("APAC_STORAGE_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacStorageDocumentRater::validate(const ApacStorageDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacStorageDocumentRater::rateExcessByRoute(const ApacStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DOCUMENT.EXCESSBYROUTE", 1.00);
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

double ApacStorageDocumentRater::rateLevyByAge(const ApacStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DOCUMENT.LEVYBYAGE", 1.10);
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

double ApacStorageDocumentRater::rateExcess(const ApacStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DOCUMENT.EXCESS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageDocumentRater::rateDiscountByClass(const ApacStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DOCUMENT.DISCOUNTBYCLASS", 0.85);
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

double ApacStorageDocumentRater::rateLoadingForTerm(const ApacStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DOCUMENT.LOADINGFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageDocumentRater::rateLoadingForPeril(const ApacStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DOCUMENT.LOADINGFORPERIL", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageDocumentRater::rateLevy(const ApacStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DOCUMENT.LEVY", 1.25);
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

}  // namespace qnm::pricing
