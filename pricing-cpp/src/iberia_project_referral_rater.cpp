// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectReferralRater::IberiaProjectReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project referral");
    }
}

double IberiaProjectReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectReferralRater::baseRate(const IberiaProjectReferralInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_REFERRAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaProjectReferralRater::validate(const IberiaProjectReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double IberiaProjectReferralRater::rateDiscountForTerm(const IberiaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_REFERRAL.DISCOUNTFORTERM", 1.00);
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

double IberiaProjectReferralRater::rateLevyForTerm(const IberiaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_REFERRAL.LEVYFORTERM", 1.10);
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

double IberiaProjectReferralRater::rateDiscount(const IberiaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_REFERRAL.DISCOUNT", 1.00);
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

double IberiaProjectReferralRater::rateLoadingForPeril(const IberiaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_REFERRAL.LOADINGFORPERIL", 1.25);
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

double IberiaProjectReferralRater::rateExcessByAge(const IberiaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_REFERRAL.EXCESSBYAGE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectReferralRater::rateCommissionForPeril(const IberiaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_REFERRAL.COMMISSIONFORPERIL", 1.00);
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

double IberiaProjectReferralRater::rateSurchargeByClass(const IberiaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_REFERRAL.SURCHARGEBYCLASS", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectReferralRater::rateExcessForPeril(const IberiaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_REFERRAL.EXCESSFORPERIL", 0.95);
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

double IberiaProjectReferralRater::rateCommissionByAge(const IberiaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_REFERRAL.COMMISSIONBYAGE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectReferralRater::rateBrokerageByRoute(const IberiaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_REFERRAL.BROKERAGEBYROUTE", 0.85);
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
