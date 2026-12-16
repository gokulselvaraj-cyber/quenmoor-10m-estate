// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerRetrocessionRater::IberiaBrokerRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker retrocession");
    }
}

double IberiaBrokerRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerRetrocessionRater::baseRate(const IberiaBrokerRetrocessionInput& in) const {
    const double rate = lookup("IBERIA_BROKER_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaBrokerRetrocessionRater::validate(const IberiaBrokerRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double IberiaBrokerRetrocessionRater::rateSurchargeByRoute(const IberiaBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RETROCESSION.SURCHARGEBYROUTE", 1.00);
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

double IberiaBrokerRetrocessionRater::rateCommissionByClass(const IberiaBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RETROCESSION.COMMISSIONBYCLASS", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerRetrocessionRater::rateCommissionByAge(const IberiaBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RETROCESSION.COMMISSIONBYAGE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerRetrocessionRater::rateLoadingByRoute(const IberiaBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RETROCESSION.LOADINGBYROUTE", 1.25);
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

}  // namespace qnm::pricing
