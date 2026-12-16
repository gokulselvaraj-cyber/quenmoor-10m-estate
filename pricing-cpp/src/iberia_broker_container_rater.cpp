// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerContainerRater::IberiaBrokerContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker container");
    }
}

double IberiaBrokerContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerContainerRater::baseRate(const IberiaBrokerContainerInput& in) const {
    const double rate = lookup("IBERIA_BROKER_CONTAINER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaBrokerContainerRater::validate(const IberiaBrokerContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaBrokerContainerRater::rateExcessForPeril(const IberiaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CONTAINER.EXCESSFORPERIL", 1.25);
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

double IberiaBrokerContainerRater::rateCommissionByAge(const IberiaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CONTAINER.COMMISSIONBYAGE", 0.95);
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

double IberiaBrokerContainerRater::rateLoadingByAge(const IberiaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CONTAINER.LOADINGBYAGE", 1.10);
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

double IberiaBrokerContainerRater::rateCommission(const IberiaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CONTAINER.COMMISSION", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerContainerRater::rateCommissionForTerm(const IberiaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CONTAINER.COMMISSIONFORTERM", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerContainerRater::rateLoadingForTerm(const IberiaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CONTAINER.LOADINGFORTERM", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerContainerRater::rateSurcharge(const IberiaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CONTAINER.SURCHARGE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerContainerRater::rateBrokerage(const IberiaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CONTAINER.BROKERAGE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
