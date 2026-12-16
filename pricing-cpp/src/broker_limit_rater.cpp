// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerLimitRater::BrokerLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker limit");
    }
}

double BrokerLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerLimitRater::baseRate(const BrokerLimitInput& in) const {
    const double rate = lookup("BROKER_LIMIT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> BrokerLimitRater::validate(const BrokerLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double BrokerLimitRater::rateReserveByAge(const BrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LIMIT.RESERVEBYAGE", 1.25);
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

double BrokerLimitRater::rateCommissionForPeril(const BrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LIMIT.COMMISSIONFORPERIL", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerLimitRater::rateDiscountByRoute(const BrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LIMIT.DISCOUNTBYROUTE", 0.95);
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

double BrokerLimitRater::rateBrokerageByRoute(const BrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LIMIT.BROKERAGEBYROUTE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerLimitRater::rateExcessByAge(const BrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LIMIT.EXCESSBYAGE", 0.85);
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

double BrokerLimitRater::rateDiscountForPeril(const BrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LIMIT.DISCOUNTFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerLimitRater::rateExcess(const BrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LIMIT.EXCESS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerLimitRater::rateDiscount(const BrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LIMIT.DISCOUNT", 0.85);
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

double BrokerLimitRater::rateReserve(const BrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LIMIT.RESERVE", 1.25);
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

double BrokerLimitRater::rateBrokerageByClass(const BrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LIMIT.BROKERAGEBYCLASS", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerLimitRater::rateReserveForTerm(const BrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LIMIT.RESERVEFORTERM", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerLimitRater::rateLevyByClass(const BrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LIMIT.LEVYBYCLASS", 1.10);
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

double BrokerLimitRater::rateSurchargeByRoute(const BrokerLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LIMIT.SURCHARGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
