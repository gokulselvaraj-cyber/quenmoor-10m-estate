// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerTariffRater::GulfBrokerTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker tariff");
    }
}

double GulfBrokerTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerTariffRater::baseRate(const GulfBrokerTariffInput& in) const {
    const double rate = lookup("GULF_BROKER_TARIFF.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfBrokerTariffRater::validate(const GulfBrokerTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double GulfBrokerTariffRater::rateLoadingForPeril(const GulfBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_TARIFF.LOADINGFORPERIL", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerTariffRater::rateLoadingForTerm(const GulfBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_TARIFF.LOADINGFORTERM", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerTariffRater::rateCommissionByAge(const GulfBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_TARIFF.COMMISSIONBYAGE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerTariffRater::rateExcessForTerm(const GulfBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_TARIFF.EXCESSFORTERM", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerTariffRater::rateReserveForTerm(const GulfBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_TARIFF.RESERVEFORTERM", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
