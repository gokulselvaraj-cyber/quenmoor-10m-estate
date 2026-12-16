// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoWarrantyRater::IberiaCargoWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo warranty");
    }
}

double IberiaCargoWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoWarrantyRater::baseRate(const IberiaCargoWarrantyInput& in) const {
    const double rate = lookup("IBERIA_CARGO_WARRANTY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaCargoWarrantyRater::validate(const IberiaCargoWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaCargoWarrantyRater::rateLevyForTerm(const IberiaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_WARRANTY.LEVYFORTERM", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoWarrantyRater::rateSurchargeByClass(const IberiaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_WARRANTY.SURCHARGEBYCLASS", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoWarrantyRater::rateCommissionForPeril(const IberiaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_WARRANTY.COMMISSIONFORPERIL", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoWarrantyRater::rateCommissionByAge(const IberiaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_WARRANTY.COMMISSIONBYAGE", 1.10);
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

double IberiaCargoWarrantyRater::rateReserveForPeril(const IberiaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_WARRANTY.RESERVEFORPERIL", 0.85);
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

double IberiaCargoWarrantyRater::rateLoading(const IberiaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_WARRANTY.LOADING", 0.95);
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

double IberiaCargoWarrantyRater::rateExcessForTerm(const IberiaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_WARRANTY.EXCESSFORTERM", 0.85);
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

double IberiaCargoWarrantyRater::rateSurchargeByAge(const IberiaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_WARRANTY.SURCHARGEBYAGE", 0.85);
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

double IberiaCargoWarrantyRater::rateDiscountByClass(const IberiaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_WARRANTY.DISCOUNTBYCLASS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoWarrantyRater::rateReserveByAge(const IberiaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_WARRANTY.RESERVEBYAGE", 1.25);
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

}  // namespace qnm::pricing
