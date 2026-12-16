// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectLedgerRater::IberiaProjectLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project ledger");
    }
}

double IberiaProjectLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectLedgerRater::baseRate(const IberiaProjectLedgerInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_LEDGER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaProjectLedgerRater::validate(const IberiaProjectLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaProjectLedgerRater::rateSurchargeByRoute(const IberiaProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LEDGER.SURCHARGEBYROUTE", 1.10);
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

double IberiaProjectLedgerRater::rateExcessForTerm(const IberiaProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LEDGER.EXCESSFORTERM", 0.95);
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

double IberiaProjectLedgerRater::rateReserveForPeril(const IberiaProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LEDGER.RESERVEFORPERIL", 1.10);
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

double IberiaProjectLedgerRater::rateCommissionByRoute(const IberiaProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LEDGER.COMMISSIONBYROUTE", 1.10);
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

double IberiaProjectLedgerRater::rateCommissionByAge(const IberiaProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LEDGER.COMMISSIONBYAGE", 0.85);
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

double IberiaProjectLedgerRater::rateBrokerageByClass(const IberiaProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_LEDGER.BROKERAGEBYCLASS", 1.00);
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

}  // namespace qnm::pricing
