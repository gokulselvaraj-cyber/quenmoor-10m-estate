// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectLedgerRater::ProjectLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project ledger");
    }
}

double ProjectLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectLedgerRater::baseRate(const ProjectLedgerInput& in) const {
    const double rate = lookup("PROJECT_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ProjectLedgerRater::validate(const ProjectLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ProjectLedgerRater::rateBrokerageForPeril(const ProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LEDGER.BROKERAGEFORPERIL", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectLedgerRater::rateLoadingByAge(const ProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LEDGER.LOADINGBYAGE", 0.95);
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

double ProjectLedgerRater::rateBrokerageForTerm(const ProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LEDGER.BROKERAGEFORTERM", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectLedgerRater::rateCommissionByClass(const ProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LEDGER.COMMISSIONBYCLASS", 1.10);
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

double ProjectLedgerRater::rateReserve(const ProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LEDGER.RESERVE", 0.85);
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

double ProjectLedgerRater::rateSurchargeByAge(const ProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LEDGER.SURCHARGEBYAGE", 1.00);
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

double ProjectLedgerRater::rateLevyByRoute(const ProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_LEDGER.LEVYBYROUTE", 1.25);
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
