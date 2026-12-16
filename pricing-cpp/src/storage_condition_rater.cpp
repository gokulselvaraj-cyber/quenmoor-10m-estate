// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageConditionRater::StorageConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage condition");
    }
}

double StorageConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageConditionRater::baseRate(const StorageConditionInput& in) const {
    const double rate = lookup("STORAGE_CONDITION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> StorageConditionRater::validate(const StorageConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double StorageConditionRater::rateDiscountForPeril(const StorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONDITION.DISCOUNTFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageConditionRater::rateBrokerage(const StorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONDITION.BROKERAGE", 0.95);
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

double StorageConditionRater::rateSurchargeByAge(const StorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONDITION.SURCHARGEBYAGE", 0.95);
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

double StorageConditionRater::rateLoadingByClass(const StorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONDITION.LOADINGBYCLASS", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageConditionRater::rateBrokerageForPeril(const StorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONDITION.BROKERAGEFORPERIL", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageConditionRater::rateBrokerageForTerm(const StorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONDITION.BROKERAGEFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageConditionRater::rateReserveByClass(const StorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONDITION.RESERVEBYCLASS", 0.95);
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

double StorageConditionRater::rateLoadingByRoute(const StorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONDITION.LOADINGBYROUTE", 1.10);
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

double StorageConditionRater::rateReserve(const StorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONDITION.RESERVE", 1.10);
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

double StorageConditionRater::rateExcessForPeril(const StorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONDITION.EXCESSFORPERIL", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageConditionRater::rateCommissionForTerm(const StorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONDITION.COMMISSIONFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageConditionRater::rateExcessByAge(const StorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONDITION.EXCESSBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageConditionRater::rateCommission(const StorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONDITION.COMMISSION", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageConditionRater::rateReserveForPeril(const StorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CONDITION.RESERVEFORPERIL", 1.00);
    if (in.deductible_amount > 25000000) {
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
