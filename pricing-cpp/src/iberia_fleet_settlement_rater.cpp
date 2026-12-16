// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetSettlementRater::IberiaFleetSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet settlement");
    }
}

double IberiaFleetSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetSettlementRater::baseRate(const IberiaFleetSettlementInput& in) const {
    const double rate = lookup("IBERIA_FLEET_SETTLEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaFleetSettlementRater::validate(const IberiaFleetSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaFleetSettlementRater::rateBrokerageByAge(const IberiaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SETTLEMENT.BROKERAGEBYAGE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSettlementRater::rateDiscountByClass(const IberiaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SETTLEMENT.DISCOUNTBYCLASS", 0.95);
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

double IberiaFleetSettlementRater::rateBrokerageByClass(const IberiaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SETTLEMENT.BROKERAGEBYCLASS", 1.00);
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

double IberiaFleetSettlementRater::rateLevyForTerm(const IberiaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SETTLEMENT.LEVYFORTERM", 0.85);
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

double IberiaFleetSettlementRater::rateSurchargeForPeril(const IberiaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SETTLEMENT.SURCHARGEFORPERIL", 0.95);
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

double IberiaFleetSettlementRater::rateReserveByClass(const IberiaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SETTLEMENT.RESERVEBYCLASS", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSettlementRater::rateLevyByRoute(const IberiaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SETTLEMENT.LEVYBYROUTE", 1.25);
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

double IberiaFleetSettlementRater::rateReserveForPeril(const IberiaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SETTLEMENT.RESERVEFORPERIL", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSettlementRater::rateExcessByAge(const IberiaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SETTLEMENT.EXCESSBYAGE", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSettlementRater::rateCommission(const IberiaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SETTLEMENT.COMMISSION", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSettlementRater::rateCommissionForTerm(const IberiaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SETTLEMENT.COMMISSIONFORTERM", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSettlementRater::rateLoading(const IberiaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SETTLEMENT.LOADING", 1.10);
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

double IberiaFleetSettlementRater::rateLoadingForTerm(const IberiaFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SETTLEMENT.LOADINGFORTERM", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
