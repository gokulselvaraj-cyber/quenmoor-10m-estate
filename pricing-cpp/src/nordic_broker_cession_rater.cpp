// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerCessionRater::NordicBrokerCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker cession");
    }
}

double NordicBrokerCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerCessionRater::baseRate(const NordicBrokerCessionInput& in) const {
    const double rate = lookup("NORDIC_BROKER_CESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicBrokerCessionRater::validate(const NordicBrokerCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicBrokerCessionRater::rateLevyForPeril(const NordicBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CESSION.LEVYFORPERIL", 1.00);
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

double NordicBrokerCessionRater::rateCommissionByClass(const NordicBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CESSION.COMMISSIONBYCLASS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCessionRater::rateLevyByRoute(const NordicBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CESSION.LEVYBYROUTE", 0.85);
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

double NordicBrokerCessionRater::rateLoadingByClass(const NordicBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CESSION.LOADINGBYCLASS", 0.85);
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

double NordicBrokerCessionRater::rateBrokerageForTerm(const NordicBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CESSION.BROKERAGEFORTERM", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCessionRater::rateReserveByAge(const NordicBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CESSION.RESERVEBYAGE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCessionRater::rateLevyByClass(const NordicBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CESSION.LEVYBYCLASS", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCessionRater::rateDiscountForPeril(const NordicBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CESSION.DISCOUNTFORPERIL", 0.95);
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

}  // namespace qnm::pricing
