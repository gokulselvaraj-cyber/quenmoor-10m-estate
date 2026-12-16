// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerPerilRater::NordicBrokerPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker peril");
    }
}

double NordicBrokerPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerPerilRater::baseRate(const NordicBrokerPerilInput& in) const {
    const double rate = lookup("NORDIC_BROKER_PERIL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicBrokerPerilRater::validate(const NordicBrokerPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicBrokerPerilRater::rateExcessByRoute(const NordicBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PERIL.EXCESSBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPerilRater::rateSurchargeByClass(const NordicBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PERIL.SURCHARGEBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPerilRater::rateLoadingForTerm(const NordicBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PERIL.LOADINGFORTERM", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPerilRater::rateSurchargeByRoute(const NordicBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PERIL.SURCHARGEBYROUTE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPerilRater::rateReserveByClass(const NordicBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PERIL.RESERVEBYCLASS", 1.10);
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

double NordicBrokerPerilRater::rateLevyByRoute(const NordicBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PERIL.LEVYBYROUTE", 0.85);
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

double NordicBrokerPerilRater::rateExcessForTerm(const NordicBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PERIL.EXCESSFORTERM", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPerilRater::rateExcessByAge(const NordicBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PERIL.EXCESSBYAGE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPerilRater::rateBrokerageByRoute(const NordicBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PERIL.BROKERAGEBYROUTE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPerilRater::rateLevyForPeril(const NordicBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PERIL.LEVYFORPERIL", 1.10);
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

double NordicBrokerPerilRater::rateSurcharge(const NordicBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PERIL.SURCHARGE", 0.85);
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

}  // namespace qnm::pricing
