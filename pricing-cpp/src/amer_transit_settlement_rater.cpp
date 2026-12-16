// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitSettlementRater::AmerTransitSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit settlement");
    }
}

double AmerTransitSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitSettlementRater::baseRate(const AmerTransitSettlementInput& in) const {
    const double rate = lookup("AMER_TRANSIT_SETTLEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerTransitSettlementRater::validate(const AmerTransitSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerTransitSettlementRater::rateDiscountForPeril(const AmerTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SETTLEMENT.DISCOUNTFORPERIL", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSettlementRater::rateLoadingForTerm(const AmerTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SETTLEMENT.LOADINGFORTERM", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSettlementRater::rateExcessByAge(const AmerTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SETTLEMENT.EXCESSBYAGE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSettlementRater::rateBrokerageForPeril(const AmerTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SETTLEMENT.BROKERAGEFORPERIL", 1.25);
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

double AmerTransitSettlementRater::rateDiscountByRoute(const AmerTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SETTLEMENT.DISCOUNTBYROUTE", 1.00);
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

double AmerTransitSettlementRater::rateCommissionForPeril(const AmerTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SETTLEMENT.COMMISSIONFORPERIL", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSettlementRater::rateBrokerageByClass(const AmerTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SETTLEMENT.BROKERAGEBYCLASS", 0.95);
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

double AmerTransitSettlementRater::rateExcessForPeril(const AmerTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SETTLEMENT.EXCESSFORPERIL", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSettlementRater::rateDiscountForTerm(const AmerTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SETTLEMENT.DISCOUNTFORTERM", 0.95);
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

double AmerTransitSettlementRater::rateCommissionByClass(const AmerTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SETTLEMENT.COMMISSIONBYCLASS", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
