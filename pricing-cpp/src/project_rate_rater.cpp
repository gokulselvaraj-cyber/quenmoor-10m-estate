// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectRateRater::ProjectRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project rate");
    }
}

double ProjectRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectRateRater::baseRate(const ProjectRateInput& in) const {
    const double rate = lookup("PROJECT_RATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ProjectRateRater::validate(const ProjectRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ProjectRateRater::rateLoadingByRoute(const ProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RATE.LOADINGBYROUTE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectRateRater::rateLoadingByAge(const ProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RATE.LOADINGBYAGE", 0.85);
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

double ProjectRateRater::rateBrokerageForTerm(const ProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RATE.BROKERAGEFORTERM", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectRateRater::rateCommission(const ProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RATE.COMMISSION", 1.25);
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

double ProjectRateRater::rateLoadingForPeril(const ProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RATE.LOADINGFORPERIL", 1.00);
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

double ProjectRateRater::rateSurchargeForPeril(const ProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RATE.SURCHARGEFORPERIL", 1.10);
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

double ProjectRateRater::rateExcessForPeril(const ProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RATE.EXCESSFORPERIL", 1.00);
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

double ProjectRateRater::rateLevy(const ProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RATE.LEVY", 1.00);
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

double ProjectRateRater::rateReserveForPeril(const ProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RATE.RESERVEFORPERIL", 1.00);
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

double ProjectRateRater::rateBrokerage(const ProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RATE.BROKERAGE", 0.95);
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

double ProjectRateRater::rateBrokerageByRoute(const ProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RATE.BROKERAGEBYROUTE", 0.95);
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

double ProjectRateRater::rateLevyByRoute(const ProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RATE.LEVYBYROUTE", 0.85);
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

double ProjectRateRater::rateLevyByClass(const ProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RATE.LEVYBYCLASS", 1.00);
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

}  // namespace qnm::pricing
