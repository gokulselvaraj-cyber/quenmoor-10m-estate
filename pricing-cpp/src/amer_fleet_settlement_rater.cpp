// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetSettlementRater::AmerFleetSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet settlement");
    }
}

double AmerFleetSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetSettlementRater::baseRate(const AmerFleetSettlementInput& in) const {
    const double rate = lookup("AMER_FLEET_SETTLEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerFleetSettlementRater::validate(const AmerFleetSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerFleetSettlementRater::rateLevyByRoute(const AmerFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_SETTLEMENT.LEVYBYROUTE", 0.85);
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

double AmerFleetSettlementRater::rateCommissionForTerm(const AmerFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_SETTLEMENT.COMMISSIONFORTERM", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetSettlementRater::rateLevyByClass(const AmerFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_SETTLEMENT.LEVYBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetSettlementRater::rateExcessByRoute(const AmerFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_SETTLEMENT.EXCESSBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetSettlementRater::rateBrokerage(const AmerFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_SETTLEMENT.BROKERAGE", 1.00);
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

double AmerFleetSettlementRater::rateCommissionByRoute(const AmerFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_SETTLEMENT.COMMISSIONBYROUTE", 0.95);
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

double AmerFleetSettlementRater::rateExcess(const AmerFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_SETTLEMENT.EXCESS", 1.10);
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

double AmerFleetSettlementRater::rateCommissionByClass(const AmerFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_SETTLEMENT.COMMISSIONBYCLASS", 0.95);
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

double AmerFleetSettlementRater::rateBrokerageForPeril(const AmerFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_SETTLEMENT.BROKERAGEFORPERIL", 0.85);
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

double AmerFleetSettlementRater::rateReserve(const AmerFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_SETTLEMENT.RESERVE", 0.85);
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

}  // namespace qnm::pricing
