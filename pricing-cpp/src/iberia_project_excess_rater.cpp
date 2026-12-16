// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectExcessRater::IberiaProjectExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project excess");
    }
}

double IberiaProjectExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectExcessRater::baseRate(const IberiaProjectExcessInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_EXCESS.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaProjectExcessRater::validate(const IberiaProjectExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaProjectExcessRater::rateBrokerageByAge(const IberiaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXCESS.BROKERAGEBYAGE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectExcessRater::rateLevyByRoute(const IberiaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXCESS.LEVYBYROUTE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectExcessRater::rateLevyByAge(const IberiaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXCESS.LEVYBYAGE", 1.10);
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

double IberiaProjectExcessRater::rateLoadingByRoute(const IberiaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXCESS.LOADINGBYROUTE", 1.25);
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

double IberiaProjectExcessRater::rateBrokerage(const IberiaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXCESS.BROKERAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectExcessRater::rateDiscount(const IberiaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXCESS.DISCOUNT", 1.10);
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

double IberiaProjectExcessRater::rateDiscountForTerm(const IberiaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXCESS.DISCOUNTFORTERM", 1.10);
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

double IberiaProjectExcessRater::rateExcess(const IberiaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXCESS.EXCESS", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectExcessRater::rateReserveForTerm(const IberiaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXCESS.RESERVEFORTERM", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectExcessRater::rateBrokerageByRoute(const IberiaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXCESS.BROKERAGEBYROUTE", 0.95);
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

double IberiaProjectExcessRater::rateLoading(const IberiaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXCESS.LOADING", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectExcessRater::rateSurchargeForPeril(const IberiaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXCESS.SURCHARGEFORPERIL", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectExcessRater::rateLoadingForTerm(const IberiaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXCESS.LOADINGFORTERM", 0.95);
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

double IberiaProjectExcessRater::rateLevy(const IberiaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXCESS.LEVY", 1.25);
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

}  // namespace qnm::pricing
