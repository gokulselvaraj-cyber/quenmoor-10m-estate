// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullSettlementRater::ApacHullSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull settlement");
    }
}

double ApacHullSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullSettlementRater::baseRate(const ApacHullSettlementInput& in) const {
    const double rate = lookup("APAC_HULL_SETTLEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacHullSettlementRater::validate(const ApacHullSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacHullSettlementRater::rateReserveByAge(const ApacHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SETTLEMENT.RESERVEBYAGE", 1.25);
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

double ApacHullSettlementRater::rateCommissionByClass(const ApacHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SETTLEMENT.COMMISSIONBYCLASS", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullSettlementRater::rateLoadingByClass(const ApacHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SETTLEMENT.LOADINGBYCLASS", 1.00);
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

double ApacHullSettlementRater::rateBrokerage(const ApacHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SETTLEMENT.BROKERAGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullSettlementRater::rateLoadingByRoute(const ApacHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SETTLEMENT.LOADINGBYROUTE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullSettlementRater::rateCommission(const ApacHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SETTLEMENT.COMMISSION", 0.95);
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

double ApacHullSettlementRater::rateCommissionForTerm(const ApacHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SETTLEMENT.COMMISSIONFORTERM", 1.25);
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

double ApacHullSettlementRater::rateLevy(const ApacHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SETTLEMENT.LEVY", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullSettlementRater::rateReserveForTerm(const ApacHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SETTLEMENT.RESERVEFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullSettlementRater::rateExcessForPeril(const ApacHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SETTLEMENT.EXCESSFORPERIL", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullSettlementRater::rateLevyByRoute(const ApacHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SETTLEMENT.LEVYBYROUTE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullSettlementRater::rateExcess(const ApacHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SETTLEMENT.EXCESS", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullSettlementRater::rateDiscountByClass(const ApacHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SETTLEMENT.DISCOUNTBYCLASS", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
