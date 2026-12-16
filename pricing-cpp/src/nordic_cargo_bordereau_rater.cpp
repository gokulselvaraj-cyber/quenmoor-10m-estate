// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoBordereauRater::NordicCargoBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo bordereau");
    }
}

double NordicCargoBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoBordereauRater::baseRate(const NordicCargoBordereauInput& in) const {
    const double rate = lookup("NORDIC_CARGO_BORDEREAU.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicCargoBordereauRater::validate(const NordicCargoBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double NordicCargoBordereauRater::rateLevyByClass(const NordicCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BORDEREAU.LEVYBYCLASS", 0.85);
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

double NordicCargoBordereauRater::rateExcessByClass(const NordicCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BORDEREAU.EXCESSBYCLASS", 0.95);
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

double NordicCargoBordereauRater::rateExcessForPeril(const NordicCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BORDEREAU.EXCESSFORPERIL", 1.10);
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

double NordicCargoBordereauRater::rateLevyByAge(const NordicCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BORDEREAU.LEVYBYAGE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoBordereauRater::rateReserveForTerm(const NordicCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BORDEREAU.RESERVEFORTERM", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoBordereauRater::rateSurchargeForPeril(const NordicCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BORDEREAU.SURCHARGEFORPERIL", 1.10);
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

double NordicCargoBordereauRater::rateCommissionByAge(const NordicCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BORDEREAU.COMMISSIONBYAGE", 1.25);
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

double NordicCargoBordereauRater::rateSurchargeByRoute(const NordicCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BORDEREAU.SURCHARGEBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoBordereauRater::rateDiscountForPeril(const NordicCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BORDEREAU.DISCOUNTFORPERIL", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoBordereauRater::rateDiscountByAge(const NordicCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BORDEREAU.DISCOUNTBYAGE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoBordereauRater::rateBrokerageByClass(const NordicCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_BORDEREAU.BROKERAGEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
