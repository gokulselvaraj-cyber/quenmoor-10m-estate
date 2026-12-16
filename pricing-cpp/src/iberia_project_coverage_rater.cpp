// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectCoverageRater::IberiaProjectCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project coverage");
    }
}

double IberiaProjectCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectCoverageRater::baseRate(const IberiaProjectCoverageInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_COVERAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaProjectCoverageRater::validate(const IberiaProjectCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double IberiaProjectCoverageRater::rateLoadingByClass(const IberiaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COVERAGE.LOADINGBYCLASS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCoverageRater::rateReserveByAge(const IberiaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COVERAGE.RESERVEBYAGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCoverageRater::rateBrokerageByClass(const IberiaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COVERAGE.BROKERAGEBYCLASS", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCoverageRater::rateLoadingByRoute(const IberiaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COVERAGE.LOADINGBYROUTE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCoverageRater::rateCommissionForPeril(const IberiaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COVERAGE.COMMISSIONFORPERIL", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCoverageRater::rateReserveByRoute(const IberiaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COVERAGE.RESERVEBYROUTE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCoverageRater::rateDiscountForPeril(const IberiaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COVERAGE.DISCOUNTFORPERIL", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCoverageRater::rateCommissionForTerm(const IberiaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COVERAGE.COMMISSIONFORTERM", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCoverageRater::rateSurchargeByAge(const IberiaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COVERAGE.SURCHARGEBYAGE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCoverageRater::rateLoading(const IberiaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COVERAGE.LOADING", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCoverageRater::rateBrokerageForPeril(const IberiaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COVERAGE.BROKERAGEFORPERIL", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCoverageRater::rateSurchargeForPeril(const IberiaProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COVERAGE.SURCHARGEFORPERIL", 1.25);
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

}  // namespace qnm::pricing
