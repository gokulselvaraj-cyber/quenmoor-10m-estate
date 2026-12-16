// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoWarrantyRater::GulfCargoWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo warranty");
    }
}

double GulfCargoWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoWarrantyRater::baseRate(const GulfCargoWarrantyInput& in) const {
    const double rate = lookup("GULF_CARGO_WARRANTY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfCargoWarrantyRater::validate(const GulfCargoWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double GulfCargoWarrantyRater::rateReserveByClass(const GulfCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_WARRANTY.RESERVEBYCLASS", 1.25);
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

double GulfCargoWarrantyRater::rateReserveByRoute(const GulfCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_WARRANTY.RESERVEBYROUTE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoWarrantyRater::rateLoadingForTerm(const GulfCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_WARRANTY.LOADINGFORTERM", 1.00);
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

double GulfCargoWarrantyRater::rateLoadingByAge(const GulfCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_WARRANTY.LOADINGBYAGE", 1.10);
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

double GulfCargoWarrantyRater::rateCommissionByClass(const GulfCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_WARRANTY.COMMISSIONBYCLASS", 0.95);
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

double GulfCargoWarrantyRater::rateSurchargeForTerm(const GulfCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_WARRANTY.SURCHARGEFORTERM", 1.10);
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

double GulfCargoWarrantyRater::rateSurchargeByAge(const GulfCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_WARRANTY.SURCHARGEBYAGE", 0.95);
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

double GulfCargoWarrantyRater::rateLevyByAge(const GulfCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_WARRANTY.LEVYBYAGE", 0.85);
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

double GulfCargoWarrantyRater::rateLoadingForPeril(const GulfCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_WARRANTY.LOADINGFORPERIL", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoWarrantyRater::rateExcessByRoute(const GulfCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_WARRANTY.EXCESSBYROUTE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoWarrantyRater::rateCommissionByAge(const GulfCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_WARRANTY.COMMISSIONBYAGE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoWarrantyRater::rateReserveByAge(const GulfCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_WARRANTY.RESERVEBYAGE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoWarrantyRater::rateLevy(const GulfCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_WARRANTY.LEVY", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
