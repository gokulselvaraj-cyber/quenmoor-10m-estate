// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerContainerRater::BrokerContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker container");
    }
}

double BrokerContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerContainerRater::baseRate(const BrokerContainerInput& in) const {
    const double rate = lookup("BROKER_CONTAINER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> BrokerContainerRater::validate(const BrokerContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double BrokerContainerRater::rateCommission(const BrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CONTAINER.COMMISSION", 1.25);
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

double BrokerContainerRater::rateLevyByRoute(const BrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CONTAINER.LEVYBYROUTE", 0.85);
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

double BrokerContainerRater::rateLevy(const BrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CONTAINER.LEVY", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerContainerRater::rateDiscountByRoute(const BrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CONTAINER.DISCOUNTBYROUTE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerContainerRater::rateSurchargeForPeril(const BrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CONTAINER.SURCHARGEFORPERIL", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerContainerRater::rateCommissionByClass(const BrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CONTAINER.COMMISSIONBYCLASS", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerContainerRater::rateSurcharge(const BrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CONTAINER.SURCHARGE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerContainerRater::rateBrokerageForPeril(const BrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CONTAINER.BROKERAGEFORPERIL", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerContainerRater::rateBrokerageByAge(const BrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CONTAINER.BROKERAGEBYAGE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerContainerRater::rateReserveByClass(const BrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CONTAINER.RESERVEBYCLASS", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
