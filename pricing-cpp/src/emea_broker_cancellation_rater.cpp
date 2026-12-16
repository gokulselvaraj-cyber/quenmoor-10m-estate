// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerCancellationRater::EmeaBrokerCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker cancellation");
    }
}

double EmeaBrokerCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerCancellationRater::baseRate(const EmeaBrokerCancellationInput& in) const {
    const double rate = lookup("EMEA_BROKER_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaBrokerCancellationRater::validate(const EmeaBrokerCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaBrokerCancellationRater::rateBrokerageByAge(const EmeaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CANCELLATION.BROKERAGEBYAGE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCancellationRater::rateExcessForPeril(const EmeaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CANCELLATION.EXCESSFORPERIL", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCancellationRater::rateLevyByAge(const EmeaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CANCELLATION.LEVYBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCancellationRater::rateReserveByAge(const EmeaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CANCELLATION.RESERVEBYAGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCancellationRater::rateLevyByRoute(const EmeaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CANCELLATION.LEVYBYROUTE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCancellationRater::rateLoading(const EmeaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CANCELLATION.LOADING", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCancellationRater::rateReserve(const EmeaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CANCELLATION.RESERVE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCancellationRater::rateReserveByRoute(const EmeaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CANCELLATION.RESERVEBYROUTE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCancellationRater::rateLevyForTerm(const EmeaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CANCELLATION.LEVYFORTERM", 1.00);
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

double EmeaBrokerCancellationRater::rateLevyForPeril(const EmeaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CANCELLATION.LEVYFORPERIL", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCancellationRater::rateBrokerage(const EmeaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CANCELLATION.BROKERAGE", 1.00);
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

double EmeaBrokerCancellationRater::rateDiscountForPeril(const EmeaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CANCELLATION.DISCOUNTFORPERIL", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
