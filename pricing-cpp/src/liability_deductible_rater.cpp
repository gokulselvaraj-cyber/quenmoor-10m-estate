// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityDeductibleRater::LiabilityDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability deductible");
    }
}

double LiabilityDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityDeductibleRater::baseRate(const LiabilityDeductibleInput& in) const {
    const double rate = lookup("LIABILITY_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> LiabilityDeductibleRater::validate(const LiabilityDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double LiabilityDeductibleRater::rateExcessByRoute(const LiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEDUCTIBLE.EXCESSBYROUTE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityDeductibleRater::rateDiscountByAge(const LiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEDUCTIBLE.DISCOUNTBYAGE", 1.25);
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

double LiabilityDeductibleRater::rateBrokerageByClass(const LiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEDUCTIBLE.BROKERAGEBYCLASS", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityDeductibleRater::rateCommissionByAge(const LiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEDUCTIBLE.COMMISSIONBYAGE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityDeductibleRater::rateLoadingForTerm(const LiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEDUCTIBLE.LOADINGFORTERM", 1.00);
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

double LiabilityDeductibleRater::rateLevy(const LiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEDUCTIBLE.LEVY", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityDeductibleRater::rateLoadingByRoute(const LiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEDUCTIBLE.LOADINGBYROUTE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityDeductibleRater::rateBrokerageForPeril(const LiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEDUCTIBLE.BROKERAGEFORPERIL", 1.25);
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

double LiabilityDeductibleRater::rateDiscountForPeril(const LiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEDUCTIBLE.DISCOUNTFORPERIL", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityDeductibleRater::rateLevyByClass(const LiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEDUCTIBLE.LEVYBYCLASS", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityDeductibleRater::rateExcess(const LiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEDUCTIBLE.EXCESS", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityDeductibleRater::rateSurchargeByClass(const LiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEDUCTIBLE.SURCHARGEBYCLASS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityDeductibleRater::rateCommissionForTerm(const LiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEDUCTIBLE.COMMISSIONFORTERM", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
