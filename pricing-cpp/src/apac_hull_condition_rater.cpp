// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullConditionRater::ApacHullConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull condition");
    }
}

double ApacHullConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullConditionRater::baseRate(const ApacHullConditionInput& in) const {
    const double rate = lookup("APAC_HULL_CONDITION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacHullConditionRater::validate(const ApacHullConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ApacHullConditionRater::rateBrokerage(const ApacHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONDITION.BROKERAGE", 0.95);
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

double ApacHullConditionRater::rateSurchargeByClass(const ApacHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONDITION.SURCHARGEBYCLASS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullConditionRater::rateLevyByAge(const ApacHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONDITION.LEVYBYAGE", 0.95);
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

double ApacHullConditionRater::rateBrokerageForPeril(const ApacHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONDITION.BROKERAGEFORPERIL", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullConditionRater::rateDiscountByAge(const ApacHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONDITION.DISCOUNTBYAGE", 0.85);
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

double ApacHullConditionRater::rateDiscountForPeril(const ApacHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONDITION.DISCOUNTFORPERIL", 1.25);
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

double ApacHullConditionRater::rateSurchargeByAge(const ApacHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONDITION.SURCHARGEBYAGE", 0.85);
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

double ApacHullConditionRater::rateCommissionForPeril(const ApacHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONDITION.COMMISSIONFORPERIL", 0.95);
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

double ApacHullConditionRater::rateCommissionByRoute(const ApacHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONDITION.COMMISSIONBYROUTE", 1.25);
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

double ApacHullConditionRater::rateDiscountByClass(const ApacHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONDITION.DISCOUNTBYCLASS", 0.95);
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

double ApacHullConditionRater::rateExcessForPeril(const ApacHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONDITION.EXCESSFORPERIL", 0.85);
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

double ApacHullConditionRater::rateSurcharge(const ApacHullConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONDITION.SURCHARGE", 0.85);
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

}  // namespace qnm::pricing
