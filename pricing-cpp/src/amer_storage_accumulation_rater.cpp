// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageAccumulationRater::AmerStorageAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage accumulation");
    }
}

double AmerStorageAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageAccumulationRater::baseRate(const AmerStorageAccumulationInput& in) const {
    const double rate = lookup("AMER_STORAGE_ACCUMULATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerStorageAccumulationRater::validate(const AmerStorageAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerStorageAccumulationRater::rateLoadingForPeril(const AmerStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ACCUMULATION.LOADINGFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageAccumulationRater::rateReserveByAge(const AmerStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ACCUMULATION.RESERVEBYAGE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageAccumulationRater::rateReserveForTerm(const AmerStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ACCUMULATION.RESERVEFORTERM", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageAccumulationRater::rateCommissionForPeril(const AmerStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ACCUMULATION.COMMISSIONFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageAccumulationRater::rateLevyByClass(const AmerStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ACCUMULATION.LEVYBYCLASS", 1.00);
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

double AmerStorageAccumulationRater::rateCommissionByAge(const AmerStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_ACCUMULATION.COMMISSIONBYAGE", 1.10);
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

}  // namespace qnm::pricing
