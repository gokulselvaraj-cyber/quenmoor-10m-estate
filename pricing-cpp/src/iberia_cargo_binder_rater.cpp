// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoBinderRater::IberiaCargoBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo binder");
    }
}

double IberiaCargoBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoBinderRater::baseRate(const IberiaCargoBinderInput& in) const {
    const double rate = lookup("IBERIA_CARGO_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaCargoBinderRater::validate(const IberiaCargoBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double IberiaCargoBinderRater::rateBrokerageForPeril(const IberiaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BINDER.BROKERAGEFORPERIL", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoBinderRater::rateReserveByRoute(const IberiaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BINDER.RESERVEBYROUTE", 0.95);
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

double IberiaCargoBinderRater::rateBrokerageByClass(const IberiaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BINDER.BROKERAGEBYCLASS", 1.10);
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

double IberiaCargoBinderRater::rateLevyByRoute(const IberiaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BINDER.LEVYBYROUTE", 1.25);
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

double IberiaCargoBinderRater::rateExcessByClass(const IberiaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BINDER.EXCESSBYCLASS", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoBinderRater::rateReserveByClass(const IberiaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BINDER.RESERVEBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoBinderRater::rateCommissionByClass(const IberiaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BINDER.COMMISSIONBYCLASS", 0.95);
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

double IberiaCargoBinderRater::rateLevyByClass(const IberiaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BINDER.LEVYBYCLASS", 0.85);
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

double IberiaCargoBinderRater::rateCommissionForPeril(const IberiaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BINDER.COMMISSIONFORPERIL", 0.95);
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

double IberiaCargoBinderRater::rateReserve(const IberiaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BINDER.RESERVE", 1.00);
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

double IberiaCargoBinderRater::rateLoadingForTerm(const IberiaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BINDER.LOADINGFORTERM", 1.00);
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

double IberiaCargoBinderRater::rateExcess(const IberiaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BINDER.EXCESS", 0.95);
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

double IberiaCargoBinderRater::rateLoadingByClass(const IberiaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BINDER.LOADINGBYCLASS", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoBinderRater::rateReserveByAge(const IberiaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_BINDER.RESERVEBYAGE", 1.25);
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

}  // namespace qnm::pricing
