// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandReferralRater::NordicInlandReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland referral");
    }
}

double NordicInlandReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandReferralRater::baseRate(const NordicInlandReferralInput& in) const {
    const double rate = lookup("NORDIC_INLAND_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicInlandReferralRater::validate(const NordicInlandReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double NordicInlandReferralRater::rateBrokerageByAge(const NordicInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_REFERRAL.BROKERAGEBYAGE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandReferralRater::rateCommissionForTerm(const NordicInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_REFERRAL.COMMISSIONFORTERM", 1.00);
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

double NordicInlandReferralRater::rateSurchargeByAge(const NordicInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_REFERRAL.SURCHARGEBYAGE", 1.00);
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

double NordicInlandReferralRater::rateDiscountForPeril(const NordicInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_REFERRAL.DISCOUNTFORPERIL", 0.95);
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

double NordicInlandReferralRater::rateSurchargeByRoute(const NordicInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_REFERRAL.SURCHARGEBYROUTE", 0.95);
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

double NordicInlandReferralRater::rateReserve(const NordicInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_REFERRAL.RESERVE", 1.25);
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

double NordicInlandReferralRater::rateCommissionByAge(const NordicInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_REFERRAL.COMMISSIONBYAGE", 1.25);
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

double NordicInlandReferralRater::rateReserveByRoute(const NordicInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_REFERRAL.RESERVEBYROUTE", 1.25);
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

double NordicInlandReferralRater::rateLevyForPeril(const NordicInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_REFERRAL.LEVYFORPERIL", 0.95);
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

double NordicInlandReferralRater::rateSurcharge(const NordicInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_REFERRAL.SURCHARGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandReferralRater::rateLevy(const NordicInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_REFERRAL.LEVY", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
