// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectExcessRater::AmerProjectExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project excess");
    }
}

double AmerProjectExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectExcessRater::baseRate(const AmerProjectExcessInput& in) const {
    const double rate = lookup("AMER_PROJECT_EXCESS.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerProjectExcessRater::validate(const AmerProjectExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double AmerProjectExcessRater::rateExcessByAge(const AmerProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCESS.EXCESSBYAGE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectExcessRater::rateCommissionByAge(const AmerProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCESS.COMMISSIONBYAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectExcessRater::rateBrokerageForPeril(const AmerProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCESS.BROKERAGEFORPERIL", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectExcessRater::rateLoadingForPeril(const AmerProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCESS.LOADINGFORPERIL", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectExcessRater::rateCommissionForPeril(const AmerProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCESS.COMMISSIONFORPERIL", 1.25);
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

double AmerProjectExcessRater::rateReserveByAge(const AmerProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCESS.RESERVEBYAGE", 1.10);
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

double AmerProjectExcessRater::rateSurcharge(const AmerProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCESS.SURCHARGE", 0.95);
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

double AmerProjectExcessRater::rateCommissionByClass(const AmerProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCESS.COMMISSIONBYCLASS", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectExcessRater::rateReserveForPeril(const AmerProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCESS.RESERVEFORPERIL", 1.00);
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

double AmerProjectExcessRater::rateLevy(const AmerProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCESS.LEVY", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectExcessRater::rateReserveByRoute(const AmerProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCESS.RESERVEBYROUTE", 0.95);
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

double AmerProjectExcessRater::rateLevyForTerm(const AmerProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCESS.LEVYFORTERM", 1.25);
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

double AmerProjectExcessRater::rateLoadingForTerm(const AmerProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCESS.LOADINGFORTERM", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectExcessRater::rateLoadingByRoute(const AmerProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCESS.LOADINGBYROUTE", 1.10);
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

}  // namespace qnm::pricing
