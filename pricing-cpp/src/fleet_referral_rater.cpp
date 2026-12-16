// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetReferralRater::FleetReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet referral");
    }
}

double FleetReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetReferralRater::baseRate(const FleetReferralInput& in) const {
    const double rate = lookup("FLEET_REFERRAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> FleetReferralRater::validate(const FleetReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double FleetReferralRater::rateCommissionForPeril(const FleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_REFERRAL.COMMISSIONFORPERIL", 1.10);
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

double FleetReferralRater::rateDiscountForTerm(const FleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_REFERRAL.DISCOUNTFORTERM", 1.10);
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

double FleetReferralRater::rateExcessForPeril(const FleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_REFERRAL.EXCESSFORPERIL", 1.00);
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

double FleetReferralRater::rateBrokerageForPeril(const FleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_REFERRAL.BROKERAGEFORPERIL", 1.00);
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

double FleetReferralRater::rateReserveByAge(const FleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_REFERRAL.RESERVEBYAGE", 1.25);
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

double FleetReferralRater::rateExcessForTerm(const FleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_REFERRAL.EXCESSFORTERM", 1.25);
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

double FleetReferralRater::rateBrokerageForTerm(const FleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_REFERRAL.BROKERAGEFORTERM", 0.85);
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

double FleetReferralRater::rateDiscountByAge(const FleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_REFERRAL.DISCOUNTBYAGE", 1.25);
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

double FleetReferralRater::rateReserveByClass(const FleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_REFERRAL.RESERVEBYCLASS", 1.25);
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

double FleetReferralRater::rateLevyForPeril(const FleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_REFERRAL.LEVYFORPERIL", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
