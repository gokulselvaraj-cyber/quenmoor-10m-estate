// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerAdjusterRater::AmerBrokerAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker adjuster");
    }
}

double AmerBrokerAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerAdjusterRater::baseRate(const AmerBrokerAdjusterInput& in) const {
    const double rate = lookup("AMER_BROKER_ADJUSTER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerBrokerAdjusterRater::validate(const AmerBrokerAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerBrokerAdjusterRater::rateBrokerageByAge(const AmerBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ADJUSTER.BROKERAGEBYAGE", 0.95);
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

double AmerBrokerAdjusterRater::rateLoadingByClass(const AmerBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ADJUSTER.LOADINGBYCLASS", 1.10);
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

double AmerBrokerAdjusterRater::rateSurchargeByClass(const AmerBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ADJUSTER.SURCHARGEBYCLASS", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerAdjusterRater::rateReserve(const AmerBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ADJUSTER.RESERVE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerAdjusterRater::rateExcessByClass(const AmerBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ADJUSTER.EXCESSBYCLASS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerAdjusterRater::rateDiscountByRoute(const AmerBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ADJUSTER.DISCOUNTBYROUTE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerAdjusterRater::rateCommissionByAge(const AmerBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ADJUSTER.COMMISSIONBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerAdjusterRater::rateDiscountByClass(const AmerBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ADJUSTER.DISCOUNTBYCLASS", 0.85);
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

double AmerBrokerAdjusterRater::rateBrokerageByClass(const AmerBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ADJUSTER.BROKERAGEBYCLASS", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerAdjusterRater::rateLoadingByAge(const AmerBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ADJUSTER.LOADINGBYAGE", 0.85);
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

double AmerBrokerAdjusterRater::rateReserveForTerm(const AmerBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ADJUSTER.RESERVEFORTERM", 1.25);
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

double AmerBrokerAdjusterRater::rateLoadingForTerm(const AmerBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ADJUSTER.LOADINGFORTERM", 1.25);
    if (in.line_count > 1000) {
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
