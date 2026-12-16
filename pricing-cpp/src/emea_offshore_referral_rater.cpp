// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreReferralRater::EmeaOffshoreReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore referral");
    }
}

double EmeaOffshoreReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreReferralRater::baseRate(const EmeaOffshoreReferralInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_REFERRAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaOffshoreReferralRater::validate(const EmeaOffshoreReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaOffshoreReferralRater::rateDiscountByRoute(const EmeaOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_REFERRAL.DISCOUNTBYROUTE", 1.10);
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

double EmeaOffshoreReferralRater::rateDiscount(const EmeaOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_REFERRAL.DISCOUNT", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreReferralRater::rateReserveByClass(const EmeaOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_REFERRAL.RESERVEBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreReferralRater::rateLevyForPeril(const EmeaOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_REFERRAL.LEVYFORPERIL", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreReferralRater::rateSurchargeForPeril(const EmeaOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_REFERRAL.SURCHARGEFORPERIL", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreReferralRater::rateReserveForPeril(const EmeaOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_REFERRAL.RESERVEFORPERIL", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreReferralRater::rateExcess(const EmeaOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_REFERRAL.EXCESS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreReferralRater::rateLevyByClass(const EmeaOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_REFERRAL.LEVYBYCLASS", 1.25);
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

double EmeaOffshoreReferralRater::rateDiscountForPeril(const EmeaOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_REFERRAL.DISCOUNTFORPERIL", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreReferralRater::rateLoadingForPeril(const EmeaOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_REFERRAL.LOADINGFORPERIL", 1.10);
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

}  // namespace qnm::pricing
