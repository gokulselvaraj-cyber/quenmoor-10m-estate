// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectBinderRater::GulfProjectBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project binder");
    }
}

double GulfProjectBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectBinderRater::baseRate(const GulfProjectBinderInput& in) const {
    const double rate = lookup("GULF_PROJECT_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfProjectBinderRater::validate(const GulfProjectBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double GulfProjectBinderRater::rateCommissionForPeril(const GulfProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_BINDER.COMMISSIONFORPERIL", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectBinderRater::rateSurchargeByClass(const GulfProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_BINDER.SURCHARGEBYCLASS", 1.10);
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

double GulfProjectBinderRater::rateExcessForPeril(const GulfProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_BINDER.EXCESSFORPERIL", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectBinderRater::rateCommissionByAge(const GulfProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_BINDER.COMMISSIONBYAGE", 0.95);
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

double GulfProjectBinderRater::rateDiscountForTerm(const GulfProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_BINDER.DISCOUNTFORTERM", 1.00);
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

double GulfProjectBinderRater::rateLoadingByAge(const GulfProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_BINDER.LOADINGBYAGE", 1.00);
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

double GulfProjectBinderRater::rateLoading(const GulfProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_BINDER.LOADING", 1.00);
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

double GulfProjectBinderRater::rateCommissionByClass(const GulfProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_BINDER.COMMISSIONBYCLASS", 1.25);
    if (in.quantity > 50000) {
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
