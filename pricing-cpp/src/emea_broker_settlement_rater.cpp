// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerSettlementRater::EmeaBrokerSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker settlement");
    }
}

double EmeaBrokerSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerSettlementRater::baseRate(const EmeaBrokerSettlementInput& in) const {
    const double rate = lookup("EMEA_BROKER_SETTLEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaBrokerSettlementRater::validate(const EmeaBrokerSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double EmeaBrokerSettlementRater::rateReserveByClass(const EmeaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SETTLEMENT.RESERVEBYCLASS", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSettlementRater::rateReserveByAge(const EmeaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SETTLEMENT.RESERVEBYAGE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSettlementRater::rateExcess(const EmeaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SETTLEMENT.EXCESS", 1.00);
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

double EmeaBrokerSettlementRater::rateSurcharge(const EmeaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SETTLEMENT.SURCHARGE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSettlementRater::rateSurchargeByAge(const EmeaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SETTLEMENT.SURCHARGEBYAGE", 0.85);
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

double EmeaBrokerSettlementRater::rateBrokerageByRoute(const EmeaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SETTLEMENT.BROKERAGEBYROUTE", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSettlementRater::rateSurchargeForTerm(const EmeaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SETTLEMENT.SURCHARGEFORTERM", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSettlementRater::rateBrokerageForTerm(const EmeaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SETTLEMENT.BROKERAGEFORTERM", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSettlementRater::rateLevyByAge(const EmeaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SETTLEMENT.LEVYBYAGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSettlementRater::rateExcessForPeril(const EmeaBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SETTLEMENT.EXCESSFORPERIL", 0.95);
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

}  // namespace qnm::pricing
