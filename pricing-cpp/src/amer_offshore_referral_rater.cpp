// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreReferralRater::AmerOffshoreReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore referral");
    }
}

double AmerOffshoreReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreReferralRater::baseRate(const AmerOffshoreReferralInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_REFERRAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerOffshoreReferralRater::validate(const AmerOffshoreReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerOffshoreReferralRater::rateCommissionForTerm(const AmerOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_REFERRAL.COMMISSIONFORTERM", 1.00);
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

double AmerOffshoreReferralRater::rateLoadingForTerm(const AmerOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_REFERRAL.LOADINGFORTERM", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreReferralRater::rateSurchargeByClass(const AmerOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_REFERRAL.SURCHARGEBYCLASS", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreReferralRater::rateCommission(const AmerOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_REFERRAL.COMMISSION", 0.95);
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

double AmerOffshoreReferralRater::rateExcessByClass(const AmerOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_REFERRAL.EXCESSBYCLASS", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreReferralRater::rateLevyForTerm(const AmerOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_REFERRAL.LEVYFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreReferralRater::rateReserveByAge(const AmerOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_REFERRAL.RESERVEBYAGE", 1.25);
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

double AmerOffshoreReferralRater::rateDiscountForPeril(const AmerOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_REFERRAL.DISCOUNTFORPERIL", 0.95);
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

double AmerOffshoreReferralRater::rateSurchargeByAge(const AmerOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_REFERRAL.SURCHARGEBYAGE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreReferralRater::rateLoadingByRoute(const AmerOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_REFERRAL.LOADINGBYROUTE", 1.10);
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

double AmerOffshoreReferralRater::rateBrokerage(const AmerOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_REFERRAL.BROKERAGE", 1.25);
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

double AmerOffshoreReferralRater::rateBrokerageByClass(const AmerOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_REFERRAL.BROKERAGEBYCLASS", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
