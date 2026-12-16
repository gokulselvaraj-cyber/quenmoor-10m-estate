// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilitySettlementRater::NordicLiabilitySettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability settlement");
    }
}

double NordicLiabilitySettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilitySettlementRater::baseRate(const NordicLiabilitySettlementInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicLiabilitySettlementRater::validate(const NordicLiabilitySettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicLiabilitySettlementRater::rateCommissionByClass(const NordicLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SETTLEMENT.COMMISSIONBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySettlementRater::rateReserveForPeril(const NordicLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SETTLEMENT.RESERVEFORPERIL", 1.00);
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

double NordicLiabilitySettlementRater::rateLevyForTerm(const NordicLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SETTLEMENT.LEVYFORTERM", 0.85);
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

double NordicLiabilitySettlementRater::rateLoadingByClass(const NordicLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SETTLEMENT.LOADINGBYCLASS", 1.25);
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

double NordicLiabilitySettlementRater::rateReserveByClass(const NordicLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SETTLEMENT.RESERVEBYCLASS", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySettlementRater::rateCommissionByRoute(const NordicLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SETTLEMENT.COMMISSIONBYROUTE", 1.00);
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

double NordicLiabilitySettlementRater::rateLevyByAge(const NordicLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SETTLEMENT.LEVYBYAGE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySettlementRater::rateLevy(const NordicLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SETTLEMENT.LEVY", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySettlementRater::rateBrokerageByRoute(const NordicLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SETTLEMENT.BROKERAGEBYROUTE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySettlementRater::rateReserve(const NordicLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SETTLEMENT.RESERVE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySettlementRater::rateSurchargeByAge(const NordicLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SETTLEMENT.SURCHARGEBYAGE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySettlementRater::rateSurchargeForTerm(const NordicLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SETTLEMENT.SURCHARGEFORTERM", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySettlementRater::rateLevyByClass(const NordicLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SETTLEMENT.LEVYBYCLASS", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
