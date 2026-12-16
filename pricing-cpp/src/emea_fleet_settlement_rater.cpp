// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetSettlementRater::EmeaFleetSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet settlement");
    }
}

double EmeaFleetSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetSettlementRater::baseRate(const EmeaFleetSettlementInput& in) const {
    const double rate = lookup("EMEA_FLEET_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaFleetSettlementRater::validate(const EmeaFleetSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaFleetSettlementRater::rateSurchargeForTerm(const EmeaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SETTLEMENT.SURCHARGEFORTERM", 1.25);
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

double EmeaFleetSettlementRater::rateCommissionForPeril(const EmeaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SETTLEMENT.COMMISSIONFORPERIL", 0.95);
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

double EmeaFleetSettlementRater::rateSurchargeByRoute(const EmeaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SETTLEMENT.SURCHARGEBYROUTE", 0.95);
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

double EmeaFleetSettlementRater::rateBrokerageByAge(const EmeaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SETTLEMENT.BROKERAGEBYAGE", 0.95);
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

double EmeaFleetSettlementRater::rateLoadingForPeril(const EmeaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SETTLEMENT.LOADINGFORPERIL", 1.25);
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

double EmeaFleetSettlementRater::rateSurcharge(const EmeaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SETTLEMENT.SURCHARGE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetSettlementRater::rateSurchargeByAge(const EmeaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SETTLEMENT.SURCHARGEBYAGE", 1.25);
    if (in.gross_amount > 50000) {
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
