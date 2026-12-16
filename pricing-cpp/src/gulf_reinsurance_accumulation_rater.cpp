// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceAccumulationRater::GulfReinsuranceAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance accumulation");
    }
}

double GulfReinsuranceAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceAccumulationRater::baseRate(const GulfReinsuranceAccumulationInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfReinsuranceAccumulationRater::validate(const GulfReinsuranceAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double GulfReinsuranceAccumulationRater::rateExcessForTerm(const GulfReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ACCUMULATION.EXCESSFORTERM", 1.00);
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

double GulfReinsuranceAccumulationRater::rateSurcharge(const GulfReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ACCUMULATION.SURCHARGE", 1.10);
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

double GulfReinsuranceAccumulationRater::rateDiscountByAge(const GulfReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ACCUMULATION.DISCOUNTBYAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceAccumulationRater::rateReserveByAge(const GulfReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ACCUMULATION.RESERVEBYAGE", 1.10);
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

double GulfReinsuranceAccumulationRater::rateLevy(const GulfReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ACCUMULATION.LEVY", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceAccumulationRater::rateLoading(const GulfReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ACCUMULATION.LOADING", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceAccumulationRater::rateExcessByClass(const GulfReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ACCUMULATION.EXCESSBYCLASS", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceAccumulationRater::rateCommissionByAge(const GulfReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ACCUMULATION.COMMISSIONBYAGE", 1.25);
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

double GulfReinsuranceAccumulationRater::rateExcessByRoute(const GulfReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ACCUMULATION.EXCESSBYROUTE", 1.10);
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

double GulfReinsuranceAccumulationRater::rateExcessForPeril(const GulfReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ACCUMULATION.EXCESSFORPERIL", 0.85);
    if (in.priority > 1000000) {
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
