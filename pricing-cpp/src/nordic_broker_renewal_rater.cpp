// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerRenewalRater::NordicBrokerRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker renewal");
    }
}

double NordicBrokerRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerRenewalRater::baseRate(const NordicBrokerRenewalInput& in) const {
    const double rate = lookup("NORDIC_BROKER_RENEWAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicBrokerRenewalRater::validate(const NordicBrokerRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicBrokerRenewalRater::rateReserveByClass(const NordicBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RENEWAL.RESERVEBYCLASS", 1.00);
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

double NordicBrokerRenewalRater::rateLoading(const NordicBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RENEWAL.LOADING", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRenewalRater::rateCommission(const NordicBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RENEWAL.COMMISSION", 0.95);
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

double NordicBrokerRenewalRater::rateReserveByAge(const NordicBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RENEWAL.RESERVEBYAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRenewalRater::rateSurchargeForTerm(const NordicBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RENEWAL.SURCHARGEFORTERM", 0.95);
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

double NordicBrokerRenewalRater::rateLoadingByRoute(const NordicBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RENEWAL.LOADINGBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRenewalRater::rateExcessByRoute(const NordicBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RENEWAL.EXCESSBYROUTE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
