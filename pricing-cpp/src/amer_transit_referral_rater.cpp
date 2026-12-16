// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitReferralRater::AmerTransitReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit referral");
    }
}

double AmerTransitReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitReferralRater::baseRate(const AmerTransitReferralInput& in) const {
    const double rate = lookup("AMER_TRANSIT_REFERRAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerTransitReferralRater::validate(const AmerTransitReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double AmerTransitReferralRater::rateExcessByAge(const AmerTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_REFERRAL.EXCESSBYAGE", 0.95);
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

double AmerTransitReferralRater::rateLoadingByClass(const AmerTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_REFERRAL.LOADINGBYCLASS", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitReferralRater::rateLevyForPeril(const AmerTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_REFERRAL.LEVYFORPERIL", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitReferralRater::rateExcessForPeril(const AmerTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_REFERRAL.EXCESSFORPERIL", 1.00);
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

double AmerTransitReferralRater::rateBrokerageByRoute(const AmerTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_REFERRAL.BROKERAGEBYROUTE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitReferralRater::rateCommissionForPeril(const AmerTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_REFERRAL.COMMISSIONFORPERIL", 0.95);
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

double AmerTransitReferralRater::rateReserve(const AmerTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_REFERRAL.RESERVE", 1.25);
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

double AmerTransitReferralRater::rateExcessByClass(const AmerTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_REFERRAL.EXCESSBYCLASS", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitReferralRater::rateSurcharge(const AmerTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_REFERRAL.SURCHARGE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitReferralRater::rateLevy(const AmerTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_REFERRAL.LEVY", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitReferralRater::rateLoadingByAge(const AmerTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_REFERRAL.LOADINGBYAGE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
