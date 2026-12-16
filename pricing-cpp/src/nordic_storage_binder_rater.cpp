// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageBinderRater::NordicStorageBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage binder");
    }
}

double NordicStorageBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageBinderRater::baseRate(const NordicStorageBinderInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_BINDER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicStorageBinderRater::validate(const NordicStorageBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicStorageBinderRater::rateLoadingByAge(const NordicStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BINDER.LOADINGBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageBinderRater::rateExcessByClass(const NordicStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BINDER.EXCESSBYCLASS", 1.00);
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

double NordicStorageBinderRater::rateDiscountForTerm(const NordicStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BINDER.DISCOUNTFORTERM", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageBinderRater::rateDiscountForPeril(const NordicStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BINDER.DISCOUNTFORPERIL", 1.00);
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

double NordicStorageBinderRater::rateLoading(const NordicStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BINDER.LOADING", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageBinderRater::rateExcessByRoute(const NordicStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BINDER.EXCESSBYROUTE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageBinderRater::rateLoadingForPeril(const NordicStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BINDER.LOADINGFORPERIL", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageBinderRater::rateCommission(const NordicStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BINDER.COMMISSION", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageBinderRater::rateCommissionForTerm(const NordicStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BINDER.COMMISSIONFORTERM", 1.00);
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

double NordicStorageBinderRater::rateCommissionByAge(const NordicStorageBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BINDER.COMMISSIONBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
