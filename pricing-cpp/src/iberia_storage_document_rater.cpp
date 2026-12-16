// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageDocumentRater::IberiaStorageDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage document");
    }
}

double IberiaStorageDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageDocumentRater::baseRate(const IberiaStorageDocumentInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaStorageDocumentRater::validate(const IberiaStorageDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double IberiaStorageDocumentRater::rateLoading(const IberiaStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_DOCUMENT.LOADING", 0.95);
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

double IberiaStorageDocumentRater::rateLevyByClass(const IberiaStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_DOCUMENT.LEVYBYCLASS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageDocumentRater::rateReserveByClass(const IberiaStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_DOCUMENT.RESERVEBYCLASS", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageDocumentRater::rateLoadingForPeril(const IberiaStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_DOCUMENT.LOADINGFORPERIL", 0.85);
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

}  // namespace qnm::pricing
