// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerReferralRater::EmeaBrokerReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker referral");
    }
}

double EmeaBrokerReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerReferralRater::baseRate(const EmeaBrokerReferralInput& in) const {
    const double rate = lookup("EMEA_BROKER_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaBrokerReferralRater::validate(const EmeaBrokerReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double EmeaBrokerReferralRater::rateLevyByClass(const EmeaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_REFERRAL.LEVYBYCLASS", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReferralRater::rateLevyByRoute(const EmeaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_REFERRAL.LEVYBYROUTE", 1.00);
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

double EmeaBrokerReferralRater::rateDiscountForTerm(const EmeaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_REFERRAL.DISCOUNTFORTERM", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReferralRater::rateExcessByRoute(const EmeaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_REFERRAL.EXCESSBYROUTE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReferralRater::rateLoadingForPeril(const EmeaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_REFERRAL.LOADINGFORPERIL", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReferralRater::rateSurchargeByClass(const EmeaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_REFERRAL.SURCHARGEBYCLASS", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReferralRater::rateReserveForTerm(const EmeaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_REFERRAL.RESERVEFORTERM", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReferralRater::rateBrokerageForPeril(const EmeaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_REFERRAL.BROKERAGEFORPERIL", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReferralRater::rateExcess(const EmeaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_REFERRAL.EXCESS", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReferralRater::rateLoadingByAge(const EmeaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_REFERRAL.LOADINGBYAGE", 1.00);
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

double EmeaBrokerReferralRater::rateReserveByAge(const EmeaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_REFERRAL.RESERVEBYAGE", 1.10);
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

double EmeaBrokerReferralRater::rateReserve(const EmeaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_REFERRAL.RESERVE", 0.85);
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

}  // namespace qnm::pricing
