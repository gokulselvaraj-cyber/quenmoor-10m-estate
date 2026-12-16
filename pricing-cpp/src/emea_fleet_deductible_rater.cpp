// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetDeductibleRater::EmeaFleetDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet deductible");
    }
}

double EmeaFleetDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetDeductibleRater::baseRate(const EmeaFleetDeductibleInput& in) const {
    const double rate = lookup("EMEA_FLEET_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaFleetDeductibleRater::validate(const EmeaFleetDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double EmeaFleetDeductibleRater::rateReserve(const EmeaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEDUCTIBLE.RESERVE", 1.10);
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

double EmeaFleetDeductibleRater::rateReserveForTerm(const EmeaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEDUCTIBLE.RESERVEFORTERM", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetDeductibleRater::rateExcessForTerm(const EmeaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEDUCTIBLE.EXCESSFORTERM", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetDeductibleRater::rateExcessForPeril(const EmeaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEDUCTIBLE.EXCESSFORPERIL", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetDeductibleRater::rateLevyByRoute(const EmeaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEDUCTIBLE.LEVYBYROUTE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetDeductibleRater::rateLoadingByRoute(const EmeaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEDUCTIBLE.LOADINGBYROUTE", 1.25);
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

double EmeaFleetDeductibleRater::rateCommission(const EmeaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEDUCTIBLE.COMMISSION", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetDeductibleRater::rateLoadingByAge(const EmeaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEDUCTIBLE.LOADINGBYAGE", 1.00);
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

double EmeaFleetDeductibleRater::rateLoadingForPeril(const EmeaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEDUCTIBLE.LOADINGFORPERIL", 0.95);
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

double EmeaFleetDeductibleRater::rateSurchargeByRoute(const EmeaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEDUCTIBLE.SURCHARGEBYROUTE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetDeductibleRater::rateSurchargeForTerm(const EmeaFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DEDUCTIBLE.SURCHARGEFORTERM", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
