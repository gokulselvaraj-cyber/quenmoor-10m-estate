// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerContainerRater::GulfBrokerContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker container");
    }
}

double GulfBrokerContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerContainerRater::baseRate(const GulfBrokerContainerInput& in) const {
    const double rate = lookup("GULF_BROKER_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfBrokerContainerRater::validate(const GulfBrokerContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double GulfBrokerContainerRater::rateDiscountForTerm(const GulfBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONTAINER.DISCOUNTFORTERM", 0.85);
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

double GulfBrokerContainerRater::rateCommissionByAge(const GulfBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONTAINER.COMMISSIONBYAGE", 1.25);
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

double GulfBrokerContainerRater::rateExcessForPeril(const GulfBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONTAINER.EXCESSFORPERIL", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerContainerRater::rateBrokerageForTerm(const GulfBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONTAINER.BROKERAGEFORTERM", 1.00);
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

double GulfBrokerContainerRater::rateLoadingByClass(const GulfBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONTAINER.LOADINGBYCLASS", 0.95);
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

double GulfBrokerContainerRater::rateReserveByClass(const GulfBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONTAINER.RESERVEBYCLASS", 0.95);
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

double GulfBrokerContainerRater::rateDiscountByAge(const GulfBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONTAINER.DISCOUNTBYAGE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerContainerRater::rateCommission(const GulfBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONTAINER.COMMISSION", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerContainerRater::rateDiscountByRoute(const GulfBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONTAINER.DISCOUNTBYROUTE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerContainerRater::rateReserveByAge(const GulfBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONTAINER.RESERVEBYAGE", 0.85);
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

double GulfBrokerContainerRater::rateExcessByAge(const GulfBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CONTAINER.EXCESSBYAGE", 1.25);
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

}  // namespace qnm::pricing
