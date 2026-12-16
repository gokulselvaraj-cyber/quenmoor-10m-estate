// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineReferralRater::EmeaMarineReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine referral");
    }
}

double EmeaMarineReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineReferralRater::baseRate(const EmeaMarineReferralInput& in) const {
    const double rate = lookup("EMEA_MARINE_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaMarineReferralRater::validate(const EmeaMarineReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double EmeaMarineReferralRater::rateBrokerageByClass(const EmeaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_REFERRAL.BROKERAGEBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineReferralRater::rateLevy(const EmeaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_REFERRAL.LEVY", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineReferralRater::rateSurchargeForTerm(const EmeaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_REFERRAL.SURCHARGEFORTERM", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineReferralRater::rateDiscountForTerm(const EmeaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_REFERRAL.DISCOUNTFORTERM", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineReferralRater::rateCommissionByRoute(const EmeaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_REFERRAL.COMMISSIONBYROUTE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineReferralRater::rateDiscountByClass(const EmeaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_REFERRAL.DISCOUNTBYCLASS", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineReferralRater::rateSurchargeForPeril(const EmeaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_REFERRAL.SURCHARGEFORPERIL", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineReferralRater::rateLoadingByRoute(const EmeaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_REFERRAL.LOADINGBYROUTE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineReferralRater::rateReserveForPeril(const EmeaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_REFERRAL.RESERVEFORPERIL", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineReferralRater::rateDiscountByRoute(const EmeaMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_REFERRAL.DISCOUNTBYROUTE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
