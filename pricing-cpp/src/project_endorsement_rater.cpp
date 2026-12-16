// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectEndorsementRater::ProjectEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project endorsement");
    }
}

double ProjectEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectEndorsementRater::baseRate(const ProjectEndorsementInput& in) const {
    const double rate = lookup("PROJECT_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ProjectEndorsementRater::validate(const ProjectEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ProjectEndorsementRater::rateLoadingByAge(const ProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ENDORSEMENT.LOADINGBYAGE", 0.85);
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

double ProjectEndorsementRater::rateReserveByAge(const ProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ENDORSEMENT.RESERVEBYAGE", 1.00);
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

double ProjectEndorsementRater::rateExcessForTerm(const ProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ENDORSEMENT.EXCESSFORTERM", 1.10);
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

double ProjectEndorsementRater::rateReserveByClass(const ProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ENDORSEMENT.RESERVEBYCLASS", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectEndorsementRater::rateLevyByClass(const ProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ENDORSEMENT.LEVYBYCLASS", 0.95);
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

double ProjectEndorsementRater::rateBrokerageForPeril(const ProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ENDORSEMENT.BROKERAGEFORPERIL", 1.00);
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

double ProjectEndorsementRater::rateLoadingByRoute(const ProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ENDORSEMENT.LOADINGBYROUTE", 1.00);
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

double ProjectEndorsementRater::rateLevy(const ProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ENDORSEMENT.LEVY", 0.85);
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

double ProjectEndorsementRater::rateLevyForTerm(const ProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ENDORSEMENT.LEVYFORTERM", 0.95);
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

double ProjectEndorsementRater::rateDiscount(const ProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_ENDORSEMENT.DISCOUNT", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
