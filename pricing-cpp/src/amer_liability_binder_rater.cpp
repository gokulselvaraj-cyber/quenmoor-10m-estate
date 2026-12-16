// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityBinderRater::AmerLiabilityBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability binder");
    }
}

double AmerLiabilityBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityBinderRater::baseRate(const AmerLiabilityBinderInput& in) const {
    const double rate = lookup("AMER_LIABILITY_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerLiabilityBinderRater::validate(const AmerLiabilityBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerLiabilityBinderRater::rateLoading(const AmerLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_BINDER.LOADING", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityBinderRater::rateLevyByClass(const AmerLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_BINDER.LEVYBYCLASS", 1.25);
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

double AmerLiabilityBinderRater::rateCommissionByClass(const AmerLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_BINDER.COMMISSIONBYCLASS", 1.25);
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

double AmerLiabilityBinderRater::rateLevyForPeril(const AmerLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_BINDER.LEVYFORPERIL", 0.95);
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

double AmerLiabilityBinderRater::rateSurchargeForTerm(const AmerLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_BINDER.SURCHARGEFORTERM", 0.95);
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

double AmerLiabilityBinderRater::rateDiscountByClass(const AmerLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_BINDER.DISCOUNTBYCLASS", 1.10);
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

double AmerLiabilityBinderRater::rateDiscountForPeril(const AmerLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_BINDER.DISCOUNTFORPERIL", 0.85);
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

double AmerLiabilityBinderRater::rateCommission(const AmerLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_BINDER.COMMISSION", 0.85);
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

double AmerLiabilityBinderRater::rateLoadingByRoute(const AmerLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_BINDER.LOADINGBYROUTE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
