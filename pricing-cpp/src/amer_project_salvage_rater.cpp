// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectSalvageRater::AmerProjectSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project salvage");
    }
}

double AmerProjectSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectSalvageRater::baseRate(const AmerProjectSalvageInput& in) const {
    const double rate = lookup("AMER_PROJECT_SALVAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerProjectSalvageRater::validate(const AmerProjectSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerProjectSalvageRater::rateLoadingByRoute(const AmerProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SALVAGE.LOADINGBYROUTE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSalvageRater::rateLevyForPeril(const AmerProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SALVAGE.LEVYFORPERIL", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSalvageRater::rateReserveByAge(const AmerProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SALVAGE.RESERVEBYAGE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSalvageRater::rateDiscount(const AmerProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SALVAGE.DISCOUNT", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSalvageRater::rateReserveForTerm(const AmerProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SALVAGE.RESERVEFORTERM", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSalvageRater::rateLevyForTerm(const AmerProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SALVAGE.LEVYFORTERM", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
