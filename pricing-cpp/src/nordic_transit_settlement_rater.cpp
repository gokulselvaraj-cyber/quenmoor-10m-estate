// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitSettlementRater::NordicTransitSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit settlement");
    }
}

double NordicTransitSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitSettlementRater::baseRate(const NordicTransitSettlementInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_SETTLEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicTransitSettlementRater::validate(const NordicTransitSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double NordicTransitSettlementRater::rateDiscountByClass(const NordicTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SETTLEMENT.DISCOUNTBYCLASS", 1.25);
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

double NordicTransitSettlementRater::rateLoadingByRoute(const NordicTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SETTLEMENT.LOADINGBYROUTE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSettlementRater::rateReserveForTerm(const NordicTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SETTLEMENT.RESERVEFORTERM", 1.00);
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

double NordicTransitSettlementRater::rateLoadingForPeril(const NordicTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SETTLEMENT.LOADINGFORPERIL", 0.95);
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

double NordicTransitSettlementRater::rateDiscountForPeril(const NordicTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SETTLEMENT.DISCOUNTFORPERIL", 1.25);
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

double NordicTransitSettlementRater::rateBrokerageForTerm(const NordicTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SETTLEMENT.BROKERAGEFORTERM", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSettlementRater::rateLoadingForTerm(const NordicTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SETTLEMENT.LOADINGFORTERM", 1.00);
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

double NordicTransitSettlementRater::rateLoadingByAge(const NordicTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SETTLEMENT.LOADINGBYAGE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSettlementRater::rateCommissionForTerm(const NordicTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SETTLEMENT.COMMISSIONFORTERM", 1.25);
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

double NordicTransitSettlementRater::rateExcess(const NordicTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SETTLEMENT.EXCESS", 1.25);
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

}  // namespace qnm::pricing
