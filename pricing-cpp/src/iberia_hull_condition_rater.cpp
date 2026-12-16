// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullConditionRater::IberiaHullConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull condition");
    }
}

double IberiaHullConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullConditionRater::baseRate(const IberiaHullConditionInput& in) const {
    const double rate = lookup("IBERIA_HULL_CONDITION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaHullConditionRater::validate(const IberiaHullConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaHullConditionRater::rateBrokerage(const IberiaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CONDITION.BROKERAGE", 1.25);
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

double IberiaHullConditionRater::rateExcessByRoute(const IberiaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CONDITION.EXCESSBYROUTE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullConditionRater::rateBrokerageByAge(const IberiaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CONDITION.BROKERAGEBYAGE", 1.00);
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

double IberiaHullConditionRater::rateSurchargeForPeril(const IberiaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CONDITION.SURCHARGEFORPERIL", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullConditionRater::rateSurcharge(const IberiaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CONDITION.SURCHARGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullConditionRater::rateDiscountByRoute(const IberiaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CONDITION.DISCOUNTBYROUTE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullConditionRater::rateCommissionForPeril(const IberiaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CONDITION.COMMISSIONFORPERIL", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullConditionRater::rateSurchargeForTerm(const IberiaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CONDITION.SURCHARGEFORTERM", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullConditionRater::rateCommissionByRoute(const IberiaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CONDITION.COMMISSIONBYROUTE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullConditionRater::rateCommissionForTerm(const IberiaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CONDITION.COMMISSIONFORTERM", 1.25);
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

double IberiaHullConditionRater::rateCommissionByClass(const IberiaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CONDITION.COMMISSIONBYCLASS", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullConditionRater::rateExcessForTerm(const IberiaHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CONDITION.EXCESSFORTERM", 0.85);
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

}  // namespace qnm::pricing
