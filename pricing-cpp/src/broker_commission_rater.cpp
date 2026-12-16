// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerCommissionRater::BrokerCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker commission");
    }
}

double BrokerCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerCommissionRater::baseRate(const BrokerCommissionInput& in) const {
    const double rate = lookup("BROKER_COMMISSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> BrokerCommissionRater::validate(const BrokerCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double BrokerCommissionRater::rateSurchargeForPeril(const BrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_COMMISSION.SURCHARGEFORPERIL", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCommissionRater::rateExcess(const BrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_COMMISSION.EXCESS", 0.95);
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

double BrokerCommissionRater::rateReserveForPeril(const BrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_COMMISSION.RESERVEFORPERIL", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCommissionRater::rateLevyByClass(const BrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_COMMISSION.LEVYBYCLASS", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCommissionRater::rateLevyByRoute(const BrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_COMMISSION.LEVYBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCommissionRater::rateReserveByRoute(const BrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_COMMISSION.RESERVEBYROUTE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCommissionRater::rateReserve(const BrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_COMMISSION.RESERVE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCommissionRater::rateDiscountByClass(const BrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_COMMISSION.DISCOUNTBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCommissionRater::rateSurchargeByAge(const BrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_COMMISSION.SURCHARGEBYAGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCommissionRater::rateSurchargeByRoute(const BrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_COMMISSION.SURCHARGEBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerCommissionRater::rateCommissionForPeril(const BrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_COMMISSION.COMMISSIONFORPERIL", 1.00);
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

}  // namespace qnm::pricing
