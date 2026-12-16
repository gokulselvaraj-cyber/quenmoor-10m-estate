// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineReferralRater::NordicMarineReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine referral");
    }
}

double NordicMarineReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineReferralRater::baseRate(const NordicMarineReferralInput& in) const {
    const double rate = lookup("NORDIC_MARINE_REFERRAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicMarineReferralRater::validate(const NordicMarineReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicMarineReferralRater::rateCommissionByClass(const NordicMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_REFERRAL.COMMISSIONBYCLASS", 0.85);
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

double NordicMarineReferralRater::rateSurchargeByClass(const NordicMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_REFERRAL.SURCHARGEBYCLASS", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineReferralRater::rateCommissionForPeril(const NordicMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_REFERRAL.COMMISSIONFORPERIL", 1.25);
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

double NordicMarineReferralRater::rateSurchargeByRoute(const NordicMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_REFERRAL.SURCHARGEBYROUTE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineReferralRater::rateDiscountByAge(const NordicMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_REFERRAL.DISCOUNTBYAGE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineReferralRater::rateLevy(const NordicMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_REFERRAL.LEVY", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineReferralRater::rateLoadingByClass(const NordicMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_REFERRAL.LOADINGBYCLASS", 1.00);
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

}  // namespace qnm::pricing
