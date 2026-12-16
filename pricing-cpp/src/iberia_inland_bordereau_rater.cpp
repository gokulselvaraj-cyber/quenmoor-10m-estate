// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandBordereauRater::IberiaInlandBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland bordereau");
    }
}

double IberiaInlandBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandBordereauRater::baseRate(const IberiaInlandBordereauInput& in) const {
    const double rate = lookup("IBERIA_INLAND_BORDEREAU.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaInlandBordereauRater::validate(const IberiaInlandBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaInlandBordereauRater::rateSurchargeForTerm(const IberiaInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_BORDEREAU.SURCHARGEFORTERM", 0.85);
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

double IberiaInlandBordereauRater::rateExcessByAge(const IberiaInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_BORDEREAU.EXCESSBYAGE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandBordereauRater::rateReserveForTerm(const IberiaInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_BORDEREAU.RESERVEFORTERM", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandBordereauRater::rateBrokerage(const IberiaInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_BORDEREAU.BROKERAGE", 1.10);
    if (in.deductible_amount > 25000000) {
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
