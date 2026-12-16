// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitReferralRater::TransitReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit referral");
    }
}

double TransitReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitReferralRater::baseRate(const TransitReferralInput& in) const {
    const double rate = lookup("TRANSIT_REFERRAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> TransitReferralRater::validate(const TransitReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double TransitReferralRater::rateCommissionByAge(const TransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_REFERRAL.COMMISSIONBYAGE", 0.85);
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

double TransitReferralRater::rateReserveForTerm(const TransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_REFERRAL.RESERVEFORTERM", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitReferralRater::rateLevy(const TransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_REFERRAL.LEVY", 1.25);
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

double TransitReferralRater::rateLevyByRoute(const TransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_REFERRAL.LEVYBYROUTE", 1.00);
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

double TransitReferralRater::rateCommissionByClass(const TransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_REFERRAL.COMMISSIONBYCLASS", 0.95);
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

double TransitReferralRater::rateLevyForPeril(const TransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_REFERRAL.LEVYFORPERIL", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitReferralRater::rateSurchargeByClass(const TransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_REFERRAL.SURCHARGEBYCLASS", 1.00);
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

double TransitReferralRater::rateCommissionForTerm(const TransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_REFERRAL.COMMISSIONFORTERM", 0.95);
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

double TransitReferralRater::rateLevyForTerm(const TransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_REFERRAL.LEVYFORTERM", 0.95);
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

double TransitReferralRater::rateReserve(const TransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_REFERRAL.RESERVE", 1.25);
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

double TransitReferralRater::rateDiscountByClass(const TransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_REFERRAL.DISCOUNTBYCLASS", 0.85);
    if (in.priority > 25000000) {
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
