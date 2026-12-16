// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerContainerRater::NordicBrokerContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker container");
    }
}

double NordicBrokerContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerContainerRater::baseRate(const NordicBrokerContainerInput& in) const {
    const double rate = lookup("NORDIC_BROKER_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicBrokerContainerRater::validate(const NordicBrokerContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double NordicBrokerContainerRater::rateLevyByClass(const NordicBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CONTAINER.LEVYBYCLASS", 1.10);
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

double NordicBrokerContainerRater::rateCommissionByRoute(const NordicBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CONTAINER.COMMISSIONBYROUTE", 1.00);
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

double NordicBrokerContainerRater::rateCommissionForTerm(const NordicBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CONTAINER.COMMISSIONFORTERM", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerContainerRater::rateBrokerage(const NordicBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CONTAINER.BROKERAGE", 1.10);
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

double NordicBrokerContainerRater::rateBrokerageByRoute(const NordicBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CONTAINER.BROKERAGEBYROUTE", 0.85);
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

double NordicBrokerContainerRater::rateExcessByClass(const NordicBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CONTAINER.EXCESSBYCLASS", 1.10);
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

double NordicBrokerContainerRater::rateCommissionByClass(const NordicBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CONTAINER.COMMISSIONBYCLASS", 1.10);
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

double NordicBrokerContainerRater::rateLevy(const NordicBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CONTAINER.LEVY", 1.10);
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

double NordicBrokerContainerRater::rateLoadingForTerm(const NordicBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CONTAINER.LOADINGFORTERM", 1.25);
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

}  // namespace qnm::pricing
