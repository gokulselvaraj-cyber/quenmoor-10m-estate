// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoInsuredRater::GulfCargoInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo insured");
    }
}

double GulfCargoInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoInsuredRater::baseRate(const GulfCargoInsuredInput& in) const {
    const double rate = lookup("GULF_CARGO_INSURED.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfCargoInsuredRater::validate(const GulfCargoInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double GulfCargoInsuredRater::rateLoading(const GulfCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_INSURED.LOADING", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoInsuredRater::rateSurchargeByRoute(const GulfCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_INSURED.SURCHARGEBYROUTE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoInsuredRater::rateCommissionByRoute(const GulfCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_INSURED.COMMISSIONBYROUTE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoInsuredRater::rateLoadingByClass(const GulfCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_INSURED.LOADINGBYCLASS", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoInsuredRater::rateLevyForPeril(const GulfCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_INSURED.LEVYFORPERIL", 1.10);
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

double GulfCargoInsuredRater::rateLevyByClass(const GulfCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_INSURED.LEVYBYCLASS", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoInsuredRater::rateLoadingByRoute(const GulfCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_INSURED.LOADINGBYROUTE", 1.00);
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

double GulfCargoInsuredRater::rateExcessByRoute(const GulfCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_INSURED.EXCESSBYROUTE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoInsuredRater::rateReserve(const GulfCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_INSURED.RESERVE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoInsuredRater::rateLoadingForPeril(const GulfCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_INSURED.LOADINGFORPERIL", 1.25);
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

double GulfCargoInsuredRater::rateExcessForPeril(const GulfCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_INSURED.EXCESSFORPERIL", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
