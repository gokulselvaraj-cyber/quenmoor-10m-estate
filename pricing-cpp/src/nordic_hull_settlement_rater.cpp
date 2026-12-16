// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullSettlementRater::NordicHullSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull settlement");
    }
}

double NordicHullSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullSettlementRater::baseRate(const NordicHullSettlementInput& in) const {
    const double rate = lookup("NORDIC_HULL_SETTLEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicHullSettlementRater::validate(const NordicHullSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicHullSettlementRater::rateBrokerageForPeril(const NordicHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SETTLEMENT.BROKERAGEFORPERIL", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullSettlementRater::rateReserveByRoute(const NordicHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SETTLEMENT.RESERVEBYROUTE", 0.95);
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

double NordicHullSettlementRater::rateLoadingByRoute(const NordicHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SETTLEMENT.LOADINGBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullSettlementRater::rateExcessByClass(const NordicHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SETTLEMENT.EXCESSBYCLASS", 0.85);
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

double NordicHullSettlementRater::rateCommission(const NordicHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SETTLEMENT.COMMISSION", 1.25);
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

double NordicHullSettlementRater::rateLoadingForTerm(const NordicHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SETTLEMENT.LOADINGFORTERM", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
