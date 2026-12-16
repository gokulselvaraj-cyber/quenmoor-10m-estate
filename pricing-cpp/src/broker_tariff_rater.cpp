// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerTariffRater::BrokerTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker tariff");
    }
}

double BrokerTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerTariffRater::baseRate(const BrokerTariffInput& in) const {
    const double rate = lookup("BROKER_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> BrokerTariffRater::validate(const BrokerTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double BrokerTariffRater::rateSurchargeForPeril(const BrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_TARIFF.SURCHARGEFORPERIL", 0.85);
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

double BrokerTariffRater::rateSurchargeByRoute(const BrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_TARIFF.SURCHARGEBYROUTE", 1.25);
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

double BrokerTariffRater::rateLevyByAge(const BrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_TARIFF.LEVYBYAGE", 0.85);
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

double BrokerTariffRater::rateSurchargeForTerm(const BrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_TARIFF.SURCHARGEFORTERM", 1.00);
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

double BrokerTariffRater::rateLevyForPeril(const BrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_TARIFF.LEVYFORPERIL", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerTariffRater::rateLevy(const BrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_TARIFF.LEVY", 1.10);
    if (in.priority > 50000) {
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
