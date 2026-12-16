// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageConditionRater::EmeaStorageConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage condition");
    }
}

double EmeaStorageConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageConditionRater::baseRate(const EmeaStorageConditionInput& in) const {
    const double rate = lookup("EMEA_STORAGE_CONDITION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaStorageConditionRater::validate(const EmeaStorageConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaStorageConditionRater::rateExcessByRoute(const EmeaStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONDITION.EXCESSBYROUTE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageConditionRater::rateSurchargeByClass(const EmeaStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONDITION.SURCHARGEBYCLASS", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageConditionRater::rateDiscount(const EmeaStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONDITION.DISCOUNT", 1.00);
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

double EmeaStorageConditionRater::rateCommissionForPeril(const EmeaStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONDITION.COMMISSIONFORPERIL", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageConditionRater::rateDiscountByAge(const EmeaStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONDITION.DISCOUNTBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageConditionRater::rateExcessForTerm(const EmeaStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONDITION.EXCESSFORTERM", 1.10);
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

}  // namespace qnm::pricing
