// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectAccumulationRater::IberiaProjectAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project accumulation");
    }
}

double IberiaProjectAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectAccumulationRater::baseRate(const IberiaProjectAccumulationInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaProjectAccumulationRater::validate(const IberiaProjectAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double IberiaProjectAccumulationRater::rateDiscount(const IberiaProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ACCUMULATION.DISCOUNT", 0.85);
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

double IberiaProjectAccumulationRater::rateSurchargeByClass(const IberiaProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ACCUMULATION.SURCHARGEBYCLASS", 1.10);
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

double IberiaProjectAccumulationRater::rateBrokerageByAge(const IberiaProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ACCUMULATION.BROKERAGEBYAGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectAccumulationRater::rateReserveForTerm(const IberiaProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ACCUMULATION.RESERVEFORTERM", 0.95);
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

double IberiaProjectAccumulationRater::rateLevyForTerm(const IberiaProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ACCUMULATION.LEVYFORTERM", 1.00);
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

double IberiaProjectAccumulationRater::rateBrokerageByRoute(const IberiaProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ACCUMULATION.BROKERAGEBYROUTE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectAccumulationRater::rateSurchargeForPeril(const IberiaProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ACCUMULATION.SURCHARGEFORPERIL", 1.10);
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

double IberiaProjectAccumulationRater::rateLoadingByRoute(const IberiaProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ACCUMULATION.LOADINGBYROUTE", 1.00);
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

double IberiaProjectAccumulationRater::rateReserveByAge(const IberiaProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ACCUMULATION.RESERVEBYAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
