// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerAccumulationRater::NordicBrokerAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker accumulation");
    }
}

double NordicBrokerAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerAccumulationRater::baseRate(const NordicBrokerAccumulationInput& in) const {
    const double rate = lookup("NORDIC_BROKER_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicBrokerAccumulationRater::validate(const NordicBrokerAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicBrokerAccumulationRater::rateDiscountByClass(const NordicBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ACCUMULATION.DISCOUNTBYCLASS", 0.95);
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

double NordicBrokerAccumulationRater::rateCommissionForTerm(const NordicBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ACCUMULATION.COMMISSIONFORTERM", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAccumulationRater::rateExcessByAge(const NordicBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ACCUMULATION.EXCESSBYAGE", 0.95);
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

double NordicBrokerAccumulationRater::rateReserveForPeril(const NordicBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ACCUMULATION.RESERVEFORPERIL", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAccumulationRater::rateLoadingByAge(const NordicBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ACCUMULATION.LOADINGBYAGE", 1.00);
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

double NordicBrokerAccumulationRater::rateDiscountByRoute(const NordicBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ACCUMULATION.DISCOUNTBYROUTE", 0.95);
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

double NordicBrokerAccumulationRater::rateDiscountByAge(const NordicBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ACCUMULATION.DISCOUNTBYAGE", 1.10);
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

double NordicBrokerAccumulationRater::rateSurchargeByRoute(const NordicBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ACCUMULATION.SURCHARGEBYROUTE", 0.95);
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

double NordicBrokerAccumulationRater::rateCommissionForPeril(const NordicBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ACCUMULATION.COMMISSIONFORPERIL", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAccumulationRater::rateDiscount(const NordicBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ACCUMULATION.DISCOUNT", 0.95);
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

double NordicBrokerAccumulationRater::rateLevyByAge(const NordicBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ACCUMULATION.LEVYBYAGE", 0.85);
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

double NordicBrokerAccumulationRater::rateExcess(const NordicBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ACCUMULATION.EXCESS", 1.00);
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

double NordicBrokerAccumulationRater::rateReserveByAge(const NordicBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ACCUMULATION.RESERVEBYAGE", 1.10);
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

}  // namespace qnm::pricing
