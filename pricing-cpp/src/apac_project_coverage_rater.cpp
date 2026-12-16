// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectCoverageRater::ApacProjectCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project coverage");
    }
}

double ApacProjectCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectCoverageRater::baseRate(const ApacProjectCoverageInput& in) const {
    const double rate = lookup("APAC_PROJECT_COVERAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacProjectCoverageRater::validate(const ApacProjectCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacProjectCoverageRater::rateReserve(const ApacProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COVERAGE.RESERVE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCoverageRater::rateBrokerageForTerm(const ApacProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COVERAGE.BROKERAGEFORTERM", 0.95);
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

double ApacProjectCoverageRater::rateExcess(const ApacProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COVERAGE.EXCESS", 1.10);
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

double ApacProjectCoverageRater::rateSurchargeForPeril(const ApacProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COVERAGE.SURCHARGEFORPERIL", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCoverageRater::rateLoadingByClass(const ApacProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COVERAGE.LOADINGBYCLASS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCoverageRater::rateCommission(const ApacProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COVERAGE.COMMISSION", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCoverageRater::rateSurchargeByRoute(const ApacProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COVERAGE.SURCHARGEBYROUTE", 1.00);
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

double ApacProjectCoverageRater::rateCommissionByAge(const ApacProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COVERAGE.COMMISSIONBYAGE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCoverageRater::rateBrokerage(const ApacProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COVERAGE.BROKERAGE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCoverageRater::rateReserveByAge(const ApacProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COVERAGE.RESERVEBYAGE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCoverageRater::rateSurchargeForTerm(const ApacProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COVERAGE.SURCHARGEFORTERM", 1.25);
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

double ApacProjectCoverageRater::rateReserveForTerm(const ApacProjectCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COVERAGE.RESERVEFORTERM", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
