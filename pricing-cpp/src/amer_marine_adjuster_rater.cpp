// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineAdjusterRater::AmerMarineAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine adjuster");
    }
}

double AmerMarineAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineAdjusterRater::baseRate(const AmerMarineAdjusterInput& in) const {
    const double rate = lookup("AMER_MARINE_ADJUSTER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerMarineAdjusterRater::validate(const AmerMarineAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerMarineAdjusterRater::rateReserveForTerm(const AmerMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ADJUSTER.RESERVEFORTERM", 1.00);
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

double AmerMarineAdjusterRater::rateBrokerageForPeril(const AmerMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ADJUSTER.BROKERAGEFORPERIL", 0.95);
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

double AmerMarineAdjusterRater::rateLoading(const AmerMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ADJUSTER.LOADING", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineAdjusterRater::rateCommissionByRoute(const AmerMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ADJUSTER.COMMISSIONBYROUTE", 0.85);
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

double AmerMarineAdjusterRater::rateReserveByClass(const AmerMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ADJUSTER.RESERVEBYCLASS", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineAdjusterRater::rateSurchargeForTerm(const AmerMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ADJUSTER.SURCHARGEFORTERM", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineAdjusterRater::rateLevy(const AmerMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ADJUSTER.LEVY", 0.95);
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

double AmerMarineAdjusterRater::rateSurchargeForPeril(const AmerMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ADJUSTER.SURCHARGEFORPERIL", 0.85);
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

double AmerMarineAdjusterRater::rateExcess(const AmerMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_ADJUSTER.EXCESS", 1.25);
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

}  // namespace qnm::pricing
