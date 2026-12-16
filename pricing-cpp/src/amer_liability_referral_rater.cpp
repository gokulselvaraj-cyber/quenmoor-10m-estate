// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityReferralRater::AmerLiabilityReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability referral");
    }
}

double AmerLiabilityReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityReferralRater::baseRate(const AmerLiabilityReferralInput& in) const {
    const double rate = lookup("AMER_LIABILITY_REFERRAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerLiabilityReferralRater::validate(const AmerLiabilityReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerLiabilityReferralRater::rateCommission(const AmerLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_REFERRAL.COMMISSION", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityReferralRater::rateCommissionForPeril(const AmerLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_REFERRAL.COMMISSIONFORPERIL", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityReferralRater::rateSurcharge(const AmerLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_REFERRAL.SURCHARGE", 0.85);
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

double AmerLiabilityReferralRater::rateExcessForTerm(const AmerLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_REFERRAL.EXCESSFORTERM", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityReferralRater::rateLoadingForTerm(const AmerLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_REFERRAL.LOADINGFORTERM", 1.10);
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

}  // namespace qnm::pricing
