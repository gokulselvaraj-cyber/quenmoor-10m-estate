// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectDepotRater::ProjectDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project depot");
    }
}

double ProjectDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectDepotRater::baseRate(const ProjectDepotInput& in) const {
    const double rate = lookup("PROJECT_DEPOT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ProjectDepotRater::validate(const ProjectDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ProjectDepotRater::rateDiscount(const ProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DEPOT.DISCOUNT", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectDepotRater::rateExcessByRoute(const ProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DEPOT.EXCESSBYROUTE", 0.95);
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

double ProjectDepotRater::rateLoadingForPeril(const ProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DEPOT.LOADINGFORPERIL", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectDepotRater::rateBrokerageForPeril(const ProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DEPOT.BROKERAGEFORPERIL", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectDepotRater::rateExcessForTerm(const ProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DEPOT.EXCESSFORTERM", 0.85);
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

double ProjectDepotRater::rateLoading(const ProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DEPOT.LOADING", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectDepotRater::rateDiscountForTerm(const ProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DEPOT.DISCOUNTFORTERM", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectDepotRater::rateLevyForPeril(const ProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DEPOT.LEVYFORPERIL", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectDepotRater::rateCommissionForPeril(const ProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DEPOT.COMMISSIONFORPERIL", 1.00);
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

double ProjectDepotRater::rateReserveForTerm(const ProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DEPOT.RESERVEFORTERM", 1.00);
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

double ProjectDepotRater::rateReserveForPeril(const ProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DEPOT.RESERVEFORPERIL", 1.10);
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

double ProjectDepotRater::rateLoadingByClass(const ProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DEPOT.LOADINGBYCLASS", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectDepotRater::rateCommissionForTerm(const ProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DEPOT.COMMISSIONFORTERM", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectDepotRater::rateBrokerageForTerm(const ProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DEPOT.BROKERAGEFORTERM", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
