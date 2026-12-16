// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerContainerRater::AmerBrokerContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker container");
    }
}

double AmerBrokerContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerContainerRater::baseRate(const AmerBrokerContainerInput& in) const {
    const double rate = lookup("AMER_BROKER_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerBrokerContainerRater::validate(const AmerBrokerContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerBrokerContainerRater::rateCommissionForPeril(const AmerBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CONTAINER.COMMISSIONFORPERIL", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerContainerRater::rateBrokerage(const AmerBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CONTAINER.BROKERAGE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerContainerRater::rateCommissionByRoute(const AmerBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CONTAINER.COMMISSIONBYROUTE", 0.85);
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

double AmerBrokerContainerRater::rateReserveByAge(const AmerBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CONTAINER.RESERVEBYAGE", 1.25);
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

double AmerBrokerContainerRater::rateExcess(const AmerBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CONTAINER.EXCESS", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerContainerRater::rateSurchargeForPeril(const AmerBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CONTAINER.SURCHARGEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
