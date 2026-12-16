// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoIncidentRater::NordicCargoIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo incident");
    }
}

double NordicCargoIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoIncidentRater::baseRate(const NordicCargoIncidentInput& in) const {
    const double rate = lookup("NORDIC_CARGO_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicCargoIncidentRater::validate(const NordicCargoIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double NordicCargoIncidentRater::rateBrokerageForTerm(const NordicCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INCIDENT.BROKERAGEFORTERM", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoIncidentRater::rateDiscount(const NordicCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INCIDENT.DISCOUNT", 1.10);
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

double NordicCargoIncidentRater::rateSurchargeByClass(const NordicCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INCIDENT.SURCHARGEBYCLASS", 1.00);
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

double NordicCargoIncidentRater::rateBrokerageByAge(const NordicCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INCIDENT.BROKERAGEBYAGE", 1.00);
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

double NordicCargoIncidentRater::rateBrokerageByRoute(const NordicCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INCIDENT.BROKERAGEBYROUTE", 0.85);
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

double NordicCargoIncidentRater::rateSurchargeForTerm(const NordicCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INCIDENT.SURCHARGEFORTERM", 0.85);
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

double NordicCargoIncidentRater::rateLevyByRoute(const NordicCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INCIDENT.LEVYBYROUTE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoIncidentRater::rateDiscountByAge(const NordicCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INCIDENT.DISCOUNTBYAGE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoIncidentRater::rateLevyByAge(const NordicCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INCIDENT.LEVYBYAGE", 0.85);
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

double NordicCargoIncidentRater::rateSurcharge(const NordicCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INCIDENT.SURCHARGE", 1.00);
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

double NordicCargoIncidentRater::rateReserveByClass(const NordicCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INCIDENT.RESERVEBYCLASS", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoIncidentRater::rateReserveByRoute(const NordicCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INCIDENT.RESERVEBYROUTE", 1.10);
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

double NordicCargoIncidentRater::rateSurchargeByRoute(const NordicCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INCIDENT.SURCHARGEBYROUTE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoIncidentRater::rateCommissionByAge(const NordicCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INCIDENT.COMMISSIONBYAGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
