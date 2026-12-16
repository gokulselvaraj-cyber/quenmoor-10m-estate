// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageConditionRater::IberiaStorageConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage condition");
    }
}

double IberiaStorageConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageConditionRater::baseRate(const IberiaStorageConditionInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_CONDITION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaStorageConditionRater::validate(const IberiaStorageConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaStorageConditionRater::rateLoadingByAge(const IberiaStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CONDITION.LOADINGBYAGE", 0.85);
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

double IberiaStorageConditionRater::rateDiscountForPeril(const IberiaStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CONDITION.DISCOUNTFORPERIL", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageConditionRater::rateSurchargeForPeril(const IberiaStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CONDITION.SURCHARGEFORPERIL", 0.85);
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

double IberiaStorageConditionRater::rateLoadingForPeril(const IberiaStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CONDITION.LOADINGFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageConditionRater::rateExcess(const IberiaStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CONDITION.EXCESS", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageConditionRater::rateReserveForTerm(const IberiaStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CONDITION.RESERVEFORTERM", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageConditionRater::rateCommissionForTerm(const IberiaStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CONDITION.COMMISSIONFORTERM", 0.85);
    if (in.line_count > 50000) {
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
