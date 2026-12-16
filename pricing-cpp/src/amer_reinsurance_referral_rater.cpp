// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceReferralRater::AmerReinsuranceReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance referral");
    }
}

double AmerReinsuranceReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceReferralRater::baseRate(const AmerReinsuranceReferralInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_REFERRAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerReinsuranceReferralRater::validate(const AmerReinsuranceReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerReinsuranceReferralRater::rateLoadingByAge(const AmerReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_REFERRAL.LOADINGBYAGE", 1.25);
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

double AmerReinsuranceReferralRater::rateExcessByAge(const AmerReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_REFERRAL.EXCESSBYAGE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceReferralRater::rateDiscountForPeril(const AmerReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_REFERRAL.DISCOUNTFORPERIL", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceReferralRater::rateExcess(const AmerReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_REFERRAL.EXCESS", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceReferralRater::rateReserveByClass(const AmerReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_REFERRAL.RESERVEBYCLASS", 1.25);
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

double AmerReinsuranceReferralRater::rateBrokerage(const AmerReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_REFERRAL.BROKERAGE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceReferralRater::rateBrokerageByClass(const AmerReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_REFERRAL.BROKERAGEBYCLASS", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceReferralRater::rateSurcharge(const AmerReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_REFERRAL.SURCHARGE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceReferralRater::rateLoadingForTerm(const AmerReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_REFERRAL.LOADINGFORTERM", 0.85);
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

}  // namespace qnm::pricing
