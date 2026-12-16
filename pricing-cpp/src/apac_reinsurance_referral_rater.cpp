// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceReferralRater::ApacReinsuranceReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance referral");
    }
}

double ApacReinsuranceReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceReferralRater::baseRate(const ApacReinsuranceReferralInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacReinsuranceReferralRater::validate(const ApacReinsuranceReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacReinsuranceReferralRater::rateDiscountForTerm(const ApacReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_REFERRAL.DISCOUNTFORTERM", 1.25);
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

double ApacReinsuranceReferralRater::rateBrokerageByAge(const ApacReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_REFERRAL.BROKERAGEBYAGE", 1.25);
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

double ApacReinsuranceReferralRater::rateExcess(const ApacReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_REFERRAL.EXCESS", 1.25);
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

double ApacReinsuranceReferralRater::rateLevyForTerm(const ApacReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_REFERRAL.LEVYFORTERM", 1.25);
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

double ApacReinsuranceReferralRater::rateLevyByRoute(const ApacReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_REFERRAL.LEVYBYROUTE", 0.95);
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

double ApacReinsuranceReferralRater::rateDiscountByRoute(const ApacReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_REFERRAL.DISCOUNTBYROUTE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceReferralRater::rateLoadingForTerm(const ApacReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_REFERRAL.LOADINGFORTERM", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceReferralRater::rateSurchargeByClass(const ApacReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_REFERRAL.SURCHARGEBYCLASS", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceReferralRater::rateDiscountByAge(const ApacReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_REFERRAL.DISCOUNTBYAGE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
