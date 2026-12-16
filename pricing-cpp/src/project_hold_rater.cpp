// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectHoldRater::ProjectHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project hold");
    }
}

double ProjectHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectHoldRater::baseRate(const ProjectHoldInput& in) const {
    const double rate = lookup("PROJECT_HOLD.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ProjectHoldRater::validate(const ProjectHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ProjectHoldRater::rateReserveByRoute(const ProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_HOLD.RESERVEBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectHoldRater::rateBrokerageForTerm(const ProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_HOLD.BROKERAGEFORTERM", 0.95);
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

double ProjectHoldRater::rateBrokerageByRoute(const ProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_HOLD.BROKERAGEBYROUTE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectHoldRater::rateSurchargeForPeril(const ProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_HOLD.SURCHARGEFORPERIL", 1.25);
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

double ProjectHoldRater::rateReserveForPeril(const ProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_HOLD.RESERVEFORPERIL", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectHoldRater::rateBrokerageByClass(const ProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_HOLD.BROKERAGEBYCLASS", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectHoldRater::rateSurchargeByAge(const ProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_HOLD.SURCHARGEBYAGE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectHoldRater::rateLoadingForPeril(const ProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_HOLD.LOADINGFORPERIL", 1.25);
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

double ProjectHoldRater::rateDiscountForPeril(const ProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_HOLD.DISCOUNTFORPERIL", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectHoldRater::rateCommissionForTerm(const ProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_HOLD.COMMISSIONFORTERM", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectHoldRater::rateSurcharge(const ProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_HOLD.SURCHARGE", 1.10);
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

double ProjectHoldRater::rateCommissionForPeril(const ProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_HOLD.COMMISSIONFORPERIL", 1.00);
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

double ProjectHoldRater::rateExcessByClass(const ProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_HOLD.EXCESSBYCLASS", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
