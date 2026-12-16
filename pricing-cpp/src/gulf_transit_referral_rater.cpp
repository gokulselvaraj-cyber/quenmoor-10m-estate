// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitReferralRater::GulfTransitReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit referral");
    }
}

double GulfTransitReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitReferralRater::baseRate(const GulfTransitReferralInput& in) const {
    const double rate = lookup("GULF_TRANSIT_REFERRAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfTransitReferralRater::validate(const GulfTransitReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double GulfTransitReferralRater::rateBrokerageByAge(const GulfTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_REFERRAL.BROKERAGEBYAGE", 1.25);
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

double GulfTransitReferralRater::rateSurchargeByRoute(const GulfTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_REFERRAL.SURCHARGEBYROUTE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitReferralRater::rateLevy(const GulfTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_REFERRAL.LEVY", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitReferralRater::rateReserveByClass(const GulfTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_REFERRAL.RESERVEBYCLASS", 1.25);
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

double GulfTransitReferralRater::rateExcessForTerm(const GulfTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_REFERRAL.EXCESSFORTERM", 0.85);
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

double GulfTransitReferralRater::rateCommissionByClass(const GulfTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_REFERRAL.COMMISSIONBYCLASS", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitReferralRater::rateCommissionForTerm(const GulfTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_REFERRAL.COMMISSIONFORTERM", 0.95);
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
