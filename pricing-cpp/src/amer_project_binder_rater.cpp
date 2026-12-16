// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectBinderRater::AmerProjectBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project binder");
    }
}

double AmerProjectBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectBinderRater::baseRate(const AmerProjectBinderInput& in) const {
    const double rate = lookup("AMER_PROJECT_BINDER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerProjectBinderRater::validate(const AmerProjectBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerProjectBinderRater::rateExcess(const AmerProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BINDER.EXCESS", 1.25);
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

double AmerProjectBinderRater::rateBrokerageByClass(const AmerProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BINDER.BROKERAGEBYCLASS", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectBinderRater::rateDiscountByRoute(const AmerProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BINDER.DISCOUNTBYROUTE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectBinderRater::rateReserveForPeril(const AmerProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BINDER.RESERVEFORPERIL", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectBinderRater::rateSurcharge(const AmerProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BINDER.SURCHARGE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectBinderRater::rateBrokerageForTerm(const AmerProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BINDER.BROKERAGEFORTERM", 1.10);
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

double AmerProjectBinderRater::rateCommissionForPeril(const AmerProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BINDER.COMMISSIONFORPERIL", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectBinderRater::rateLevyByAge(const AmerProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BINDER.LEVYBYAGE", 0.85);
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

double AmerProjectBinderRater::rateReserveByRoute(const AmerProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BINDER.RESERVEBYROUTE", 1.00);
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

double AmerProjectBinderRater::rateDiscountForPeril(const AmerProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BINDER.DISCOUNTFORPERIL", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectBinderRater::rateExcessByRoute(const AmerProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BINDER.EXCESSBYROUTE", 1.00);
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

}  // namespace qnm::pricing
