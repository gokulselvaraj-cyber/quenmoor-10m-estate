// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoSlipRater::IberiaCargoSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo slip");
    }
}

double IberiaCargoSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoSlipRater::baseRate(const IberiaCargoSlipInput& in) const {
    const double rate = lookup("IBERIA_CARGO_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaCargoSlipRater::validate(const IberiaCargoSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaCargoSlipRater::rateLevyForPeril(const IberiaCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SLIP.LEVYFORPERIL", 0.85);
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

double IberiaCargoSlipRater::rateSurchargeByClass(const IberiaCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SLIP.SURCHARGEBYCLASS", 0.95);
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

double IberiaCargoSlipRater::rateCommissionForPeril(const IberiaCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SLIP.COMMISSIONFORPERIL", 0.85);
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

double IberiaCargoSlipRater::rateDiscountByAge(const IberiaCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SLIP.DISCOUNTBYAGE", 1.25);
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

double IberiaCargoSlipRater::rateExcessByClass(const IberiaCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SLIP.EXCESSBYCLASS", 0.85);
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

double IberiaCargoSlipRater::rateReserveByRoute(const IberiaCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SLIP.RESERVEBYROUTE", 0.85);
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

double IberiaCargoSlipRater::rateDiscountByClass(const IberiaCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SLIP.DISCOUNTBYCLASS", 1.10);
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

double IberiaCargoSlipRater::rateExcessForPeril(const IberiaCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SLIP.EXCESSFORPERIL", 1.25);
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

double IberiaCargoSlipRater::rateLoadingForPeril(const IberiaCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SLIP.LOADINGFORPERIL", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoSlipRater::rateSurchargeForTerm(const IberiaCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SLIP.SURCHARGEFORTERM", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoSlipRater::rateCommissionForTerm(const IberiaCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SLIP.COMMISSIONFORTERM", 1.10);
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

double IberiaCargoSlipRater::rateLoading(const IberiaCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SLIP.LOADING", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoSlipRater::rateBrokerage(const IberiaCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SLIP.BROKERAGE", 0.85);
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

}  // namespace qnm::pricing
