// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectTreatyRater::EmeaProjectTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project treaty");
    }
}

double EmeaProjectTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectTreatyRater::baseRate(const EmeaProjectTreatyInput& in) const {
    const double rate = lookup("EMEA_PROJECT_TREATY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaProjectTreatyRater::validate(const EmeaProjectTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaProjectTreatyRater::rateLoadingByRoute(const EmeaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TREATY.LOADINGBYROUTE", 1.10);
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

double EmeaProjectTreatyRater::rateReserveForTerm(const EmeaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TREATY.RESERVEFORTERM", 0.85);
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

double EmeaProjectTreatyRater::rateDiscount(const EmeaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TREATY.DISCOUNT", 1.00);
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

double EmeaProjectTreatyRater::rateCommission(const EmeaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TREATY.COMMISSION", 0.95);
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

double EmeaProjectTreatyRater::rateLoadingForPeril(const EmeaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TREATY.LOADINGFORPERIL", 0.95);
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

double EmeaProjectTreatyRater::rateLevyForTerm(const EmeaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TREATY.LEVYFORTERM", 1.00);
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

double EmeaProjectTreatyRater::rateExcessByAge(const EmeaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TREATY.EXCESSBYAGE", 0.85);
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

double EmeaProjectTreatyRater::rateCommissionByAge(const EmeaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TREATY.COMMISSIONBYAGE", 0.85);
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

double EmeaProjectTreatyRater::rateLevyByClass(const EmeaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TREATY.LEVYBYCLASS", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectTreatyRater::rateLoadingByAge(const EmeaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TREATY.LOADINGBYAGE", 1.00);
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

double EmeaProjectTreatyRater::rateLevyForPeril(const EmeaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TREATY.LEVYFORPERIL", 0.85);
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

double EmeaProjectTreatyRater::rateCommissionForTerm(const EmeaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TREATY.COMMISSIONFORTERM", 0.85);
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

}  // namespace qnm::pricing
