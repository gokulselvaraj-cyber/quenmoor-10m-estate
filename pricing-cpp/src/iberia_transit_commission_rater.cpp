// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitCommissionRater::IberiaTransitCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit commission");
    }
}

double IberiaTransitCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitCommissionRater::baseRate(const IberiaTransitCommissionInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_COMMISSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaTransitCommissionRater::validate(const IberiaTransitCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaTransitCommissionRater::rateLoadingForTerm(const IberiaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_COMMISSION.LOADINGFORTERM", 1.25);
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

double IberiaTransitCommissionRater::rateLevyByClass(const IberiaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_COMMISSION.LEVYBYCLASS", 0.85);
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

double IberiaTransitCommissionRater::rateLevy(const IberiaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_COMMISSION.LEVY", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitCommissionRater::rateExcessForTerm(const IberiaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_COMMISSION.EXCESSFORTERM", 0.85);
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

double IberiaTransitCommissionRater::rateBrokerageByClass(const IberiaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_COMMISSION.BROKERAGEBYCLASS", 1.10);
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

double IberiaTransitCommissionRater::rateSurchargeByRoute(const IberiaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_COMMISSION.SURCHARGEBYROUTE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitCommissionRater::rateCommissionByRoute(const IberiaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_COMMISSION.COMMISSIONBYROUTE", 1.10);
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

double IberiaTransitCommissionRater::rateLoading(const IberiaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_COMMISSION.LOADING", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitCommissionRater::rateCommissionForPeril(const IberiaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_COMMISSION.COMMISSIONFORPERIL", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitCommissionRater::rateExcessByAge(const IberiaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_COMMISSION.EXCESSBYAGE", 1.00);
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

}  // namespace qnm::pricing
