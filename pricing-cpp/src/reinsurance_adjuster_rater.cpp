// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceAdjusterRater::ReinsuranceAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance adjuster");
    }
}

double ReinsuranceAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceAdjusterRater::baseRate(const ReinsuranceAdjusterInput& in) const {
    const double rate = lookup("REINSURANCE_ADJUSTER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ReinsuranceAdjusterRater::validate(const ReinsuranceAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ReinsuranceAdjusterRater::rateLoadingByAge(const ReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ADJUSTER.LOADINGBYAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceAdjusterRater::rateCommission(const ReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ADJUSTER.COMMISSION", 1.10);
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

double ReinsuranceAdjusterRater::rateReserveByClass(const ReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ADJUSTER.RESERVEBYCLASS", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceAdjusterRater::rateLevy(const ReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ADJUSTER.LEVY", 0.95);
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

double ReinsuranceAdjusterRater::rateDiscount(const ReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ADJUSTER.DISCOUNT", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceAdjusterRater::rateLevyByAge(const ReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ADJUSTER.LEVYBYAGE", 1.10);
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

double ReinsuranceAdjusterRater::rateCommissionByRoute(const ReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ADJUSTER.COMMISSIONBYROUTE", 0.95);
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

double ReinsuranceAdjusterRater::rateCommissionForPeril(const ReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ADJUSTER.COMMISSIONFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceAdjusterRater::rateBrokerage(const ReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ADJUSTER.BROKERAGE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceAdjusterRater::rateExcessByClass(const ReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ADJUSTER.EXCESSBYCLASS", 1.25);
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

double ReinsuranceAdjusterRater::rateDiscountForTerm(const ReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ADJUSTER.DISCOUNTFORTERM", 0.95);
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

}  // namespace qnm::pricing
