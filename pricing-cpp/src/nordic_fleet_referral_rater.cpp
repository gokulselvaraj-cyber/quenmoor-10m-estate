// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetReferralRater::NordicFleetReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet referral");
    }
}

double NordicFleetReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetReferralRater::baseRate(const NordicFleetReferralInput& in) const {
    const double rate = lookup("NORDIC_FLEET_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicFleetReferralRater::validate(const NordicFleetReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicFleetReferralRater::rateBrokerageByClass(const NordicFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_REFERRAL.BROKERAGEBYCLASS", 0.85);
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

double NordicFleetReferralRater::rateLoadingByAge(const NordicFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_REFERRAL.LOADINGBYAGE", 0.95);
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

double NordicFleetReferralRater::rateLoadingByClass(const NordicFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_REFERRAL.LOADINGBYCLASS", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetReferralRater::rateLevyForPeril(const NordicFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_REFERRAL.LEVYFORPERIL", 1.10);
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

double NordicFleetReferralRater::rateBrokerageForPeril(const NordicFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_REFERRAL.BROKERAGEFORPERIL", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetReferralRater::rateCommissionByAge(const NordicFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_REFERRAL.COMMISSIONBYAGE", 1.25);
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

double NordicFleetReferralRater::rateDiscountForPeril(const NordicFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_REFERRAL.DISCOUNTFORPERIL", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetReferralRater::rateLoadingForTerm(const NordicFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_REFERRAL.LOADINGFORTERM", 1.10);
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

double NordicFleetReferralRater::rateLevyForTerm(const NordicFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_REFERRAL.LEVYFORTERM", 1.25);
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

}  // namespace qnm::pricing
