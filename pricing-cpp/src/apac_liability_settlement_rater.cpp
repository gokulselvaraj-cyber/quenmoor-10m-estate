// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilitySettlementRater::ApacLiabilitySettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability settlement");
    }
}

double ApacLiabilitySettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilitySettlementRater::baseRate(const ApacLiabilitySettlementInput& in) const {
    const double rate = lookup("APAC_LIABILITY_SETTLEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacLiabilitySettlementRater::validate(const ApacLiabilitySettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacLiabilitySettlementRater::rateCommission(const ApacLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SETTLEMENT.COMMISSION", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySettlementRater::rateLoadingForPeril(const ApacLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SETTLEMENT.LOADINGFORPERIL", 0.95);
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

double ApacLiabilitySettlementRater::rateCommissionByAge(const ApacLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SETTLEMENT.COMMISSIONBYAGE", 1.10);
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

double ApacLiabilitySettlementRater::rateLoadingByAge(const ApacLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SETTLEMENT.LOADINGBYAGE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySettlementRater::rateDiscountByClass(const ApacLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SETTLEMENT.DISCOUNTBYCLASS", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySettlementRater::rateLoadingForTerm(const ApacLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SETTLEMENT.LOADINGFORTERM", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySettlementRater::rateReserveByClass(const ApacLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SETTLEMENT.RESERVEBYCLASS", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySettlementRater::rateDiscountForPeril(const ApacLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SETTLEMENT.DISCOUNTFORPERIL", 1.10);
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

double ApacLiabilitySettlementRater::rateBrokerage(const ApacLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SETTLEMENT.BROKERAGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySettlementRater::rateDiscount(const ApacLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SETTLEMENT.DISCOUNT", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySettlementRater::rateSurchargeByClass(const ApacLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SETTLEMENT.SURCHARGEBYCLASS", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySettlementRater::rateLevy(const ApacLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SETTLEMENT.LEVY", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySettlementRater::rateReserveByAge(const ApacLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SETTLEMENT.RESERVEBYAGE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
