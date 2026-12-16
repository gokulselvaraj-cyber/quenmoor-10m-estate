// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineReferralRater::AmerMarineReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine referral");
    }
}

double AmerMarineReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineReferralRater::baseRate(const AmerMarineReferralInput& in) const {
    const double rate = lookup("AMER_MARINE_REFERRAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerMarineReferralRater::validate(const AmerMarineReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerMarineReferralRater::rateBrokerageForTerm(const AmerMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_REFERRAL.BROKERAGEFORTERM", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineReferralRater::rateLoadingByClass(const AmerMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_REFERRAL.LOADINGBYCLASS", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineReferralRater::rateBrokerageForPeril(const AmerMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_REFERRAL.BROKERAGEFORPERIL", 1.00);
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

double AmerMarineReferralRater::rateExcessForPeril(const AmerMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_REFERRAL.EXCESSFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineReferralRater::rateDiscountForTerm(const AmerMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_REFERRAL.DISCOUNTFORTERM", 1.00);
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

double AmerMarineReferralRater::rateDiscountByAge(const AmerMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_REFERRAL.DISCOUNTBYAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineReferralRater::rateLevyForPeril(const AmerMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_REFERRAL.LEVYFORPERIL", 1.00);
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

double AmerMarineReferralRater::rateReserveByAge(const AmerMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_REFERRAL.RESERVEBYAGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineReferralRater::rateBrokerage(const AmerMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_REFERRAL.BROKERAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineReferralRater::rateSurchargeForPeril(const AmerMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_REFERRAL.SURCHARGEFORPERIL", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineReferralRater::rateLoadingByRoute(const AmerMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_REFERRAL.LOADINGBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineReferralRater::rateReserve(const AmerMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_REFERRAL.RESERVE", 0.95);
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

double AmerMarineReferralRater::rateBrokerageByAge(const AmerMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_REFERRAL.BROKERAGEBYAGE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineReferralRater::rateSurchargeByRoute(const AmerMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_REFERRAL.SURCHARGEBYROUTE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
