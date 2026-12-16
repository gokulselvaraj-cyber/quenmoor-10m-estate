// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectSettlementRater::EmeaProjectSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project settlement");
    }
}

double EmeaProjectSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectSettlementRater::baseRate(const EmeaProjectSettlementInput& in) const {
    const double rate = lookup("EMEA_PROJECT_SETTLEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaProjectSettlementRater::validate(const EmeaProjectSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaProjectSettlementRater::rateCommissionByAge(const EmeaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SETTLEMENT.COMMISSIONBYAGE", 1.25);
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

double EmeaProjectSettlementRater::rateSurchargeByRoute(const EmeaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SETTLEMENT.SURCHARGEBYROUTE", 1.10);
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

double EmeaProjectSettlementRater::rateDiscountByRoute(const EmeaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SETTLEMENT.DISCOUNTBYROUTE", 1.10);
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

double EmeaProjectSettlementRater::rateDiscountForTerm(const EmeaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SETTLEMENT.DISCOUNTFORTERM", 1.00);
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

double EmeaProjectSettlementRater::rateLevyForTerm(const EmeaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SETTLEMENT.LEVYFORTERM", 1.00);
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

double EmeaProjectSettlementRater::rateCommissionForTerm(const EmeaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SETTLEMENT.COMMISSIONFORTERM", 1.10);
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

double EmeaProjectSettlementRater::rateBrokerageForPeril(const EmeaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SETTLEMENT.BROKERAGEFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSettlementRater::rateSurchargeForPeril(const EmeaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SETTLEMENT.SURCHARGEFORPERIL", 1.10);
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

double EmeaProjectSettlementRater::rateBrokerageForTerm(const EmeaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SETTLEMENT.BROKERAGEFORTERM", 1.10);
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

double EmeaProjectSettlementRater::rateLevyForPeril(const EmeaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SETTLEMENT.LEVYFORPERIL", 1.25);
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

double EmeaProjectSettlementRater::rateBrokerageByAge(const EmeaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SETTLEMENT.BROKERAGEBYAGE", 0.95);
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

}  // namespace qnm::pricing
