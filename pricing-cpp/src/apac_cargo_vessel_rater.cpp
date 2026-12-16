// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoVesselRater::ApacCargoVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo vessel");
    }
}

double ApacCargoVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoVesselRater::baseRate(const ApacCargoVesselInput& in) const {
    const double rate = lookup("APAC_CARGO_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacCargoVesselRater::validate(const ApacCargoVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacCargoVesselRater::rateDiscountForPeril(const ApacCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_VESSEL.DISCOUNTFORPERIL", 1.25);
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

double ApacCargoVesselRater::rateSurchargeByRoute(const ApacCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_VESSEL.SURCHARGEBYROUTE", 0.85);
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

double ApacCargoVesselRater::rateBrokerage(const ApacCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_VESSEL.BROKERAGE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoVesselRater::rateCommissionForTerm(const ApacCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_VESSEL.COMMISSIONFORTERM", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoVesselRater::rateCommissionByAge(const ApacCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_VESSEL.COMMISSIONBYAGE", 1.25);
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

double ApacCargoVesselRater::rateDiscountForTerm(const ApacCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_VESSEL.DISCOUNTFORTERM", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoVesselRater::rateBrokerageByAge(const ApacCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_VESSEL.BROKERAGEBYAGE", 1.00);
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

double ApacCargoVesselRater::rateDiscount(const ApacCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_VESSEL.DISCOUNT", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoVesselRater::rateReserveForTerm(const ApacCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_VESSEL.RESERVEFORTERM", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoVesselRater::rateLoadingForTerm(const ApacCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_VESSEL.LOADINGFORTERM", 0.95);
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

double ApacCargoVesselRater::rateLevyByAge(const ApacCargoVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_VESSEL.LEVYBYAGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
