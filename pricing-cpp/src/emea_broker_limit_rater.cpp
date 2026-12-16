// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerLimitRater::EmeaBrokerLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker limit");
    }
}

double EmeaBrokerLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerLimitRater::baseRate(const EmeaBrokerLimitInput& in) const {
    const double rate = lookup("EMEA_BROKER_LIMIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaBrokerLimitRater::validate(const EmeaBrokerLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaBrokerLimitRater::rateLevyForTerm(const EmeaBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LIMIT.LEVYFORTERM", 1.10);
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

double EmeaBrokerLimitRater::rateCommissionByAge(const EmeaBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LIMIT.COMMISSIONBYAGE", 1.10);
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

double EmeaBrokerLimitRater::rateCommissionForPeril(const EmeaBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LIMIT.COMMISSIONFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerLimitRater::rateLoadingByAge(const EmeaBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LIMIT.LOADINGBYAGE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerLimitRater::rateLoadingByClass(const EmeaBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LIMIT.LOADINGBYCLASS", 0.85);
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

double EmeaBrokerLimitRater::rateDiscountForPeril(const EmeaBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LIMIT.DISCOUNTFORPERIL", 1.10);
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

double EmeaBrokerLimitRater::rateExcessByRoute(const EmeaBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LIMIT.EXCESSBYROUTE", 1.10);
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

double EmeaBrokerLimitRater::rateDiscountByClass(const EmeaBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LIMIT.DISCOUNTBYCLASS", 0.95);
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

double EmeaBrokerLimitRater::rateBrokerageForPeril(const EmeaBrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LIMIT.BROKERAGEFORPERIL", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
