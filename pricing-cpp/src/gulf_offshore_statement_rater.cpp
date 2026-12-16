// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreStatementRater::GulfOffshoreStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore statement");
    }
}

double GulfOffshoreStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreStatementRater::baseRate(const GulfOffshoreStatementInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfOffshoreStatementRater::validate(const GulfOffshoreStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double GulfOffshoreStatementRater::rateSurchargeForTerm(const GulfOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_STATEMENT.SURCHARGEFORTERM", 0.85);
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

double GulfOffshoreStatementRater::rateDiscountByAge(const GulfOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_STATEMENT.DISCOUNTBYAGE", 1.25);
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

double GulfOffshoreStatementRater::rateDiscountForPeril(const GulfOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_STATEMENT.DISCOUNTFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreStatementRater::rateLoadingForPeril(const GulfOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_STATEMENT.LOADINGFORPERIL", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreStatementRater::rateExcessByAge(const GulfOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_STATEMENT.EXCESSBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreStatementRater::rateDiscountForTerm(const GulfOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_STATEMENT.DISCOUNTFORTERM", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreStatementRater::rateSurcharge(const GulfOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_STATEMENT.SURCHARGE", 1.25);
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

double GulfOffshoreStatementRater::rateBrokerageForPeril(const GulfOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_STATEMENT.BROKERAGEFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreStatementRater::rateExcess(const GulfOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_STATEMENT.EXCESS", 0.85);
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

double GulfOffshoreStatementRater::rateCommissionByAge(const GulfOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_STATEMENT.COMMISSIONBYAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreStatementRater::rateCommission(const GulfOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_STATEMENT.COMMISSION", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreStatementRater::rateDiscountByRoute(const GulfOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_STATEMENT.DISCOUNTBYROUTE", 1.00);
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
