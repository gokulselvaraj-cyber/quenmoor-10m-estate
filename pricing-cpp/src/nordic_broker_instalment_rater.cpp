// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerInstalmentRater::NordicBrokerInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker instalment");
    }
}

double NordicBrokerInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerInstalmentRater::baseRate(const NordicBrokerInstalmentInput& in) const {
    const double rate = lookup("NORDIC_BROKER_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicBrokerInstalmentRater::validate(const NordicBrokerInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicBrokerInstalmentRater::rateBrokerageByRoute(const NordicBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSTALMENT.BROKERAGEBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerInstalmentRater::rateSurchargeByAge(const NordicBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSTALMENT.SURCHARGEBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerInstalmentRater::rateLevy(const NordicBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSTALMENT.LEVY", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerInstalmentRater::rateLevyForTerm(const NordicBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSTALMENT.LEVYFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerInstalmentRater::rateExcessByAge(const NordicBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSTALMENT.EXCESSBYAGE", 0.85);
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
