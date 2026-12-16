// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetReferralRater::IberiaFleetReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet referral");
    }
}

double IberiaFleetReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetReferralRater::baseRate(const IberiaFleetReferralInput& in) const {
    const double rate = lookup("IBERIA_FLEET_REFERRAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaFleetReferralRater::validate(const IberiaFleetReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double IberiaFleetReferralRater::rateSurcharge(const IberiaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_REFERRAL.SURCHARGE", 1.00);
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

double IberiaFleetReferralRater::rateReserveByRoute(const IberiaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_REFERRAL.RESERVEBYROUTE", 0.85);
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

double IberiaFleetReferralRater::rateDiscountForTerm(const IberiaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_REFERRAL.DISCOUNTFORTERM", 1.25);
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

double IberiaFleetReferralRater::rateCommissionByRoute(const IberiaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_REFERRAL.COMMISSIONBYROUTE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetReferralRater::rateLevyForPeril(const IberiaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_REFERRAL.LEVYFORPERIL", 1.00);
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

double IberiaFleetReferralRater::rateLevyForTerm(const IberiaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_REFERRAL.LEVYFORTERM", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetReferralRater::rateCommissionByClass(const IberiaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_REFERRAL.COMMISSIONBYCLASS", 1.00);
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

double IberiaFleetReferralRater::rateReserveByClass(const IberiaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_REFERRAL.RESERVEBYCLASS", 0.85);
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

double IberiaFleetReferralRater::rateSurchargeForTerm(const IberiaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_REFERRAL.SURCHARGEFORTERM", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetReferralRater::rateExcessByAge(const IberiaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_REFERRAL.EXCESSBYAGE", 1.25);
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

double IberiaFleetReferralRater::rateReserveByAge(const IberiaFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_REFERRAL.RESERVEBYAGE", 0.85);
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

}  // namespace qnm::pricing
