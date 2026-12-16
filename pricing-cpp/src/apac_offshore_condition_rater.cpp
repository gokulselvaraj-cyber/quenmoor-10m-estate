// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreConditionRater::ApacOffshoreConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore condition");
    }
}

double ApacOffshoreConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreConditionRater::baseRate(const ApacOffshoreConditionInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_CONDITION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacOffshoreConditionRater::validate(const ApacOffshoreConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ApacOffshoreConditionRater::rateSurchargeByRoute(const ApacOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONDITION.SURCHARGEBYROUTE", 1.00);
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

double ApacOffshoreConditionRater::rateExcessForTerm(const ApacOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONDITION.EXCESSFORTERM", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreConditionRater::rateReserveForTerm(const ApacOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONDITION.RESERVEFORTERM", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreConditionRater::rateSurchargeByAge(const ApacOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONDITION.SURCHARGEBYAGE", 1.10);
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

double ApacOffshoreConditionRater::rateLevyByClass(const ApacOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONDITION.LEVYBYCLASS", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreConditionRater::rateSurchargeForTerm(const ApacOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONDITION.SURCHARGEFORTERM", 0.95);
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

double ApacOffshoreConditionRater::rateReserveByAge(const ApacOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONDITION.RESERVEBYAGE", 1.00);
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

double ApacOffshoreConditionRater::rateCommissionByAge(const ApacOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONDITION.COMMISSIONBYAGE", 0.95);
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

double ApacOffshoreConditionRater::rateDiscountForTerm(const ApacOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONDITION.DISCOUNTFORTERM", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreConditionRater::rateCommission(const ApacOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONDITION.COMMISSION", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreConditionRater::rateBrokerageByRoute(const ApacOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONDITION.BROKERAGEBYROUTE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
