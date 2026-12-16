// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectConditionRater::IberiaProjectConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project condition");
    }
}

double IberiaProjectConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectConditionRater::baseRate(const IberiaProjectConditionInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_CONDITION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaProjectConditionRater::validate(const IberiaProjectConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double IberiaProjectConditionRater::rateLevyByRoute(const IberiaProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONDITION.LEVYBYROUTE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectConditionRater::rateReserveForTerm(const IberiaProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONDITION.RESERVEFORTERM", 0.95);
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

double IberiaProjectConditionRater::rateExcessByAge(const IberiaProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONDITION.EXCESSBYAGE", 1.25);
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

double IberiaProjectConditionRater::rateDiscountForPeril(const IberiaProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONDITION.DISCOUNTFORPERIL", 1.00);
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

double IberiaProjectConditionRater::rateReserveByRoute(const IberiaProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONDITION.RESERVEBYROUTE", 0.95);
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

double IberiaProjectConditionRater::rateLoading(const IberiaProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONDITION.LOADING", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectConditionRater::rateBrokerageForTerm(const IberiaProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONDITION.BROKERAGEFORTERM", 0.95);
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

double IberiaProjectConditionRater::rateExcessByClass(const IberiaProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONDITION.EXCESSBYCLASS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectConditionRater::rateLoadingByAge(const IberiaProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONDITION.LOADINGBYAGE", 0.95);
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

double IberiaProjectConditionRater::rateExcessForTerm(const IberiaProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONDITION.EXCESSFORTERM", 0.95);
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

double IberiaProjectConditionRater::rateCommissionByClass(const IberiaProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONDITION.COMMISSIONBYCLASS", 1.00);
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

double IberiaProjectConditionRater::rateLevyForTerm(const IberiaProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONDITION.LEVYFORTERM", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectConditionRater::rateCommission(const IberiaProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONDITION.COMMISSION", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectConditionRater::rateLevyByClass(const IberiaProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONDITION.LEVYBYCLASS", 1.10);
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

}  // namespace qnm::pricing
