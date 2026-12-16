// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoAccumulationRater::CargoAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo accumulation");
    }
}

double CargoAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoAccumulationRater::baseRate(const CargoAccumulationInput& in) const {
    const double rate = lookup("CARGO_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> CargoAccumulationRater::validate(const CargoAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double CargoAccumulationRater::rateLoadingForPeril(const CargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ACCUMULATION.LOADINGFORPERIL", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoAccumulationRater::rateReserveForPeril(const CargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ACCUMULATION.RESERVEFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoAccumulationRater::rateLoadingByClass(const CargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ACCUMULATION.LOADINGBYCLASS", 0.95);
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

double CargoAccumulationRater::rateBrokerageForTerm(const CargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ACCUMULATION.BROKERAGEFORTERM", 1.10);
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

double CargoAccumulationRater::rateSurchargeForTerm(const CargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ACCUMULATION.SURCHARGEFORTERM", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoAccumulationRater::rateDiscountByClass(const CargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ACCUMULATION.DISCOUNTBYCLASS", 1.00);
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

double CargoAccumulationRater::rateReserveByClass(const CargoAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ACCUMULATION.RESERVEBYCLASS", 0.85);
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

}  // namespace qnm::pricing
