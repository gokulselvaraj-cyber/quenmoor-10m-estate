// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceReferralRater::EmeaReinsuranceReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance referral");
    }
}

double EmeaReinsuranceReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceReferralRater::baseRate(const EmeaReinsuranceReferralInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_REFERRAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceReferralRater::validate(const EmeaReinsuranceReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaReinsuranceReferralRater::rateDiscountByRoute(const EmeaReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_REFERRAL.DISCOUNTBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceReferralRater::rateLevyByRoute(const EmeaReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_REFERRAL.LEVYBYROUTE", 1.25);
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

double EmeaReinsuranceReferralRater::rateReserveByClass(const EmeaReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_REFERRAL.RESERVEBYCLASS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceReferralRater::rateCommissionForPeril(const EmeaReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_REFERRAL.COMMISSIONFORPERIL", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceReferralRater::rateExcessForPeril(const EmeaReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_REFERRAL.EXCESSFORPERIL", 1.10);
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

double EmeaReinsuranceReferralRater::rateLevyByAge(const EmeaReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_REFERRAL.LEVYBYAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceReferralRater::rateDiscountByClass(const EmeaReinsuranceReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_REFERRAL.DISCOUNTBYCLASS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
