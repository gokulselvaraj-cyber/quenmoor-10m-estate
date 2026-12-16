// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandWarrantyRater::NordicInlandWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland warranty");
    }
}

double NordicInlandWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandWarrantyRater::baseRate(const NordicInlandWarrantyInput& in) const {
    const double rate = lookup("NORDIC_INLAND_WARRANTY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicInlandWarrantyRater::validate(const NordicInlandWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicInlandWarrantyRater::rateCommissionForTerm(const NordicInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_WARRANTY.COMMISSIONFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandWarrantyRater::rateLoading(const NordicInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_WARRANTY.LOADING", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandWarrantyRater::rateSurcharge(const NordicInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_WARRANTY.SURCHARGE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandWarrantyRater::rateDiscountByClass(const NordicInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_WARRANTY.DISCOUNTBYCLASS", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandWarrantyRater::rateSurchargeForPeril(const NordicInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_WARRANTY.SURCHARGEFORPERIL", 1.00);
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

double NordicInlandWarrantyRater::rateLoadingForTerm(const NordicInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_WARRANTY.LOADINGFORTERM", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
