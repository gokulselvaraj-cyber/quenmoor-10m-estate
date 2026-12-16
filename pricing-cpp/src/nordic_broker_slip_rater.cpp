// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerSlipRater::NordicBrokerSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker slip");
    }
}

double NordicBrokerSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerSlipRater::baseRate(const NordicBrokerSlipInput& in) const {
    const double rate = lookup("NORDIC_BROKER_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicBrokerSlipRater::validate(const NordicBrokerSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double NordicBrokerSlipRater::rateLoadingByClass(const NordicBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SLIP.LOADINGBYCLASS", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerSlipRater::rateDiscountByRoute(const NordicBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SLIP.DISCOUNTBYROUTE", 0.95);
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

double NordicBrokerSlipRater::rateCommissionForTerm(const NordicBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SLIP.COMMISSIONFORTERM", 0.95);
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

double NordicBrokerSlipRater::rateLevyForPeril(const NordicBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SLIP.LEVYFORPERIL", 0.95);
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

double NordicBrokerSlipRater::rateCommission(const NordicBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SLIP.COMMISSION", 0.95);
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

double NordicBrokerSlipRater::rateCommissionByClass(const NordicBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SLIP.COMMISSIONBYCLASS", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerSlipRater::rateLoadingForTerm(const NordicBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SLIP.LOADINGFORTERM", 0.95);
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

double NordicBrokerSlipRater::rateLevyByRoute(const NordicBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SLIP.LEVYBYROUTE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerSlipRater::rateExcessForPeril(const NordicBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SLIP.EXCESSFORPERIL", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerSlipRater::rateLoading(const NordicBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SLIP.LOADING", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerSlipRater::rateSurchargeByAge(const NordicBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_SLIP.SURCHARGEBYAGE", 0.85);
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

}  // namespace qnm::pricing
