// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetConditionRater::IberiaFleetConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet condition");
    }
}

double IberiaFleetConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetConditionRater::baseRate(const IberiaFleetConditionInput& in) const {
    const double rate = lookup("IBERIA_FLEET_CONDITION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaFleetConditionRater::validate(const IberiaFleetConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaFleetConditionRater::rateSurchargeByAge(const IberiaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONDITION.SURCHARGEBYAGE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetConditionRater::rateExcessByAge(const IberiaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONDITION.EXCESSBYAGE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetConditionRater::rateSurchargeForPeril(const IberiaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONDITION.SURCHARGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetConditionRater::rateLevyForTerm(const IberiaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONDITION.LEVYFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetConditionRater::rateExcessForTerm(const IberiaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONDITION.EXCESSFORTERM", 0.95);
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

double IberiaFleetConditionRater::rateBrokerageForTerm(const IberiaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONDITION.BROKERAGEFORTERM", 1.25);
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

double IberiaFleetConditionRater::rateReserveByAge(const IberiaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONDITION.RESERVEBYAGE", 1.10);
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

double IberiaFleetConditionRater::rateDiscountByAge(const IberiaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONDITION.DISCOUNTBYAGE", 0.85);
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

double IberiaFleetConditionRater::rateLoadingForTerm(const IberiaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONDITION.LOADINGFORTERM", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetConditionRater::rateCommissionForPeril(const IberiaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONDITION.COMMISSIONFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetConditionRater::rateLevy(const IberiaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONDITION.LEVY", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetConditionRater::rateBrokerageByClass(const IberiaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONDITION.BROKERAGEBYCLASS", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetConditionRater::rateReserveByRoute(const IberiaFleetConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CONDITION.RESERVEBYROUTE", 0.85);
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

}  // namespace qnm::pricing
