// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageConditionRater::NordicStorageConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage condition");
    }
}

double NordicStorageConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageConditionRater::baseRate(const NordicStorageConditionInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_CONDITION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicStorageConditionRater::validate(const NordicStorageConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicStorageConditionRater::rateReserveByRoute(const NordicStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONDITION.RESERVEBYROUTE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageConditionRater::rateReserve(const NordicStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONDITION.RESERVE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageConditionRater::rateReserveForPeril(const NordicStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONDITION.RESERVEFORPERIL", 1.00);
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

double NordicStorageConditionRater::rateBrokerageByRoute(const NordicStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONDITION.BROKERAGEBYROUTE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageConditionRater::rateLevyByClass(const NordicStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONDITION.LEVYBYCLASS", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageConditionRater::rateCommissionByRoute(const NordicStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONDITION.COMMISSIONBYROUTE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageConditionRater::rateLevyForTerm(const NordicStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONDITION.LEVYFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageConditionRater::rateExcessByClass(const NordicStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONDITION.EXCESSBYCLASS", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageConditionRater::rateDiscount(const NordicStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONDITION.DISCOUNT", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageConditionRater::rateReserveByAge(const NordicStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONDITION.RESERVEBYAGE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageConditionRater::rateSurchargeForPeril(const NordicStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONDITION.SURCHARGEFORPERIL", 1.25);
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

double NordicStorageConditionRater::rateLoadingForPeril(const NordicStorageConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_CONDITION.LOADINGFORPERIL", 0.95);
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

}  // namespace qnm::pricing
