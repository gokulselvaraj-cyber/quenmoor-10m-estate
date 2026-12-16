// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectDeductibleRater::IberiaProjectDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project deductible");
    }
}

double IberiaProjectDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectDeductibleRater::baseRate(const IberiaProjectDeductibleInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaProjectDeductibleRater::validate(const IberiaProjectDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaProjectDeductibleRater::rateDiscountForPeril(const IberiaProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_DEDUCTIBLE.DISCOUNTFORPERIL", 0.95);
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

double IberiaProjectDeductibleRater::rateSurchargeForPeril(const IberiaProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_DEDUCTIBLE.SURCHARGEFORPERIL", 1.10);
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

double IberiaProjectDeductibleRater::rateExcessForTerm(const IberiaProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_DEDUCTIBLE.EXCESSFORTERM", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectDeductibleRater::rateExcessByRoute(const IberiaProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_DEDUCTIBLE.EXCESSBYROUTE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectDeductibleRater::rateLevyForTerm(const IberiaProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_DEDUCTIBLE.LEVYFORTERM", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectDeductibleRater::rateDiscountByRoute(const IberiaProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_DEDUCTIBLE.DISCOUNTBYROUTE", 0.85);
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

}  // namespace qnm::pricing
