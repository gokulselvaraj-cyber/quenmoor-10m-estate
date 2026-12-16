// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectSettlementRater::IberiaProjectSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project settlement");
    }
}

double IberiaProjectSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectSettlementRater::baseRate(const IberiaProjectSettlementInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_SETTLEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaProjectSettlementRater::validate(const IberiaProjectSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaProjectSettlementRater::rateLevyByClass(const IberiaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SETTLEMENT.LEVYBYCLASS", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSettlementRater::rateDiscountForPeril(const IberiaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SETTLEMENT.DISCOUNTFORPERIL", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSettlementRater::rateBrokerageByRoute(const IberiaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SETTLEMENT.BROKERAGEBYROUTE", 0.85);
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

double IberiaProjectSettlementRater::rateReserveByRoute(const IberiaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SETTLEMENT.RESERVEBYROUTE", 1.10);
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

double IberiaProjectSettlementRater::rateReserveByClass(const IberiaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SETTLEMENT.RESERVEBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSettlementRater::rateExcessByAge(const IberiaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SETTLEMENT.EXCESSBYAGE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSettlementRater::rateCommissionByRoute(const IberiaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SETTLEMENT.COMMISSIONBYROUTE", 0.85);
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

double IberiaProjectSettlementRater::rateExcessByClass(const IberiaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SETTLEMENT.EXCESSBYCLASS", 1.00);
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

double IberiaProjectSettlementRater::rateBrokerageForPeril(const IberiaProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SETTLEMENT.BROKERAGEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
