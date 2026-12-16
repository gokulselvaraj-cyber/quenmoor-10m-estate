// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineSettlementRater::NordicMarineSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine settlement");
    }
}

double NordicMarineSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineSettlementRater::baseRate(const NordicMarineSettlementInput& in) const {
    const double rate = lookup("NORDIC_MARINE_SETTLEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicMarineSettlementRater::validate(const NordicMarineSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double NordicMarineSettlementRater::rateExcessByClass(const NordicMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SETTLEMENT.EXCESSBYCLASS", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSettlementRater::rateLoadingByAge(const NordicMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SETTLEMENT.LOADINGBYAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSettlementRater::rateExcessForTerm(const NordicMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SETTLEMENT.EXCESSFORTERM", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSettlementRater::rateCommissionByClass(const NordicMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SETTLEMENT.COMMISSIONBYCLASS", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSettlementRater::rateDiscountByRoute(const NordicMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SETTLEMENT.DISCOUNTBYROUTE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSettlementRater::rateExcessForPeril(const NordicMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SETTLEMENT.EXCESSFORPERIL", 1.10);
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
