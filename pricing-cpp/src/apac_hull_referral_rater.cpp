// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullReferralRater::ApacHullReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull referral");
    }
}

double ApacHullReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullReferralRater::baseRate(const ApacHullReferralInput& in) const {
    const double rate = lookup("APAC_HULL_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacHullReferralRater::validate(const ApacHullReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacHullReferralRater::rateSurchargeForPeril(const ApacHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_REFERRAL.SURCHARGEFORPERIL", 1.10);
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

double ApacHullReferralRater::rateLoadingForTerm(const ApacHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_REFERRAL.LOADINGFORTERM", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullReferralRater::rateBrokerageForTerm(const ApacHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_REFERRAL.BROKERAGEFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullReferralRater::rateDiscountByRoute(const ApacHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_REFERRAL.DISCOUNTBYROUTE", 0.85);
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

double ApacHullReferralRater::rateLoadingByClass(const ApacHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_REFERRAL.LOADINGBYCLASS", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullReferralRater::rateCommission(const ApacHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_REFERRAL.COMMISSION", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullReferralRater::rateCommissionForTerm(const ApacHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_REFERRAL.COMMISSIONFORTERM", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullReferralRater::rateBrokerage(const ApacHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_REFERRAL.BROKERAGE", 0.95);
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

double ApacHullReferralRater::rateExcessByAge(const ApacHullReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_REFERRAL.EXCESSBYAGE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
