// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityAdjusterRater::NordicLiabilityAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability adjuster");
    }
}

double NordicLiabilityAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityAdjusterRater::baseRate(const NordicLiabilityAdjusterInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicLiabilityAdjusterRater::validate(const NordicLiabilityAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicLiabilityAdjusterRater::rateExcess(const NordicLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ADJUSTER.EXCESS", 0.95);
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

double NordicLiabilityAdjusterRater::rateExcessForPeril(const NordicLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ADJUSTER.EXCESSFORPERIL", 0.85);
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

double NordicLiabilityAdjusterRater::rateLoadingByAge(const NordicLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ADJUSTER.LOADINGBYAGE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityAdjusterRater::rateReserveByRoute(const NordicLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ADJUSTER.RESERVEBYROUTE", 1.25);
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

double NordicLiabilityAdjusterRater::rateExcessByClass(const NordicLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ADJUSTER.EXCESSBYCLASS", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityAdjusterRater::rateCommissionByAge(const NordicLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ADJUSTER.COMMISSIONBYAGE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityAdjusterRater::rateLevy(const NordicLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ADJUSTER.LEVY", 1.25);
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

double NordicLiabilityAdjusterRater::rateBrokerageByAge(const NordicLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ADJUSTER.BROKERAGEBYAGE", 1.00);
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

}  // namespace qnm::pricing
