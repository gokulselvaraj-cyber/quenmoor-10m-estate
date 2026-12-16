// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerLimitRater::NordicBrokerLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker limit");
    }
}

double NordicBrokerLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerLimitRater::baseRate(const NordicBrokerLimitInput& in) const {
    const double rate = lookup("NORDIC_BROKER_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicBrokerLimitRater::validate(const NordicBrokerLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicBrokerLimitRater::rateLevyByRoute(const NordicBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LIMIT.LEVYBYROUTE", 1.25);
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

double NordicBrokerLimitRater::rateLoadingByAge(const NordicBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LIMIT.LOADINGBYAGE", 1.10);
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

double NordicBrokerLimitRater::rateReserveByClass(const NordicBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LIMIT.RESERVEBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerLimitRater::rateExcess(const NordicBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LIMIT.EXCESS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerLimitRater::rateSurchargeByAge(const NordicBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LIMIT.SURCHARGEBYAGE", 1.10);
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

double NordicBrokerLimitRater::rateCommissionByAge(const NordicBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LIMIT.COMMISSIONBYAGE", 1.00);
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

double NordicBrokerLimitRater::rateDiscountForPeril(const NordicBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LIMIT.DISCOUNTFORPERIL", 1.00);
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

double NordicBrokerLimitRater::rateLevyForPeril(const NordicBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LIMIT.LEVYFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerLimitRater::rateLoadingByRoute(const NordicBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LIMIT.LOADINGBYROUTE", 0.95);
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

double NordicBrokerLimitRater::rateSurchargeForTerm(const NordicBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LIMIT.SURCHARGEFORTERM", 0.95);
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

double NordicBrokerLimitRater::rateCommissionForTerm(const NordicBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LIMIT.COMMISSIONFORTERM", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
