// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandSettlementRater::NordicInlandSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland settlement");
    }
}

double NordicInlandSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandSettlementRater::baseRate(const NordicInlandSettlementInput& in) const {
    const double rate = lookup("NORDIC_INLAND_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicInlandSettlementRater::validate(const NordicInlandSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double NordicInlandSettlementRater::rateCommissionByRoute(const NordicInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SETTLEMENT.COMMISSIONBYROUTE", 1.25);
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

double NordicInlandSettlementRater::rateBrokerageByAge(const NordicInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SETTLEMENT.BROKERAGEBYAGE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSettlementRater::rateExcessForPeril(const NordicInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SETTLEMENT.EXCESSFORPERIL", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSettlementRater::rateReserveByAge(const NordicInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SETTLEMENT.RESERVEBYAGE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSettlementRater::rateLevyForPeril(const NordicInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SETTLEMENT.LEVYFORPERIL", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSettlementRater::rateCommissionByAge(const NordicInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SETTLEMENT.COMMISSIONBYAGE", 0.85);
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

}  // namespace qnm::pricing
