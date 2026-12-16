// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerPerilRater::BrokerPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker peril");
    }
}

double BrokerPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerPerilRater::baseRate(const BrokerPerilInput& in) const {
    const double rate = lookup("BROKER_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> BrokerPerilRater::validate(const BrokerPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double BrokerPerilRater::rateBrokerageByRoute(const BrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PERIL.BROKERAGEBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerPerilRater::rateLoadingForTerm(const BrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PERIL.LOADINGFORTERM", 1.25);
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

double BrokerPerilRater::rateSurchargeForPeril(const BrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PERIL.SURCHARGEFORPERIL", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerPerilRater::rateCommission(const BrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PERIL.COMMISSION", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerPerilRater::rateReserveForPeril(const BrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PERIL.RESERVEFORPERIL", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerPerilRater::rateReserveForTerm(const BrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PERIL.RESERVEFORTERM", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerPerilRater::rateLoadingForPeril(const BrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_PERIL.LOADINGFORPERIL", 0.95);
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

}  // namespace qnm::pricing
