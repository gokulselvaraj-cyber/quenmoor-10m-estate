// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerPortRater::ApacBrokerPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker port");
    }
}

double ApacBrokerPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerPortRater::baseRate(const ApacBrokerPortInput& in) const {
    const double rate = lookup("APAC_BROKER_PORT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacBrokerPortRater::validate(const ApacBrokerPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ApacBrokerPortRater::rateReserveByAge(const ApacBrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PORT.RESERVEBYAGE", 1.25);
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

double ApacBrokerPortRater::rateSurchargeForTerm(const ApacBrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PORT.SURCHARGEFORTERM", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerPortRater::rateSurchargeByRoute(const ApacBrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PORT.SURCHARGEBYROUTE", 1.10);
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

double ApacBrokerPortRater::rateDiscountForTerm(const ApacBrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PORT.DISCOUNTFORTERM", 0.95);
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

double ApacBrokerPortRater::rateCommissionForTerm(const ApacBrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PORT.COMMISSIONFORTERM", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerPortRater::rateReserveByClass(const ApacBrokerPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PORT.RESERVEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
