// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerTreatyRater::NordicBrokerTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker treaty");
    }
}

double NordicBrokerTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerTreatyRater::baseRate(const NordicBrokerTreatyInput& in) const {
    const double rate = lookup("NORDIC_BROKER_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicBrokerTreatyRater::validate(const NordicBrokerTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicBrokerTreatyRater::rateLevyForPeril(const NordicBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_TREATY.LEVYFORPERIL", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerTreatyRater::rateLevyForTerm(const NordicBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_TREATY.LEVYFORTERM", 1.25);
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

double NordicBrokerTreatyRater::rateCommission(const NordicBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_TREATY.COMMISSION", 1.10);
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

double NordicBrokerTreatyRater::rateCommissionForTerm(const NordicBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_TREATY.COMMISSIONFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerTreatyRater::rateDiscountByAge(const NordicBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_TREATY.DISCOUNTBYAGE", 1.25);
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

double NordicBrokerTreatyRater::rateExcessByClass(const NordicBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_TREATY.EXCESSBYCLASS", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
