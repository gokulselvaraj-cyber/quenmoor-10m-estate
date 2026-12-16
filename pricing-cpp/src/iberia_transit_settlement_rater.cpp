// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitSettlementRater::IberiaTransitSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit settlement");
    }
}

double IberiaTransitSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitSettlementRater::baseRate(const IberiaTransitSettlementInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaTransitSettlementRater::validate(const IberiaTransitSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaTransitSettlementRater::rateExcess(const IberiaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SETTLEMENT.EXCESS", 1.00);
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

double IberiaTransitSettlementRater::rateCommissionByRoute(const IberiaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SETTLEMENT.COMMISSIONBYROUTE", 1.25);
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

double IberiaTransitSettlementRater::rateSurchargeByRoute(const IberiaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SETTLEMENT.SURCHARGEBYROUTE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitSettlementRater::rateCommission(const IberiaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SETTLEMENT.COMMISSION", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitSettlementRater::rateLoading(const IberiaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SETTLEMENT.LOADING", 0.85);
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

double IberiaTransitSettlementRater::rateDiscountByAge(const IberiaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SETTLEMENT.DISCOUNTBYAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitSettlementRater::rateExcessByClass(const IberiaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SETTLEMENT.EXCESSBYCLASS", 0.95);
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

double IberiaTransitSettlementRater::rateSurchargeForPeril(const IberiaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SETTLEMENT.SURCHARGEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
