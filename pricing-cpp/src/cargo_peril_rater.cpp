// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoPerilRater::CargoPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo peril");
    }
}

double CargoPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoPerilRater::baseRate(const CargoPerilInput& in) const {
    const double rate = lookup("CARGO_PERIL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> CargoPerilRater::validate(const CargoPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double CargoPerilRater::rateSurchargeByClass(const CargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PERIL.SURCHARGEBYCLASS", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoPerilRater::rateSurcharge(const CargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PERIL.SURCHARGE", 0.95);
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

double CargoPerilRater::rateReserveForTerm(const CargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PERIL.RESERVEFORTERM", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoPerilRater::rateReserveByClass(const CargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PERIL.RESERVEBYCLASS", 1.10);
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

double CargoPerilRater::rateCommissionForTerm(const CargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PERIL.COMMISSIONFORTERM", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoPerilRater::rateCommissionByRoute(const CargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PERIL.COMMISSIONBYROUTE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoPerilRater::rateExcessForTerm(const CargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PERIL.EXCESSFORTERM", 0.95);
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

double CargoPerilRater::rateDiscountByClass(const CargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PERIL.DISCOUNTBYCLASS", 1.00);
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

double CargoPerilRater::rateDiscount(const CargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PERIL.DISCOUNT", 0.85);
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

double CargoPerilRater::rateExcessForPeril(const CargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PERIL.EXCESSFORPERIL", 0.95);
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

}  // namespace qnm::pricing
