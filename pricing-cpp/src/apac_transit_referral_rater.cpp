// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitReferralRater::ApacTransitReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit referral");
    }
}

double ApacTransitReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitReferralRater::baseRate(const ApacTransitReferralInput& in) const {
    const double rate = lookup("APAC_TRANSIT_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacTransitReferralRater::validate(const ApacTransitReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacTransitReferralRater::rateLoadingByRoute(const ApacTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_REFERRAL.LOADINGBYROUTE", 0.85);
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

double ApacTransitReferralRater::rateReserveByClass(const ApacTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_REFERRAL.RESERVEBYCLASS", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitReferralRater::rateLoadingByClass(const ApacTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_REFERRAL.LOADINGBYCLASS", 1.10);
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

double ApacTransitReferralRater::rateReserveByAge(const ApacTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_REFERRAL.RESERVEBYAGE", 1.00);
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

double ApacTransitReferralRater::rateBrokerageByRoute(const ApacTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_REFERRAL.BROKERAGEBYROUTE", 1.00);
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

double ApacTransitReferralRater::rateLevyByAge(const ApacTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_REFERRAL.LEVYBYAGE", 1.00);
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

double ApacTransitReferralRater::rateDiscount(const ApacTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_REFERRAL.DISCOUNT", 1.00);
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

double ApacTransitReferralRater::rateReserve(const ApacTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_REFERRAL.RESERVE", 0.85);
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

double ApacTransitReferralRater::rateReserveForPeril(const ApacTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_REFERRAL.RESERVEFORPERIL", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitReferralRater::rateBrokerageForPeril(const ApacTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_REFERRAL.BROKERAGEFORPERIL", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
