// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandConditionRater::AmerInlandConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland condition");
    }
}

double AmerInlandConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandConditionRater::baseRate(const AmerInlandConditionInput& in) const {
    const double rate = lookup("AMER_INLAND_CONDITION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerInlandConditionRater::validate(const AmerInlandConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerInlandConditionRater::rateDiscountForTerm(const AmerInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONDITION.DISCOUNTFORTERM", 0.85);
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

double AmerInlandConditionRater::rateSurcharge(const AmerInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONDITION.SURCHARGE", 1.25);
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

double AmerInlandConditionRater::rateSurchargeForPeril(const AmerInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONDITION.SURCHARGEFORPERIL", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandConditionRater::rateDiscount(const AmerInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONDITION.DISCOUNT", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandConditionRater::rateLoadingByClass(const AmerInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONDITION.LOADINGBYCLASS", 0.85);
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

double AmerInlandConditionRater::rateLoadingForPeril(const AmerInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONDITION.LOADINGFORPERIL", 0.85);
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

double AmerInlandConditionRater::rateCommissionForTerm(const AmerInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONDITION.COMMISSIONFORTERM", 0.95);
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

double AmerInlandConditionRater::rateSurchargeForTerm(const AmerInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONDITION.SURCHARGEFORTERM", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandConditionRater::rateLevyByAge(const AmerInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONDITION.LEVYBYAGE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandConditionRater::rateReserveForPeril(const AmerInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONDITION.RESERVEFORPERIL", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandConditionRater::rateLevyByRoute(const AmerInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONDITION.LEVYBYROUTE", 1.10);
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

double AmerInlandConditionRater::rateBrokerageByAge(const AmerInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONDITION.BROKERAGEBYAGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandConditionRater::rateReserveByRoute(const AmerInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONDITION.RESERVEBYROUTE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandConditionRater::rateBrokerage(const AmerInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONDITION.BROKERAGE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
