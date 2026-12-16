// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoHoldRater::IberiaCargoHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo hold");
    }
}

double IberiaCargoHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoHoldRater::baseRate(const IberiaCargoHoldInput& in) const {
    const double rate = lookup("IBERIA_CARGO_HOLD.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaCargoHoldRater::validate(const IberiaCargoHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaCargoHoldRater::rateReserveForTerm(const IberiaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_HOLD.RESERVEFORTERM", 0.95);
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

double IberiaCargoHoldRater::rateLevyByRoute(const IberiaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_HOLD.LEVYBYROUTE", 1.00);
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

double IberiaCargoHoldRater::rateCommissionByClass(const IberiaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_HOLD.COMMISSIONBYCLASS", 0.95);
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

double IberiaCargoHoldRater::rateBrokerageForTerm(const IberiaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_HOLD.BROKERAGEFORTERM", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoHoldRater::rateExcessByClass(const IberiaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_HOLD.EXCESSBYCLASS", 1.10);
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

double IberiaCargoHoldRater::rateDiscountByRoute(const IberiaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_HOLD.DISCOUNTBYROUTE", 1.00);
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

double IberiaCargoHoldRater::rateLevyByAge(const IberiaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_HOLD.LEVYBYAGE", 1.00);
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

double IberiaCargoHoldRater::rateLoadingByClass(const IberiaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_HOLD.LOADINGBYCLASS", 0.85);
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

double IberiaCargoHoldRater::rateSurchargeByClass(const IberiaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_HOLD.SURCHARGEBYCLASS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoHoldRater::rateBrokerageByAge(const IberiaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_HOLD.BROKERAGEBYAGE", 1.25);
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
