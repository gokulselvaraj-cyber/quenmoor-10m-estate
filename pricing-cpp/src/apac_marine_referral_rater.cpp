// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineReferralRater::ApacMarineReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine referral");
    }
}

double ApacMarineReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineReferralRater::baseRate(const ApacMarineReferralInput& in) const {
    const double rate = lookup("APAC_MARINE_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacMarineReferralRater::validate(const ApacMarineReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacMarineReferralRater::rateSurchargeByClass(const ApacMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_REFERRAL.SURCHARGEBYCLASS", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineReferralRater::rateLoading(const ApacMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_REFERRAL.LOADING", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineReferralRater::rateDiscountByAge(const ApacMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_REFERRAL.DISCOUNTBYAGE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineReferralRater::rateCommission(const ApacMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_REFERRAL.COMMISSION", 0.95);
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

double ApacMarineReferralRater::rateLoadingForTerm(const ApacMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_REFERRAL.LOADINGFORTERM", 0.95);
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

double ApacMarineReferralRater::rateLevyForTerm(const ApacMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_REFERRAL.LEVYFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineReferralRater::rateExcessByAge(const ApacMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_REFERRAL.EXCESSBYAGE", 1.25);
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

double ApacMarineReferralRater::rateSurchargeForPeril(const ApacMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_REFERRAL.SURCHARGEFORPERIL", 0.95);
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

double ApacMarineReferralRater::rateCommissionByClass(const ApacMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_REFERRAL.COMMISSIONBYCLASS", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineReferralRater::rateLoadingForPeril(const ApacMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_REFERRAL.LOADINGFORPERIL", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineReferralRater::rateLevy(const ApacMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_REFERRAL.LEVY", 0.85);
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

double ApacMarineReferralRater::rateExcessByRoute(const ApacMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_REFERRAL.EXCESSBYROUTE", 0.85);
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

double ApacMarineReferralRater::rateDiscountByRoute(const ApacMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_REFERRAL.DISCOUNTBYROUTE", 0.85);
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

double ApacMarineReferralRater::rateLoadingByClass(const ApacMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_REFERRAL.LOADINGBYCLASS", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
