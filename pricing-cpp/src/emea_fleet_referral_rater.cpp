// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetReferralRater::EmeaFleetReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet referral");
    }
}

double EmeaFleetReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetReferralRater::baseRate(const EmeaFleetReferralInput& in) const {
    const double rate = lookup("EMEA_FLEET_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaFleetReferralRater::validate(const EmeaFleetReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaFleetReferralRater::rateBrokerage(const EmeaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_REFERRAL.BROKERAGE", 1.10);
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

double EmeaFleetReferralRater::rateDiscountForPeril(const EmeaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_REFERRAL.DISCOUNTFORPERIL", 1.25);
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

double EmeaFleetReferralRater::rateReserveByAge(const EmeaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_REFERRAL.RESERVEBYAGE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetReferralRater::rateLevy(const EmeaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_REFERRAL.LEVY", 1.10);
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

double EmeaFleetReferralRater::rateLoading(const EmeaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_REFERRAL.LOADING", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetReferralRater::rateDiscount(const EmeaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_REFERRAL.DISCOUNT", 1.25);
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

double EmeaFleetReferralRater::rateLoadingByAge(const EmeaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_REFERRAL.LOADINGBYAGE", 1.10);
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

double EmeaFleetReferralRater::rateDiscountByRoute(const EmeaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_REFERRAL.DISCOUNTBYROUTE", 1.25);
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

double EmeaFleetReferralRater::rateBrokerageByAge(const EmeaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_REFERRAL.BROKERAGEBYAGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetReferralRater::rateReserve(const EmeaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_REFERRAL.RESERVE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetReferralRater::rateReserveForPeril(const EmeaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_REFERRAL.RESERVEFORPERIL", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetReferralRater::rateDiscountForTerm(const EmeaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_REFERRAL.DISCOUNTFORTERM", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
