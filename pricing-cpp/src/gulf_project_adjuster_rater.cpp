// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectAdjusterRater::GulfProjectAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project adjuster");
    }
}

double GulfProjectAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectAdjusterRater::baseRate(const GulfProjectAdjusterInput& in) const {
    const double rate = lookup("GULF_PROJECT_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfProjectAdjusterRater::validate(const GulfProjectAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double GulfProjectAdjusterRater::rateSurcharge(const GulfProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ADJUSTER.SURCHARGE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAdjusterRater::rateCommissionByAge(const GulfProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ADJUSTER.COMMISSIONBYAGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAdjusterRater::rateLevyByAge(const GulfProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ADJUSTER.LEVYBYAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAdjusterRater::rateDiscountForPeril(const GulfProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ADJUSTER.DISCOUNTFORPERIL", 1.10);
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

double GulfProjectAdjusterRater::rateCommissionForPeril(const GulfProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ADJUSTER.COMMISSIONFORPERIL", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAdjusterRater::rateReserveByAge(const GulfProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ADJUSTER.RESERVEBYAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAdjusterRater::rateReserveForTerm(const GulfProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ADJUSTER.RESERVEFORTERM", 1.00);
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

double GulfProjectAdjusterRater::rateExcess(const GulfProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ADJUSTER.EXCESS", 0.95);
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

double GulfProjectAdjusterRater::rateExcessByAge(const GulfProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ADJUSTER.EXCESSBYAGE", 1.25);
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

double GulfProjectAdjusterRater::rateExcessByClass(const GulfProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ADJUSTER.EXCESSBYCLASS", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAdjusterRater::rateExcessForPeril(const GulfProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ADJUSTER.EXCESSFORPERIL", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAdjusterRater::rateLoadingByAge(const GulfProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ADJUSTER.LOADINGBYAGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAdjusterRater::rateLevyByRoute(const GulfProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ADJUSTER.LEVYBYROUTE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAdjusterRater::rateDiscountByRoute(const GulfProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ADJUSTER.DISCOUNTBYROUTE", 1.10);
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

}  // namespace qnm::pricing
