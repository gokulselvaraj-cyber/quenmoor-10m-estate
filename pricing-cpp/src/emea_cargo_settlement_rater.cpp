// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoSettlementRater::EmeaCargoSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo settlement");
    }
}

double EmeaCargoSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoSettlementRater::baseRate(const EmeaCargoSettlementInput& in) const {
    const double rate = lookup("EMEA_CARGO_SETTLEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaCargoSettlementRater::validate(const EmeaCargoSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaCargoSettlementRater::rateReserveByClass(const EmeaCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SETTLEMENT.RESERVEBYCLASS", 1.10);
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

double EmeaCargoSettlementRater::rateCommissionForPeril(const EmeaCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SETTLEMENT.COMMISSIONFORPERIL", 1.00);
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

double EmeaCargoSettlementRater::rateExcess(const EmeaCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SETTLEMENT.EXCESS", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoSettlementRater::rateLoadingByAge(const EmeaCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SETTLEMENT.LOADINGBYAGE", 0.95);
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

double EmeaCargoSettlementRater::rateLevyByAge(const EmeaCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SETTLEMENT.LEVYBYAGE", 1.10);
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

double EmeaCargoSettlementRater::rateDiscountForTerm(const EmeaCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SETTLEMENT.DISCOUNTFORTERM", 1.00);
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

double EmeaCargoSettlementRater::rateCommission(const EmeaCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SETTLEMENT.COMMISSION", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoSettlementRater::rateCommissionByRoute(const EmeaCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SETTLEMENT.COMMISSIONBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoSettlementRater::rateLevyByRoute(const EmeaCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SETTLEMENT.LEVYBYROUTE", 1.25);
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

double EmeaCargoSettlementRater::rateSurchargeForTerm(const EmeaCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SETTLEMENT.SURCHARGEFORTERM", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoSettlementRater::rateReserve(const EmeaCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SETTLEMENT.RESERVE", 0.95);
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
