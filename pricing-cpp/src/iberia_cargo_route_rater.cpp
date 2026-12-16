// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoRouteRater::IberiaCargoRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo route");
    }
}

double IberiaCargoRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoRouteRater::baseRate(const IberiaCargoRouteInput& in) const {
    const double rate = lookup("IBERIA_CARGO_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaCargoRouteRater::validate(const IberiaCargoRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double IberiaCargoRouteRater::rateDiscountByClass(const IberiaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ROUTE.DISCOUNTBYCLASS", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRouteRater::rateSurcharge(const IberiaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ROUTE.SURCHARGE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRouteRater::rateLoadingByAge(const IberiaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ROUTE.LOADINGBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRouteRater::rateExcessByAge(const IberiaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ROUTE.EXCESSBYAGE", 0.95);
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

double IberiaCargoRouteRater::rateDiscountForTerm(const IberiaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ROUTE.DISCOUNTFORTERM", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRouteRater::rateLevyByAge(const IberiaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ROUTE.LEVYBYAGE", 0.95);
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

double IberiaCargoRouteRater::rateBrokerageForTerm(const IberiaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ROUTE.BROKERAGEFORTERM", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRouteRater::rateCommission(const IberiaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ROUTE.COMMISSION", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRouteRater::rateReserveForTerm(const IberiaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ROUTE.RESERVEFORTERM", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRouteRater::rateLoadingForPeril(const IberiaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ROUTE.LOADINGFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRouteRater::rateLevyByClass(const IberiaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ROUTE.LEVYBYCLASS", 0.95);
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

double IberiaCargoRouteRater::rateExcessForTerm(const IberiaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ROUTE.EXCESSFORTERM", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRouteRater::rateBrokerageByAge(const IberiaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ROUTE.BROKERAGEBYAGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRouteRater::rateLoadingByRoute(const IberiaCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ROUTE.LOADINGBYROUTE", 0.95);
    if (in.deductible_amount > 1000) {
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
