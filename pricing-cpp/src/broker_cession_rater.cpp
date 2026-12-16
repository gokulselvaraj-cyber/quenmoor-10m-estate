// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerCessionRater::BrokerCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker cession");
    }
}

double BrokerCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerCessionRater::baseRate(const BrokerCessionInput& in) const {
    const double rate = lookup("BROKER_CESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> BrokerCessionRater::validate(const BrokerCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double BrokerCessionRater::rateReserveByRoute(const BrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CESSION.RESERVEBYROUTE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCessionRater::rateReserveForPeril(const BrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CESSION.RESERVEFORPERIL", 0.95);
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

double BrokerCessionRater::rateCommissionForTerm(const BrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CESSION.COMMISSIONFORTERM", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCessionRater::rateDiscountByClass(const BrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CESSION.DISCOUNTBYCLASS", 1.00);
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

double BrokerCessionRater::rateSurcharge(const BrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CESSION.SURCHARGE", 1.10);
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

double BrokerCessionRater::rateLoadingForTerm(const BrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CESSION.LOADINGFORTERM", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
