// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoSettlementRater::CargoSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo settlement");
    }
}

double CargoSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoSettlementRater::baseRate(const CargoSettlementInput& in) const {
    const double rate = lookup("CARGO_SETTLEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> CargoSettlementRater::validate(const CargoSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double CargoSettlementRater::rateLoadingForPeril(const CargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SETTLEMENT.LOADINGFORPERIL", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSettlementRater::rateSurchargeForTerm(const CargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SETTLEMENT.SURCHARGEFORTERM", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSettlementRater::rateExcessByRoute(const CargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SETTLEMENT.EXCESSBYROUTE", 1.25);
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

double CargoSettlementRater::rateDiscountByClass(const CargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SETTLEMENT.DISCOUNTBYCLASS", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSettlementRater::rateReserveByRoute(const CargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SETTLEMENT.RESERVEBYROUTE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSettlementRater::rateCommissionByAge(const CargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SETTLEMENT.COMMISSIONBYAGE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSettlementRater::rateBrokerageByRoute(const CargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SETTLEMENT.BROKERAGEBYROUTE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSettlementRater::rateLoading(const CargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SETTLEMENT.LOADING", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
