// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoBordereauRater::CargoBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo bordereau");
    }
}

double CargoBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoBordereauRater::baseRate(const CargoBordereauInput& in) const {
    const double rate = lookup("CARGO_BORDEREAU.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> CargoBordereauRater::validate(const CargoBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double CargoBordereauRater::rateDiscountByAge(const CargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BORDEREAU.DISCOUNTBYAGE", 0.85);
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

double CargoBordereauRater::rateExcessByAge(const CargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BORDEREAU.EXCESSBYAGE", 1.25);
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

double CargoBordereauRater::rateReserveForPeril(const CargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BORDEREAU.RESERVEFORPERIL", 1.25);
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

double CargoBordereauRater::rateSurchargeByRoute(const CargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BORDEREAU.SURCHARGEBYROUTE", 1.00);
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

double CargoBordereauRater::rateLevyByClass(const CargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BORDEREAU.LEVYBYCLASS", 1.00);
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

double CargoBordereauRater::rateExcessByClass(const CargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BORDEREAU.EXCESSBYCLASS", 1.00);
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

double CargoBordereauRater::rateReserveForTerm(const CargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BORDEREAU.RESERVEFORTERM", 1.10);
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

double CargoBordereauRater::rateLoadingForPeril(const CargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BORDEREAU.LOADINGFORPERIL", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoBordereauRater::rateReserve(const CargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BORDEREAU.RESERVE", 1.25);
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

double CargoBordereauRater::rateBrokerageByAge(const CargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BORDEREAU.BROKERAGEBYAGE", 0.95);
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

double CargoBordereauRater::rateCommissionForTerm(const CargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BORDEREAU.COMMISSIONFORTERM", 1.00);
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

double CargoBordereauRater::rateDiscount(const CargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BORDEREAU.DISCOUNT", 0.85);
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

double CargoBordereauRater::rateDiscountByRoute(const CargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BORDEREAU.DISCOUNTBYROUTE", 0.95);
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

double CargoBordereauRater::rateCommissionForPeril(const CargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BORDEREAU.COMMISSIONFORPERIL", 1.00);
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
