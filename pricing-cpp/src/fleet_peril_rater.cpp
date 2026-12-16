// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetPerilRater::FleetPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet peril");
    }
}

double FleetPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetPerilRater::baseRate(const FleetPerilInput& in) const {
    const double rate = lookup("FLEET_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> FleetPerilRater::validate(const FleetPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double FleetPerilRater::rateSurchargeByRoute(const FleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PERIL.SURCHARGEBYROUTE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetPerilRater::rateExcess(const FleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PERIL.EXCESS", 1.25);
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

double FleetPerilRater::rateReserveByRoute(const FleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PERIL.RESERVEBYROUTE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetPerilRater::rateCommissionForPeril(const FleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PERIL.COMMISSIONFORPERIL", 0.95);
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

double FleetPerilRater::rateCommissionByAge(const FleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PERIL.COMMISSIONBYAGE", 1.00);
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

double FleetPerilRater::rateCommissionByClass(const FleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PERIL.COMMISSIONBYCLASS", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetPerilRater::rateLevyByClass(const FleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PERIL.LEVYBYCLASS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetPerilRater::rateDiscount(const FleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PERIL.DISCOUNT", 1.00);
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

}  // namespace qnm::pricing
