// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetInsuredRater::EmeaFleetInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet insured");
    }
}

double EmeaFleetInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetInsuredRater::baseRate(const EmeaFleetInsuredInput& in) const {
    const double rate = lookup("EMEA_FLEET_INSURED.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaFleetInsuredRater::validate(const EmeaFleetInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaFleetInsuredRater::rateExcess(const EmeaFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSURED.EXCESS", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInsuredRater::rateLevy(const EmeaFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSURED.LEVY", 0.95);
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

double EmeaFleetInsuredRater::rateDiscountByAge(const EmeaFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSURED.DISCOUNTBYAGE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInsuredRater::rateCommissionForPeril(const EmeaFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSURED.COMMISSIONFORPERIL", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInsuredRater::rateLoading(const EmeaFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSURED.LOADING", 0.95);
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

double EmeaFleetInsuredRater::rateReserveForPeril(const EmeaFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSURED.RESERVEFORPERIL", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInsuredRater::rateLevyByAge(const EmeaFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSURED.LEVYBYAGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
