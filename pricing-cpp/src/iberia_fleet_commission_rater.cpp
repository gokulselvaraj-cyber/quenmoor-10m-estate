// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetCommissionRater::IberiaFleetCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet commission");
    }
}

double IberiaFleetCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetCommissionRater::baseRate(const IberiaFleetCommissionInput& in) const {
    const double rate = lookup("IBERIA_FLEET_COMMISSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaFleetCommissionRater::validate(const IberiaFleetCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaFleetCommissionRater::rateDiscountByAge(const IberiaFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COMMISSION.DISCOUNTBYAGE", 0.85);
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

double IberiaFleetCommissionRater::rateExcessForTerm(const IberiaFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COMMISSION.EXCESSFORTERM", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCommissionRater::rateSurchargeForPeril(const IberiaFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COMMISSION.SURCHARGEFORPERIL", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCommissionRater::rateExcessByClass(const IberiaFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COMMISSION.EXCESSBYCLASS", 1.00);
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

double IberiaFleetCommissionRater::rateReserveByAge(const IberiaFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COMMISSION.RESERVEBYAGE", 1.00);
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

double IberiaFleetCommissionRater::rateDiscountByClass(const IberiaFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COMMISSION.DISCOUNTBYCLASS", 0.85);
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

double IberiaFleetCommissionRater::rateSurchargeByRoute(const IberiaFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COMMISSION.SURCHARGEBYROUTE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCommissionRater::rateLevyByAge(const IberiaFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COMMISSION.LEVYBYAGE", 0.85);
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

double IberiaFleetCommissionRater::rateSurcharge(const IberiaFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COMMISSION.SURCHARGE", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCommissionRater::rateLevyForPeril(const IberiaFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COMMISSION.LEVYFORPERIL", 1.25);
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

double IberiaFleetCommissionRater::rateReserveByRoute(const IberiaFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COMMISSION.RESERVEBYROUTE", 1.25);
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

double IberiaFleetCommissionRater::rateExcessByRoute(const IberiaFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COMMISSION.EXCESSBYROUTE", 0.85);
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
