// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceStatementRater::ApacReinsuranceStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance statement");
    }
}

double ApacReinsuranceStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceStatementRater::baseRate(const ApacReinsuranceStatementInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacReinsuranceStatementRater::validate(const ApacReinsuranceStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacReinsuranceStatementRater::rateLevyByClass(const ApacReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_STATEMENT.LEVYBYCLASS", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceStatementRater::rateLoadingForTerm(const ApacReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_STATEMENT.LOADINGFORTERM", 1.10);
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

double ApacReinsuranceStatementRater::rateLevyForPeril(const ApacReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_STATEMENT.LEVYFORPERIL", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceStatementRater::rateReserveForTerm(const ApacReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_STATEMENT.RESERVEFORTERM", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceStatementRater::rateSurchargeForTerm(const ApacReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_STATEMENT.SURCHARGEFORTERM", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceStatementRater::rateReserveByAge(const ApacReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_STATEMENT.RESERVEBYAGE", 1.25);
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

double ApacReinsuranceStatementRater::rateSurcharge(const ApacReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_STATEMENT.SURCHARGE", 1.00);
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

double ApacReinsuranceStatementRater::rateLoadingByRoute(const ApacReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_STATEMENT.LOADINGBYROUTE", 0.85);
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

double ApacReinsuranceStatementRater::rateCommissionByRoute(const ApacReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_STATEMENT.COMMISSIONBYROUTE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceStatementRater::rateLoadingByClass(const ApacReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_STATEMENT.LOADINGBYCLASS", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceStatementRater::rateCommissionForPeril(const ApacReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_STATEMENT.COMMISSIONFORPERIL", 0.95);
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

double ApacReinsuranceStatementRater::rateReserveByRoute(const ApacReinsuranceStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_STATEMENT.RESERVEBYROUTE", 0.95);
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

}  // namespace qnm::pricing
