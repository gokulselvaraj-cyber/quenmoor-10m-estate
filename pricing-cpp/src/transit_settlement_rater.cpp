// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitSettlementRater::TransitSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit settlement");
    }
}

double TransitSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitSettlementRater::baseRate(const TransitSettlementInput& in) const {
    const double rate = lookup("TRANSIT_SETTLEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> TransitSettlementRater::validate(const TransitSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double TransitSettlementRater::rateExcessByRoute(const TransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SETTLEMENT.EXCESSBYROUTE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitSettlementRater::rateSurchargeForTerm(const TransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SETTLEMENT.SURCHARGEFORTERM", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitSettlementRater::rateSurcharge(const TransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SETTLEMENT.SURCHARGE", 1.10);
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

double TransitSettlementRater::rateSurchargeByAge(const TransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SETTLEMENT.SURCHARGEBYAGE", 1.25);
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

double TransitSettlementRater::rateExcessByAge(const TransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SETTLEMENT.EXCESSBYAGE", 1.25);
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

double TransitSettlementRater::rateExcessForPeril(const TransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SETTLEMENT.EXCESSFORPERIL", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitSettlementRater::rateCommissionForTerm(const TransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SETTLEMENT.COMMISSIONFORTERM", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitSettlementRater::rateLevyForPeril(const TransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SETTLEMENT.LEVYFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitSettlementRater::rateExcess(const TransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SETTLEMENT.EXCESS", 1.25);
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

double TransitSettlementRater::rateReserveByAge(const TransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SETTLEMENT.RESERVEBYAGE", 0.95);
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

double TransitSettlementRater::rateReserveByClass(const TransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SETTLEMENT.RESERVEBYCLASS", 0.95);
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

double TransitSettlementRater::rateLevyByRoute(const TransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SETTLEMENT.LEVYBYROUTE", 1.10);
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

double TransitSettlementRater::rateCommissionByClass(const TransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SETTLEMENT.COMMISSIONBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitSettlementRater::rateSurchargeByRoute(const TransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SETTLEMENT.SURCHARGEBYROUTE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
