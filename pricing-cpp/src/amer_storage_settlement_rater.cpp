// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageSettlementRater::AmerStorageSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage settlement");
    }
}

double AmerStorageSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageSettlementRater::baseRate(const AmerStorageSettlementInput& in) const {
    const double rate = lookup("AMER_STORAGE_SETTLEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerStorageSettlementRater::validate(const AmerStorageSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerStorageSettlementRater::rateBrokerageForPeril(const AmerStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SETTLEMENT.BROKERAGEFORPERIL", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageSettlementRater::rateCommissionByRoute(const AmerStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SETTLEMENT.COMMISSIONBYROUTE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageSettlementRater::rateLevyForTerm(const AmerStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SETTLEMENT.LEVYFORTERM", 1.00);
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

double AmerStorageSettlementRater::rateDiscountByClass(const AmerStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SETTLEMENT.DISCOUNTBYCLASS", 0.95);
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

double AmerStorageSettlementRater::rateDiscount(const AmerStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SETTLEMENT.DISCOUNT", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageSettlementRater::rateSurchargeByAge(const AmerStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SETTLEMENT.SURCHARGEBYAGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageSettlementRater::rateSurchargeByRoute(const AmerStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SETTLEMENT.SURCHARGEBYROUTE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageSettlementRater::rateLevyByClass(const AmerStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SETTLEMENT.LEVYBYCLASS", 0.95);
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

double AmerStorageSettlementRater::rateBrokerageByAge(const AmerStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SETTLEMENT.BROKERAGEBYAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
