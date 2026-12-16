// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoVesselRater::NordicCargoVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo vessel");
    }
}

double NordicCargoVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoVesselRater::baseRate(const NordicCargoVesselInput& in) const {
    const double rate = lookup("NORDIC_CARGO_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicCargoVesselRater::validate(const NordicCargoVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicCargoVesselRater::rateReserveByClass(const NordicCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VESSEL.RESERVEBYCLASS", 1.10);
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

double NordicCargoVesselRater::rateExcessForTerm(const NordicCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VESSEL.EXCESSFORTERM", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoVesselRater::rateSurchargeForPeril(const NordicCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VESSEL.SURCHARGEFORPERIL", 1.00);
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

double NordicCargoVesselRater::rateDiscountByAge(const NordicCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VESSEL.DISCOUNTBYAGE", 1.25);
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

double NordicCargoVesselRater::rateLevy(const NordicCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VESSEL.LEVY", 1.10);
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

double NordicCargoVesselRater::rateDiscountForPeril(const NordicCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VESSEL.DISCOUNTFORPERIL", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoVesselRater::rateLevyByAge(const NordicCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VESSEL.LEVYBYAGE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoVesselRater::rateCommissionForPeril(const NordicCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VESSEL.COMMISSIONFORPERIL", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoVesselRater::rateLoadingForTerm(const NordicCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VESSEL.LOADINGFORTERM", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoVesselRater::rateLoading(const NordicCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VESSEL.LOADING", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoVesselRater::rateReserveForTerm(const NordicCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_VESSEL.RESERVEFORTERM", 1.10);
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

}  // namespace qnm::pricing
