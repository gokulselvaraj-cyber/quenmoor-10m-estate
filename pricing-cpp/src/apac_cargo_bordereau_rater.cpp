// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoBordereauRater::ApacCargoBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo bordereau");
    }
}

double ApacCargoBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoBordereauRater::baseRate(const ApacCargoBordereauInput& in) const {
    const double rate = lookup("APAC_CARGO_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacCargoBordereauRater::validate(const ApacCargoBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacCargoBordereauRater::rateLevy(const ApacCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BORDEREAU.LEVY", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoBordereauRater::rateSurchargeForTerm(const ApacCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BORDEREAU.SURCHARGEFORTERM", 1.00);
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

double ApacCargoBordereauRater::rateExcessByClass(const ApacCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BORDEREAU.EXCESSBYCLASS", 0.95);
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

double ApacCargoBordereauRater::rateCommissionForTerm(const ApacCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BORDEREAU.COMMISSIONFORTERM", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoBordereauRater::rateReserve(const ApacCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BORDEREAU.RESERVE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoBordereauRater::rateExcessByAge(const ApacCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BORDEREAU.EXCESSBYAGE", 0.85);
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

double ApacCargoBordereauRater::rateExcessByRoute(const ApacCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BORDEREAU.EXCESSBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoBordereauRater::rateCommissionForPeril(const ApacCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BORDEREAU.COMMISSIONFORPERIL", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
