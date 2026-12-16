// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitSettlementRater::EmeaTransitSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit settlement");
    }
}

double EmeaTransitSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitSettlementRater::baseRate(const EmeaTransitSettlementInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_SETTLEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaTransitSettlementRater::validate(const EmeaTransitSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaTransitSettlementRater::rateLevy(const EmeaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SETTLEMENT.LEVY", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitSettlementRater::rateExcessForPeril(const EmeaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SETTLEMENT.EXCESSFORPERIL", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitSettlementRater::rateCommissionForPeril(const EmeaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SETTLEMENT.COMMISSIONFORPERIL", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitSettlementRater::rateDiscountByClass(const EmeaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SETTLEMENT.DISCOUNTBYCLASS", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitSettlementRater::rateCommissionByRoute(const EmeaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SETTLEMENT.COMMISSIONBYROUTE", 0.85);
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

double EmeaTransitSettlementRater::rateReserveForPeril(const EmeaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SETTLEMENT.RESERVEFORPERIL", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitSettlementRater::rateReserveByClass(const EmeaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SETTLEMENT.RESERVEBYCLASS", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitSettlementRater::rateLevyForTerm(const EmeaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SETTLEMENT.LEVYFORTERM", 1.25);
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

double EmeaTransitSettlementRater::rateLevyByAge(const EmeaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SETTLEMENT.LEVYBYAGE", 1.00);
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

double EmeaTransitSettlementRater::rateReserveByAge(const EmeaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SETTLEMENT.RESERVEBYAGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitSettlementRater::rateCommissionForTerm(const EmeaTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_SETTLEMENT.COMMISSIONFORTERM", 1.10);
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

}  // namespace qnm::pricing
