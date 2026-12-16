// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerPortRater::BrokerPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker port");
    }
}

double BrokerPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerPortRater::baseRate(const BrokerPortInput& in) const {
    const double rate = lookup("BROKER_PORT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> BrokerPortRater::validate(const BrokerPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double BrokerPortRater::rateCommissionByClass(const BrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PORT.COMMISSIONBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerPortRater::rateLevyByAge(const BrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PORT.LEVYBYAGE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerPortRater::rateBrokerageForPeril(const BrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PORT.BROKERAGEFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerPortRater::rateReserveByAge(const BrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PORT.RESERVEBYAGE", 0.95);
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

double BrokerPortRater::rateExcessForPeril(const BrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PORT.EXCESSFORPERIL", 1.10);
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

double BrokerPortRater::rateSurchargeForPeril(const BrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PORT.SURCHARGEFORPERIL", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerPortRater::rateBrokerageByAge(const BrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PORT.BROKERAGEBYAGE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerPortRater::rateLoadingForTerm(const BrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PORT.LOADINGFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerPortRater::rateReserveByRoute(const BrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PORT.RESERVEBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerPortRater::rateLevy(const BrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PORT.LEVY", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerPortRater::rateDiscountForPeril(const BrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PORT.DISCOUNTFORPERIL", 0.85);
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

}  // namespace qnm::pricing
