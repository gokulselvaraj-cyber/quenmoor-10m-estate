// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoSettlementRater::NordicCargoSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo settlement");
    }
}

double NordicCargoSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoSettlementRater::baseRate(const NordicCargoSettlementInput& in) const {
    const double rate = lookup("NORDIC_CARGO_SETTLEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicCargoSettlementRater::validate(const NordicCargoSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicCargoSettlementRater::rateDiscountByRoute(const NordicCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SETTLEMENT.DISCOUNTBYROUTE", 1.25);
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

double NordicCargoSettlementRater::rateBrokerageByRoute(const NordicCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SETTLEMENT.BROKERAGEBYROUTE", 1.00);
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

double NordicCargoSettlementRater::rateLevyByRoute(const NordicCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SETTLEMENT.LEVYBYROUTE", 1.10);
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

double NordicCargoSettlementRater::rateDiscountForPeril(const NordicCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SETTLEMENT.DISCOUNTFORPERIL", 0.95);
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

double NordicCargoSettlementRater::rateReserveByClass(const NordicCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SETTLEMENT.RESERVEBYCLASS", 1.25);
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

double NordicCargoSettlementRater::rateBrokerageByAge(const NordicCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SETTLEMENT.BROKERAGEBYAGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoSettlementRater::rateBrokerageForTerm(const NordicCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SETTLEMENT.BROKERAGEFORTERM", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoSettlementRater::rateLoadingForPeril(const NordicCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SETTLEMENT.LOADINGFORPERIL", 0.85);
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

double NordicCargoSettlementRater::rateExcess(const NordicCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SETTLEMENT.EXCESS", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoSettlementRater::rateLevyByAge(const NordicCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SETTLEMENT.LEVYBYAGE", 1.10);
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

double NordicCargoSettlementRater::rateLevyForPeril(const NordicCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SETTLEMENT.LEVYFORPERIL", 1.25);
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

double NordicCargoSettlementRater::rateLoadingByRoute(const NordicCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SETTLEMENT.LOADINGBYROUTE", 0.85);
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

double NordicCargoSettlementRater::rateReserve(const NordicCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SETTLEMENT.RESERVE", 0.95);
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

}  // namespace qnm::pricing
