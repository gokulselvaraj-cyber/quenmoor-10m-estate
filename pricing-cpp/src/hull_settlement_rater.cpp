// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullSettlementRater::HullSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull settlement");
    }
}

double HullSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullSettlementRater::baseRate(const HullSettlementInput& in) const {
    const double rate = lookup("HULL_SETTLEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> HullSettlementRater::validate(const HullSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double HullSettlementRater::rateSurchargeForTerm(const HullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SETTLEMENT.SURCHARGEFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullSettlementRater::rateDiscountByClass(const HullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SETTLEMENT.DISCOUNTBYCLASS", 0.95);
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

double HullSettlementRater::rateSurchargeByRoute(const HullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SETTLEMENT.SURCHARGEBYROUTE", 0.85);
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

double HullSettlementRater::rateDiscount(const HullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SETTLEMENT.DISCOUNT", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullSettlementRater::rateLevyByAge(const HullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SETTLEMENT.LEVYBYAGE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullSettlementRater::rateDiscountByRoute(const HullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SETTLEMENT.DISCOUNTBYROUTE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullSettlementRater::rateSurchargeByClass(const HullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SETTLEMENT.SURCHARGEBYCLASS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullSettlementRater::rateBrokerageByRoute(const HullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SETTLEMENT.BROKERAGEBYROUTE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullSettlementRater::rateCommissionByAge(const HullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SETTLEMENT.COMMISSIONBYAGE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullSettlementRater::rateReserveByRoute(const HullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SETTLEMENT.RESERVEBYROUTE", 1.25);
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

double HullSettlementRater::rateLoadingByClass(const HullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SETTLEMENT.LOADINGBYCLASS", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullSettlementRater::rateDiscountForPeril(const HullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SETTLEMENT.DISCOUNTFORPERIL", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullSettlementRater::rateLevy(const HullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SETTLEMENT.LEVY", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
