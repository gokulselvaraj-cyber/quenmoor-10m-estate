// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityStatementRater::ApacLiabilityStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability statement");
    }
}

double ApacLiabilityStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityStatementRater::baseRate(const ApacLiabilityStatementInput& in) const {
    const double rate = lookup("APAC_LIABILITY_STATEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacLiabilityStatementRater::validate(const ApacLiabilityStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double ApacLiabilityStatementRater::rateLoadingByClass(const ApacLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_STATEMENT.LOADINGBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityStatementRater::rateLoading(const ApacLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_STATEMENT.LOADING", 1.10);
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

double ApacLiabilityStatementRater::rateReserveForPeril(const ApacLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_STATEMENT.RESERVEFORPERIL", 0.85);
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

double ApacLiabilityStatementRater::rateCommissionByAge(const ApacLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_STATEMENT.COMMISSIONBYAGE", 1.25);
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

double ApacLiabilityStatementRater::rateCommissionByRoute(const ApacLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_STATEMENT.COMMISSIONBYROUTE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityStatementRater::rateLevy(const ApacLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_STATEMENT.LEVY", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityStatementRater::rateExcessByRoute(const ApacLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_STATEMENT.EXCESSBYROUTE", 0.85);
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

double ApacLiabilityStatementRater::rateCommissionForPeril(const ApacLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_STATEMENT.COMMISSIONFORPERIL", 0.85);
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

double ApacLiabilityStatementRater::rateExcessForTerm(const ApacLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_STATEMENT.EXCESSFORTERM", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityStatementRater::rateSurchargeForTerm(const ApacLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_STATEMENT.SURCHARGEFORTERM", 1.00);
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

double ApacLiabilityStatementRater::rateLevyByClass(const ApacLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_STATEMENT.LEVYBYCLASS", 0.85);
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

double ApacLiabilityStatementRater::rateBrokerageByRoute(const ApacLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_STATEMENT.BROKERAGEBYROUTE", 0.85);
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

}  // namespace qnm::pricing
