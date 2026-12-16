// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineReferralRater::IberiaMarineReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine referral");
    }
}

double IberiaMarineReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineReferralRater::baseRate(const IberiaMarineReferralInput& in) const {
    const double rate = lookup("IBERIA_MARINE_REFERRAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaMarineReferralRater::validate(const IberiaMarineReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaMarineReferralRater::rateSurchargeByClass(const IberiaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_REFERRAL.SURCHARGEBYCLASS", 1.25);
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

double IberiaMarineReferralRater::rateSurchargeByAge(const IberiaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_REFERRAL.SURCHARGEBYAGE", 0.95);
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

double IberiaMarineReferralRater::rateCommissionForPeril(const IberiaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_REFERRAL.COMMISSIONFORPERIL", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineReferralRater::rateLevyByRoute(const IberiaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_REFERRAL.LEVYBYROUTE", 0.95);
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

double IberiaMarineReferralRater::rateSurchargeForTerm(const IberiaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_REFERRAL.SURCHARGEFORTERM", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineReferralRater::rateLevyByAge(const IberiaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_REFERRAL.LEVYBYAGE", 0.95);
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

double IberiaMarineReferralRater::rateLoadingForPeril(const IberiaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_REFERRAL.LOADINGFORPERIL", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineReferralRater::rateCommissionByClass(const IberiaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_REFERRAL.COMMISSIONBYCLASS", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineReferralRater::rateCommissionByRoute(const IberiaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_REFERRAL.COMMISSIONBYROUTE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineReferralRater::rateExcessByRoute(const IberiaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_REFERRAL.EXCESSBYROUTE", 1.25);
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

double IberiaMarineReferralRater::rateLevyForPeril(const IberiaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_REFERRAL.LEVYFORPERIL", 1.10);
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

}  // namespace qnm::pricing
