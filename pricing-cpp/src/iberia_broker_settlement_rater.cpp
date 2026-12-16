// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerSettlementRater::IberiaBrokerSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker settlement");
    }
}

double IberiaBrokerSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerSettlementRater::baseRate(const IberiaBrokerSettlementInput& in) const {
    const double rate = lookup("IBERIA_BROKER_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaBrokerSettlementRater::validate(const IberiaBrokerSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaBrokerSettlementRater::rateDiscountByAge(const IberiaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SETTLEMENT.DISCOUNTBYAGE", 1.10);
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

double IberiaBrokerSettlementRater::rateCommissionByRoute(const IberiaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SETTLEMENT.COMMISSIONBYROUTE", 1.25);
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

double IberiaBrokerSettlementRater::rateBrokerageByClass(const IberiaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SETTLEMENT.BROKERAGEBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerSettlementRater::rateLoadingForTerm(const IberiaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SETTLEMENT.LOADINGFORTERM", 1.00);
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

double IberiaBrokerSettlementRater::rateDiscountForTerm(const IberiaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SETTLEMENT.DISCOUNTFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerSettlementRater::rateExcessByClass(const IberiaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SETTLEMENT.EXCESSBYCLASS", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerSettlementRater::rateCommissionForTerm(const IberiaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SETTLEMENT.COMMISSIONFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerSettlementRater::rateBrokerageByAge(const IberiaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SETTLEMENT.BROKERAGEBYAGE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerSettlementRater::rateSurchargeByAge(const IberiaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SETTLEMENT.SURCHARGEBYAGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerSettlementRater::rateExcess(const IberiaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SETTLEMENT.EXCESS", 1.10);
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

double IberiaBrokerSettlementRater::rateLoadingByRoute(const IberiaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SETTLEMENT.LOADINGBYROUTE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerSettlementRater::rateLoadingForPeril(const IberiaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SETTLEMENT.LOADINGFORPERIL", 1.10);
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

double IberiaBrokerSettlementRater::rateSurchargeByRoute(const IberiaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SETTLEMENT.SURCHARGEBYROUTE", 1.00);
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

}  // namespace qnm::pricing
