// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineInstalmentRater::NordicMarineInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine instalment");
    }
}

double NordicMarineInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineInstalmentRater::baseRate(const NordicMarineInstalmentInput& in) const {
    const double rate = lookup("NORDIC_MARINE_INSTALMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicMarineInstalmentRater::validate(const NordicMarineInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicMarineInstalmentRater::rateLevyByClass(const NordicMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSTALMENT.LEVYBYCLASS", 1.10);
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

double NordicMarineInstalmentRater::rateBrokerageByRoute(const NordicMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSTALMENT.BROKERAGEBYROUTE", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineInstalmentRater::rateReserve(const NordicMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSTALMENT.RESERVE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineInstalmentRater::rateCommissionForPeril(const NordicMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSTALMENT.COMMISSIONFORPERIL", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineInstalmentRater::rateBrokerageForPeril(const NordicMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSTALMENT.BROKERAGEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
