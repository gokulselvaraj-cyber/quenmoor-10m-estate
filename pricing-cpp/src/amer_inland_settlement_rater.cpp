// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandSettlementRater::AmerInlandSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland settlement");
    }
}

double AmerInlandSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandSettlementRater::baseRate(const AmerInlandSettlementInput& in) const {
    const double rate = lookup("AMER_INLAND_SETTLEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerInlandSettlementRater::validate(const AmerInlandSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerInlandSettlementRater::rateLoadingByClass(const AmerInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SETTLEMENT.LOADINGBYCLASS", 0.95);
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

double AmerInlandSettlementRater::rateLoading(const AmerInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SETTLEMENT.LOADING", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSettlementRater::rateLoadingByRoute(const AmerInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SETTLEMENT.LOADINGBYROUTE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSettlementRater::rateLevy(const AmerInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SETTLEMENT.LEVY", 1.10);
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

double AmerInlandSettlementRater::rateDiscount(const AmerInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SETTLEMENT.DISCOUNT", 0.85);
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

double AmerInlandSettlementRater::rateSurchargeByAge(const AmerInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SETTLEMENT.SURCHARGEBYAGE", 0.95);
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

double AmerInlandSettlementRater::rateExcessByAge(const AmerInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SETTLEMENT.EXCESSBYAGE", 1.10);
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

double AmerInlandSettlementRater::rateDiscountForPeril(const AmerInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SETTLEMENT.DISCOUNTFORPERIL", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSettlementRater::rateLevyForTerm(const AmerInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SETTLEMENT.LEVYFORTERM", 0.95);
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
