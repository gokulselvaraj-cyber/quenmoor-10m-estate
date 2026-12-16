// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetSettlementRater::FleetSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet settlement");
    }
}

double FleetSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetSettlementRater::baseRate(const FleetSettlementInput& in) const {
    const double rate = lookup("FLEET_SETTLEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> FleetSettlementRater::validate(const FleetSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double FleetSettlementRater::rateCommission(const FleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SETTLEMENT.COMMISSION", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetSettlementRater::rateDiscountByRoute(const FleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SETTLEMENT.DISCOUNTBYROUTE", 1.00);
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

double FleetSettlementRater::rateBrokerageByClass(const FleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SETTLEMENT.BROKERAGEBYCLASS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetSettlementRater::rateDiscountForPeril(const FleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SETTLEMENT.DISCOUNTFORPERIL", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetSettlementRater::rateLevyByClass(const FleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SETTLEMENT.LEVYBYCLASS", 1.10);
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

double FleetSettlementRater::rateBrokerageByAge(const FleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SETTLEMENT.BROKERAGEBYAGE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetSettlementRater::rateCommissionByAge(const FleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SETTLEMENT.COMMISSIONBYAGE", 1.00);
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

double FleetSettlementRater::rateReserve(const FleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SETTLEMENT.RESERVE", 1.10);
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

double FleetSettlementRater::rateExcessByRoute(const FleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SETTLEMENT.EXCESSBYROUTE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetSettlementRater::rateLevyByRoute(const FleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SETTLEMENT.LEVYBYROUTE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
