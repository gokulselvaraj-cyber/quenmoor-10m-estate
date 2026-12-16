// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetReferralRater::ApacFleetReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet referral");
    }
}

double ApacFleetReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetReferralRater::baseRate(const ApacFleetReferralInput& in) const {
    const double rate = lookup("APAC_FLEET_REFERRAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacFleetReferralRater::validate(const ApacFleetReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacFleetReferralRater::rateLoading(const ApacFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_REFERRAL.LOADING", 0.95);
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

double ApacFleetReferralRater::rateReserveByClass(const ApacFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_REFERRAL.RESERVEBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetReferralRater::rateExcessForTerm(const ApacFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_REFERRAL.EXCESSFORTERM", 1.00);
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

double ApacFleetReferralRater::rateDiscountByClass(const ApacFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_REFERRAL.DISCOUNTBYCLASS", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetReferralRater::rateCommission(const ApacFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_REFERRAL.COMMISSION", 1.10);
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

double ApacFleetReferralRater::rateLevyByAge(const ApacFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_REFERRAL.LEVYBYAGE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetReferralRater::rateCommissionForPeril(const ApacFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_REFERRAL.COMMISSIONFORPERIL", 0.95);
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

double ApacFleetReferralRater::rateSurchargeForTerm(const ApacFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_REFERRAL.SURCHARGEFORTERM", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetReferralRater::rateBrokerageByRoute(const ApacFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_REFERRAL.BROKERAGEBYROUTE", 0.95);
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

double ApacFleetReferralRater::rateCommissionForTerm(const ApacFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_REFERRAL.COMMISSIONFORTERM", 0.85);
    if (in.container_count > 50000) {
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
