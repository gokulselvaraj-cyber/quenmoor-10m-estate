// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectConditionRater::ApacProjectConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project condition");
    }
}

double ApacProjectConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectConditionRater::baseRate(const ApacProjectConditionInput& in) const {
    const double rate = lookup("APAC_PROJECT_CONDITION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacProjectConditionRater::validate(const ApacProjectConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacProjectConditionRater::rateLoadingByClass(const ApacProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONDITION.LOADINGBYCLASS", 0.95);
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

double ApacProjectConditionRater::rateLoading(const ApacProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONDITION.LOADING", 1.10);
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

double ApacProjectConditionRater::rateCommissionByRoute(const ApacProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONDITION.COMMISSIONBYROUTE", 1.25);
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

double ApacProjectConditionRater::rateLoadingByRoute(const ApacProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONDITION.LOADINGBYROUTE", 1.10);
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

double ApacProjectConditionRater::rateSurchargeForTerm(const ApacProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONDITION.SURCHARGEFORTERM", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectConditionRater::rateDiscountByRoute(const ApacProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONDITION.DISCOUNTBYROUTE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectConditionRater::rateReserveForTerm(const ApacProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONDITION.RESERVEFORTERM", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectConditionRater::rateDiscountForPeril(const ApacProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONDITION.DISCOUNTFORPERIL", 0.95);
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

double ApacProjectConditionRater::rateExcessByRoute(const ApacProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONDITION.EXCESSBYROUTE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectConditionRater::rateDiscount(const ApacProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONDITION.DISCOUNT", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectConditionRater::rateLevy(const ApacProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONDITION.LEVY", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectConditionRater::rateBrokerageByAge(const ApacProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONDITION.BROKERAGEBYAGE", 1.10);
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

double ApacProjectConditionRater::rateDiscountForTerm(const ApacProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONDITION.DISCOUNTFORTERM", 1.25);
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

double ApacProjectConditionRater::rateExcessByClass(const ApacProjectConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CONDITION.EXCESSBYCLASS", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
