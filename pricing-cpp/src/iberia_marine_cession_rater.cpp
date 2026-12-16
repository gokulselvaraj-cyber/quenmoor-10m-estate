// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineCessionRater::IberiaMarineCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine cession");
    }
}

double IberiaMarineCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineCessionRater::baseRate(const IberiaMarineCessionInput& in) const {
    const double rate = lookup("IBERIA_MARINE_CESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaMarineCessionRater::validate(const IberiaMarineCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaMarineCessionRater::rateCommissionByRoute(const IberiaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CESSION.COMMISSIONBYROUTE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCessionRater::rateLoadingByAge(const IberiaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CESSION.LOADINGBYAGE", 0.85);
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

double IberiaMarineCessionRater::rateReserveForPeril(const IberiaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CESSION.RESERVEFORPERIL", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCessionRater::rateLevyByAge(const IberiaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CESSION.LEVYBYAGE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCessionRater::rateDiscount(const IberiaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CESSION.DISCOUNT", 1.00);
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

double IberiaMarineCessionRater::rateReserveByRoute(const IberiaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CESSION.RESERVEBYROUTE", 0.95);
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

double IberiaMarineCessionRater::rateLoadingForPeril(const IberiaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CESSION.LOADINGFORPERIL", 1.10);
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

double IberiaMarineCessionRater::rateDiscountByRoute(const IberiaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CESSION.DISCOUNTBYROUTE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCessionRater::rateReserveByClass(const IberiaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CESSION.RESERVEBYCLASS", 1.25);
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

double IberiaMarineCessionRater::rateSurchargeForPeril(const IberiaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CESSION.SURCHARGEFORPERIL", 1.25);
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

}  // namespace qnm::pricing
