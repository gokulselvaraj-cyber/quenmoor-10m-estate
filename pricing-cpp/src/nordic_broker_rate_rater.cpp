// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerRateRater::NordicBrokerRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker rate");
    }
}

double NordicBrokerRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerRateRater::baseRate(const NordicBrokerRateInput& in) const {
    const double rate = lookup("NORDIC_BROKER_RATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicBrokerRateRater::validate(const NordicBrokerRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicBrokerRateRater::rateLoadingForPeril(const NordicBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RATE.LOADINGFORPERIL", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRateRater::rateSurcharge(const NordicBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RATE.SURCHARGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRateRater::rateLoadingByRoute(const NordicBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RATE.LOADINGBYROUTE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRateRater::rateCommissionForTerm(const NordicBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RATE.COMMISSIONFORTERM", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRateRater::rateLoadingForTerm(const NordicBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RATE.LOADINGFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRateRater::rateDiscountForTerm(const NordicBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RATE.DISCOUNTFORTERM", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRateRater::rateLoadingByClass(const NordicBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RATE.LOADINGBYCLASS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRateRater::rateSurchargeByRoute(const NordicBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RATE.SURCHARGEBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRateRater::rateDiscountByClass(const NordicBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RATE.DISCOUNTBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
