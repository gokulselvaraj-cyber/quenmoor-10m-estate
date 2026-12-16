// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceConditionRater::ApacReinsuranceConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance condition");
    }
}

double ApacReinsuranceConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceConditionRater::baseRate(const ApacReinsuranceConditionInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_CONDITION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacReinsuranceConditionRater::validate(const ApacReinsuranceConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacReinsuranceConditionRater::rateDiscount(const ApacReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONDITION.DISCOUNT", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceConditionRater::rateLoadingForPeril(const ApacReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONDITION.LOADINGFORPERIL", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceConditionRater::rateLoadingForTerm(const ApacReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONDITION.LOADINGFORTERM", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceConditionRater::rateReserveForTerm(const ApacReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONDITION.RESERVEFORTERM", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceConditionRater::rateReserveByAge(const ApacReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONDITION.RESERVEBYAGE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceConditionRater::rateCommissionByAge(const ApacReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONDITION.COMMISSIONBYAGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceConditionRater::rateDiscountByClass(const ApacReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONDITION.DISCOUNTBYCLASS", 0.95);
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

double ApacReinsuranceConditionRater::rateLevy(const ApacReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONDITION.LEVY", 0.95);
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

double ApacReinsuranceConditionRater::rateCommissionForPeril(const ApacReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONDITION.COMMISSIONFORPERIL", 1.00);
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

double ApacReinsuranceConditionRater::rateSurcharge(const ApacReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONDITION.SURCHARGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceConditionRater::rateCommissionByClass(const ApacReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONDITION.COMMISSIONBYCLASS", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceConditionRater::rateBrokerageByClass(const ApacReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONDITION.BROKERAGEBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceConditionRater::rateCommissionForTerm(const ApacReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONDITION.COMMISSIONFORTERM", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
