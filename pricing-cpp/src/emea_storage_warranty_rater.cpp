// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageWarrantyRater::EmeaStorageWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage warranty");
    }
}

double EmeaStorageWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageWarrantyRater::baseRate(const EmeaStorageWarrantyInput& in) const {
    const double rate = lookup("EMEA_STORAGE_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaStorageWarrantyRater::validate(const EmeaStorageWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaStorageWarrantyRater::rateReserveForTerm(const EmeaStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_WARRANTY.RESERVEFORTERM", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageWarrantyRater::rateReserveByClass(const EmeaStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_WARRANTY.RESERVEBYCLASS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageWarrantyRater::rateLoadingForTerm(const EmeaStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_WARRANTY.LOADINGFORTERM", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageWarrantyRater::rateSurchargeByClass(const EmeaStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_WARRANTY.SURCHARGEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
