// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectReferralRater::AmerProjectReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project referral");
    }
}

double AmerProjectReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectReferralRater::baseRate(const AmerProjectReferralInput& in) const {
    const double rate = lookup("AMER_PROJECT_REFERRAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerProjectReferralRater::validate(const AmerProjectReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double AmerProjectReferralRater::rateSurchargeByAge(const AmerProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_REFERRAL.SURCHARGEBYAGE", 1.25);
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

double AmerProjectReferralRater::rateLoadingForPeril(const AmerProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_REFERRAL.LOADINGFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectReferralRater::rateCommission(const AmerProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_REFERRAL.COMMISSION", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectReferralRater::rateSurchargeForPeril(const AmerProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_REFERRAL.SURCHARGEFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectReferralRater::rateCommissionByRoute(const AmerProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_REFERRAL.COMMISSIONBYROUTE", 1.25);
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

double AmerProjectReferralRater::rateExcess(const AmerProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_REFERRAL.EXCESS", 1.10);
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

double AmerProjectReferralRater::rateReserveForTerm(const AmerProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_REFERRAL.RESERVEFORTERM", 0.95);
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

double AmerProjectReferralRater::rateExcessByClass(const AmerProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_REFERRAL.EXCESSBYCLASS", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectReferralRater::rateLoadingByRoute(const AmerProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_REFERRAL.LOADINGBYROUTE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
