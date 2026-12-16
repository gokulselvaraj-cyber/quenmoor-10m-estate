// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetConditionRater::EmeaFleetConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet condition");
    }
}

double EmeaFleetConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetConditionRater::baseRate(const EmeaFleetConditionInput& in) const {
    const double rate = lookup("EMEA_FLEET_CONDITION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaFleetConditionRater::validate(const EmeaFleetConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double EmeaFleetConditionRater::rateExcessForPeril(const EmeaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CONDITION.EXCESSFORPERIL", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetConditionRater::rateSurchargeForPeril(const EmeaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CONDITION.SURCHARGEFORPERIL", 1.25);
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

double EmeaFleetConditionRater::rateCommissionByClass(const EmeaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CONDITION.COMMISSIONBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetConditionRater::rateDiscountByRoute(const EmeaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CONDITION.DISCOUNTBYROUTE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetConditionRater::rateDiscountByAge(const EmeaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CONDITION.DISCOUNTBYAGE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetConditionRater::rateLevyByRoute(const EmeaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CONDITION.LEVYBYROUTE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetConditionRater::rateLoadingForTerm(const EmeaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CONDITION.LOADINGFORTERM", 0.85);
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

double EmeaFleetConditionRater::rateLoadingByClass(const EmeaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CONDITION.LOADINGBYCLASS", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetConditionRater::rateLevyForTerm(const EmeaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CONDITION.LEVYFORTERM", 0.95);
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

double EmeaFleetConditionRater::rateReserveByAge(const EmeaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CONDITION.RESERVEBYAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetConditionRater::rateExcessByAge(const EmeaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CONDITION.EXCESSBYAGE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
