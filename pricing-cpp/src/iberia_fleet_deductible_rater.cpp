// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetDeductibleRater::IberiaFleetDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet deductible");
    }
}

double IberiaFleetDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetDeductibleRater::baseRate(const IberiaFleetDeductibleInput& in) const {
    const double rate = lookup("IBERIA_FLEET_DEDUCTIBLE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaFleetDeductibleRater::validate(const IberiaFleetDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaFleetDeductibleRater::rateLevyByClass(const IberiaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEDUCTIBLE.LEVYBYCLASS", 0.95);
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

double IberiaFleetDeductibleRater::rateDiscount(const IberiaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEDUCTIBLE.DISCOUNT", 1.10);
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

double IberiaFleetDeductibleRater::rateLevyForPeril(const IberiaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEDUCTIBLE.LEVYFORPERIL", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetDeductibleRater::rateLoadingForPeril(const IberiaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEDUCTIBLE.LOADINGFORPERIL", 0.95);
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

double IberiaFleetDeductibleRater::rateLoadingForTerm(const IberiaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEDUCTIBLE.LOADINGFORTERM", 0.95);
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

double IberiaFleetDeductibleRater::rateReserveForTerm(const IberiaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEDUCTIBLE.RESERVEFORTERM", 0.85);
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

double IberiaFleetDeductibleRater::rateReserveByAge(const IberiaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEDUCTIBLE.RESERVEBYAGE", 1.25);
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

double IberiaFleetDeductibleRater::rateSurchargeByAge(const IberiaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEDUCTIBLE.SURCHARGEBYAGE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetDeductibleRater::rateExcessForTerm(const IberiaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEDUCTIBLE.EXCESSFORTERM", 1.25);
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
