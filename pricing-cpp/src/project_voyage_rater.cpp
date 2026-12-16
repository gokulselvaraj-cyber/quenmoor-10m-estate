// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectVoyageRater::ProjectVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project voyage");
    }
}

double ProjectVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectVoyageRater::baseRate(const ProjectVoyageInput& in) const {
    const double rate = lookup("PROJECT_VOYAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ProjectVoyageRater::validate(const ProjectVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double ProjectVoyageRater::rateCommissionForTerm(const ProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_VOYAGE.COMMISSIONFORTERM", 1.00);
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

double ProjectVoyageRater::rateCommissionForPeril(const ProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_VOYAGE.COMMISSIONFORPERIL", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectVoyageRater::rateLoadingByAge(const ProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_VOYAGE.LOADINGBYAGE", 1.10);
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

double ProjectVoyageRater::rateSurcharge(const ProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_VOYAGE.SURCHARGE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectVoyageRater::rateBrokerageForTerm(const ProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_VOYAGE.BROKERAGEFORTERM", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectVoyageRater::rateBrokerageForPeril(const ProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_VOYAGE.BROKERAGEFORPERIL", 0.85);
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

double ProjectVoyageRater::rateDiscountByAge(const ProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_VOYAGE.DISCOUNTBYAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectVoyageRater::rateDiscount(const ProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_VOYAGE.DISCOUNT", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectVoyageRater::rateReserveForTerm(const ProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_VOYAGE.RESERVEFORTERM", 1.10);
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

}  // namespace qnm::pricing
