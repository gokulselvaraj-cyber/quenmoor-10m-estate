// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceDeductibleRater::ApacReinsuranceDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance deductible");
    }
}

double ApacReinsuranceDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceDeductibleRater::baseRate(const ApacReinsuranceDeductibleInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_DEDUCTIBLE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacReinsuranceDeductibleRater::validate(const ApacReinsuranceDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacReinsuranceDeductibleRater::rateLoadingByAge(const ApacReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DEDUCTIBLE.LOADINGBYAGE", 0.95);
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

double ApacReinsuranceDeductibleRater::rateBrokerageForTerm(const ApacReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DEDUCTIBLE.BROKERAGEFORTERM", 0.95);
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

double ApacReinsuranceDeductibleRater::rateCommissionByRoute(const ApacReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DEDUCTIBLE.COMMISSIONBYROUTE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceDeductibleRater::rateBrokerageByAge(const ApacReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DEDUCTIBLE.BROKERAGEBYAGE", 0.85);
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

double ApacReinsuranceDeductibleRater::rateDiscountForPeril(const ApacReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DEDUCTIBLE.DISCOUNTFORPERIL", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
