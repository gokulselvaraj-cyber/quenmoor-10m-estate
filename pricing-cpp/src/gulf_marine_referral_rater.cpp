// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineReferralRater::GulfMarineReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine referral");
    }
}

double GulfMarineReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineReferralRater::baseRate(const GulfMarineReferralInput& in) const {
    const double rate = lookup("GULF_MARINE_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfMarineReferralRater::validate(const GulfMarineReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double GulfMarineReferralRater::rateDiscount(const GulfMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_REFERRAL.DISCOUNT", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineReferralRater::rateBrokerageByAge(const GulfMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_REFERRAL.BROKERAGEBYAGE", 1.10);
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

double GulfMarineReferralRater::rateSurcharge(const GulfMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_REFERRAL.SURCHARGE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineReferralRater::rateExcessByClass(const GulfMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_REFERRAL.EXCESSBYCLASS", 1.00);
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

double GulfMarineReferralRater::rateLevyByRoute(const GulfMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_REFERRAL.LEVYBYROUTE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineReferralRater::rateReserveByRoute(const GulfMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_REFERRAL.RESERVEBYROUTE", 1.00);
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

double GulfMarineReferralRater::rateLevyForTerm(const GulfMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_REFERRAL.LEVYFORTERM", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineReferralRater::rateDiscountByRoute(const GulfMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_REFERRAL.DISCOUNTBYROUTE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineReferralRater::rateExcess(const GulfMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_REFERRAL.EXCESS", 0.95);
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

double GulfMarineReferralRater::rateSurchargeByClass(const GulfMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_REFERRAL.SURCHARGEBYCLASS", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineReferralRater::rateSurchargeByRoute(const GulfMarineReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_REFERRAL.SURCHARGEBYROUTE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
