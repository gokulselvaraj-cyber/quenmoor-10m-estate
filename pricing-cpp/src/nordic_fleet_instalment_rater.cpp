// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetInstalmentRater::NordicFleetInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet instalment");
    }
}

double NordicFleetInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetInstalmentRater::baseRate(const NordicFleetInstalmentInput& in) const {
    const double rate = lookup("NORDIC_FLEET_INSTALMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicFleetInstalmentRater::validate(const NordicFleetInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double NordicFleetInstalmentRater::rateReserveByRoute(const NordicFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSTALMENT.RESERVEBYROUTE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetInstalmentRater::rateExcessByAge(const NordicFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSTALMENT.EXCESSBYAGE", 0.85);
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

double NordicFleetInstalmentRater::rateSurchargeByRoute(const NordicFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSTALMENT.SURCHARGEBYROUTE", 1.10);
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

double NordicFleetInstalmentRater::rateLevy(const NordicFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSTALMENT.LEVY", 0.95);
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

double NordicFleetInstalmentRater::rateCommissionForPeril(const NordicFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSTALMENT.COMMISSIONFORPERIL", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetInstalmentRater::rateCommissionByAge(const NordicFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSTALMENT.COMMISSIONBYAGE", 0.95);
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

double NordicFleetInstalmentRater::rateSurchargeByClass(const NordicFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSTALMENT.SURCHARGEBYCLASS", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
