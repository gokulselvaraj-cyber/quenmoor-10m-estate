// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceSettlementRater::ReinsuranceSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance settlement");
    }
}

double ReinsuranceSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceSettlementRater::baseRate(const ReinsuranceSettlementInput& in) const {
    const double rate = lookup("REINSURANCE_SETTLEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ReinsuranceSettlementRater::validate(const ReinsuranceSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ReinsuranceSettlementRater::rateDiscountForPeril(const ReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SETTLEMENT.DISCOUNTFORPERIL", 1.00);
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

double ReinsuranceSettlementRater::rateLoadingByAge(const ReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SETTLEMENT.LOADINGBYAGE", 1.00);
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

double ReinsuranceSettlementRater::rateReserveByAge(const ReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SETTLEMENT.RESERVEBYAGE", 1.00);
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

double ReinsuranceSettlementRater::rateSurcharge(const ReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SETTLEMENT.SURCHARGE", 1.25);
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

double ReinsuranceSettlementRater::rateLevyByRoute(const ReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SETTLEMENT.LEVYBYROUTE", 0.85);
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

double ReinsuranceSettlementRater::rateLevy(const ReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SETTLEMENT.LEVY", 1.00);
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

}  // namespace qnm::pricing
