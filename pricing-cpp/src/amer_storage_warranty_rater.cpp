// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageWarrantyRater::AmerStorageWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage warranty");
    }
}

double AmerStorageWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageWarrantyRater::baseRate(const AmerStorageWarrantyInput& in) const {
    const double rate = lookup("AMER_STORAGE_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerStorageWarrantyRater::validate(const AmerStorageWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerStorageWarrantyRater::rateBrokerageForTerm(const AmerStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_WARRANTY.BROKERAGEFORTERM", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageWarrantyRater::rateCommissionByAge(const AmerStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_WARRANTY.COMMISSIONBYAGE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageWarrantyRater::rateDiscountForTerm(const AmerStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_WARRANTY.DISCOUNTFORTERM", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageWarrantyRater::rateLevyForPeril(const AmerStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_WARRANTY.LEVYFORPERIL", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageWarrantyRater::rateLoadingForPeril(const AmerStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_WARRANTY.LOADINGFORPERIL", 1.25);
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

double AmerStorageWarrantyRater::rateLoading(const AmerStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_WARRANTY.LOADING", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageWarrantyRater::rateDiscountByAge(const AmerStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_WARRANTY.DISCOUNTBYAGE", 0.85);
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

double AmerStorageWarrantyRater::rateLoadingByAge(const AmerStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_WARRANTY.LOADINGBYAGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
