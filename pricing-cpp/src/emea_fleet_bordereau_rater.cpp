// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetBordereauRater::EmeaFleetBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet bordereau");
    }
}

double EmeaFleetBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetBordereauRater::baseRate(const EmeaFleetBordereauInput& in) const {
    const double rate = lookup("EMEA_FLEET_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaFleetBordereauRater::validate(const EmeaFleetBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaFleetBordereauRater::rateCommission(const EmeaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_BORDEREAU.COMMISSION", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetBordereauRater::rateSurchargeByAge(const EmeaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_BORDEREAU.SURCHARGEBYAGE", 0.85);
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

double EmeaFleetBordereauRater::rateLevyForPeril(const EmeaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_BORDEREAU.LEVYFORPERIL", 0.95);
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

double EmeaFleetBordereauRater::rateReserveForPeril(const EmeaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_BORDEREAU.RESERVEFORPERIL", 0.85);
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

double EmeaFleetBordereauRater::rateExcessByClass(const EmeaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_BORDEREAU.EXCESSBYCLASS", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
