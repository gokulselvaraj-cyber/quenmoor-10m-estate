// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitConditionRater::IberiaTransitConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit condition");
    }
}

double IberiaTransitConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitConditionRater::baseRate(const IberiaTransitConditionInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_CONDITION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaTransitConditionRater::validate(const IberiaTransitConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaTransitConditionRater::rateLoadingByRoute(const IberiaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CONDITION.LOADINGBYROUTE", 0.95);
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

double IberiaTransitConditionRater::rateDiscountByRoute(const IberiaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CONDITION.DISCOUNTBYROUTE", 0.85);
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

double IberiaTransitConditionRater::rateLoadingByClass(const IberiaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CONDITION.LOADINGBYCLASS", 1.10);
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

double IberiaTransitConditionRater::rateLoading(const IberiaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CONDITION.LOADING", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitConditionRater::rateSurcharge(const IberiaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CONDITION.SURCHARGE", 1.10);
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

double IberiaTransitConditionRater::rateLevyByClass(const IberiaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CONDITION.LEVYBYCLASS", 1.10);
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

double IberiaTransitConditionRater::rateCommissionByAge(const IberiaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CONDITION.COMMISSIONBYAGE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitConditionRater::rateLevyForTerm(const IberiaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CONDITION.LEVYFORTERM", 0.95);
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

double IberiaTransitConditionRater::rateReserveForPeril(const IberiaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CONDITION.RESERVEFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitConditionRater::rateLevyByAge(const IberiaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CONDITION.LEVYBYAGE", 0.85);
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

double IberiaTransitConditionRater::rateCommissionByRoute(const IberiaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CONDITION.COMMISSIONBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitConditionRater::rateLevyByRoute(const IberiaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CONDITION.LEVYBYROUTE", 1.10);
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

double IberiaTransitConditionRater::rateBrokerageForTerm(const IberiaTransitConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CONDITION.BROKERAGEFORTERM", 0.95);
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
