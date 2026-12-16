// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectDepotRater::AmerProjectDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project depot");
    }
}

double AmerProjectDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectDepotRater::baseRate(const AmerProjectDepotInput& in) const {
    const double rate = lookup("AMER_PROJECT_DEPOT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerProjectDepotRater::validate(const AmerProjectDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerProjectDepotRater::rateCommissionByClass(const AmerProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEPOT.COMMISSIONBYCLASS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectDepotRater::rateExcess(const AmerProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEPOT.EXCESS", 0.95);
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

double AmerProjectDepotRater::rateExcessForTerm(const AmerProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEPOT.EXCESSFORTERM", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectDepotRater::rateSurchargeByRoute(const AmerProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEPOT.SURCHARGEBYROUTE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectDepotRater::rateLevy(const AmerProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEPOT.LEVY", 0.85);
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

double AmerProjectDepotRater::rateSurchargeForTerm(const AmerProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEPOT.SURCHARGEFORTERM", 0.85);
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

double AmerProjectDepotRater::rateCommissionByAge(const AmerProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEPOT.COMMISSIONBYAGE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectDepotRater::rateLoadingByClass(const AmerProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEPOT.LOADINGBYCLASS", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectDepotRater::rateReserve(const AmerProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEPOT.RESERVE", 1.25);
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

double AmerProjectDepotRater::rateLevyForPeril(const AmerProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEPOT.LEVYFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectDepotRater::rateReserveForPeril(const AmerProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEPOT.RESERVEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
