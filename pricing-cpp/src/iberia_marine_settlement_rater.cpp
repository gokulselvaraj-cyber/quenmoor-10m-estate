// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineSettlementRater::IberiaMarineSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine settlement");
    }
}

double IberiaMarineSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineSettlementRater::baseRate(const IberiaMarineSettlementInput& in) const {
    const double rate = lookup("IBERIA_MARINE_SETTLEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaMarineSettlementRater::validate(const IberiaMarineSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaMarineSettlementRater::rateCommissionByAge(const IberiaMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SETTLEMENT.COMMISSIONBYAGE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSettlementRater::rateLoadingByAge(const IberiaMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SETTLEMENT.LOADINGBYAGE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSettlementRater::rateLoading(const IberiaMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SETTLEMENT.LOADING", 0.95);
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

double IberiaMarineSettlementRater::rateBrokerageByRoute(const IberiaMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SETTLEMENT.BROKERAGEBYROUTE", 1.25);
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

double IberiaMarineSettlementRater::rateReserveByRoute(const IberiaMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SETTLEMENT.RESERVEBYROUTE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineSettlementRater::rateExcessByRoute(const IberiaMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SETTLEMENT.EXCESSBYROUTE", 1.10);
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

double IberiaMarineSettlementRater::rateSurchargeForPeril(const IberiaMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SETTLEMENT.SURCHARGEFORPERIL", 0.85);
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

double IberiaMarineSettlementRater::rateReserveByClass(const IberiaMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SETTLEMENT.RESERVEBYCLASS", 0.95);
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

double IberiaMarineSettlementRater::rateLoadingForTerm(const IberiaMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SETTLEMENT.LOADINGFORTERM", 1.00);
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

double IberiaMarineSettlementRater::rateSurchargeForTerm(const IberiaMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_SETTLEMENT.SURCHARGEFORTERM", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
