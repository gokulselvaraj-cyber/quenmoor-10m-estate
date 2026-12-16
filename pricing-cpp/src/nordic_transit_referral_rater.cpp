// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitReferralRater::NordicTransitReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit referral");
    }
}

double NordicTransitReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitReferralRater::baseRate(const NordicTransitReferralInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicTransitReferralRater::validate(const NordicTransitReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double NordicTransitReferralRater::rateLevyByClass(const NordicTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_REFERRAL.LEVYBYCLASS", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitReferralRater::rateCommissionForPeril(const NordicTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_REFERRAL.COMMISSIONFORPERIL", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitReferralRater::rateExcess(const NordicTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_REFERRAL.EXCESS", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitReferralRater::rateExcessByRoute(const NordicTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_REFERRAL.EXCESSBYROUTE", 1.25);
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

double NordicTransitReferralRater::rateLevyByRoute(const NordicTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_REFERRAL.LEVYBYROUTE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitReferralRater::rateCommission(const NordicTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_REFERRAL.COMMISSION", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitReferralRater::rateReserveForTerm(const NordicTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_REFERRAL.RESERVEFORTERM", 0.95);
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

double NordicTransitReferralRater::rateReserveByClass(const NordicTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_REFERRAL.RESERVEBYCLASS", 1.00);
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

double NordicTransitReferralRater::rateExcessByClass(const NordicTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_REFERRAL.EXCESSBYCLASS", 1.10);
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

}  // namespace qnm::pricing
