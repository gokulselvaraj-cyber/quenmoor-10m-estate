// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitPolicyRater::NordicTransitPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit policy");
    }
}

double NordicTransitPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitPolicyRater::baseRate(const NordicTransitPolicyInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_POLICY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicTransitPolicyRater::validate(const NordicTransitPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicTransitPolicyRater::rateBrokerage(const NordicTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_POLICY.BROKERAGE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPolicyRater::rateReserve(const NordicTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_POLICY.RESERVE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPolicyRater::rateBrokerageByClass(const NordicTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_POLICY.BROKERAGEBYCLASS", 1.10);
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

double NordicTransitPolicyRater::rateSurchargeByClass(const NordicTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_POLICY.SURCHARGEBYCLASS", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPolicyRater::rateLevyByClass(const NordicTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_POLICY.LEVYBYCLASS", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPolicyRater::rateLevyForPeril(const NordicTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_POLICY.LEVYFORPERIL", 1.10);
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

double NordicTransitPolicyRater::rateExcessByClass(const NordicTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_POLICY.EXCESSBYCLASS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPolicyRater::rateDiscountByClass(const NordicTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_POLICY.DISCOUNTBYCLASS", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPolicyRater::rateExcessByRoute(const NordicTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_POLICY.EXCESSBYROUTE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPolicyRater::rateBrokerageByRoute(const NordicTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_POLICY.BROKERAGEBYROUTE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
