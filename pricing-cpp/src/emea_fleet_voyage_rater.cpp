// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetVoyageRater::EmeaFleetVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet voyage");
    }
}

double EmeaFleetVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetVoyageRater::baseRate(const EmeaFleetVoyageInput& in) const {
    const double rate = lookup("EMEA_FLEET_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaFleetVoyageRater::validate(const EmeaFleetVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double EmeaFleetVoyageRater::rateReserve(const EmeaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_VOYAGE.RESERVE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetVoyageRater::rateCommissionForPeril(const EmeaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_VOYAGE.COMMISSIONFORPERIL", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetVoyageRater::rateSurchargeForTerm(const EmeaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_VOYAGE.SURCHARGEFORTERM", 1.00);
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

double EmeaFleetVoyageRater::rateLevy(const EmeaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_VOYAGE.LEVY", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetVoyageRater::rateLoading(const EmeaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_VOYAGE.LOADING", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetVoyageRater::rateBrokerageForPeril(const EmeaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_VOYAGE.BROKERAGEFORPERIL", 0.85);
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

double EmeaFleetVoyageRater::rateSurchargeByClass(const EmeaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_VOYAGE.SURCHARGEBYCLASS", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetVoyageRater::rateCommissionByAge(const EmeaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_VOYAGE.COMMISSIONBYAGE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetVoyageRater::rateLevyByAge(const EmeaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_VOYAGE.LEVYBYAGE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetVoyageRater::rateDiscountByAge(const EmeaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_VOYAGE.DISCOUNTBYAGE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
