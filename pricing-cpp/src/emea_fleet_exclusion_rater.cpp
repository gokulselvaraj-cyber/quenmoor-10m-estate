// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetExclusionRater::EmeaFleetExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet exclusion");
    }
}

double EmeaFleetExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetExclusionRater::baseRate(const EmeaFleetExclusionInput& in) const {
    const double rate = lookup("EMEA_FLEET_EXCLUSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaFleetExclusionRater::validate(const EmeaFleetExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaFleetExclusionRater::rateCommissionByAge(const EmeaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCLUSION.COMMISSIONBYAGE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetExclusionRater::rateSurcharge(const EmeaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCLUSION.SURCHARGE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetExclusionRater::rateReserveForPeril(const EmeaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCLUSION.RESERVEFORPERIL", 0.85);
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

double EmeaFleetExclusionRater::rateLoadingForPeril(const EmeaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCLUSION.LOADINGFORPERIL", 1.10);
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

double EmeaFleetExclusionRater::rateDiscount(const EmeaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCLUSION.DISCOUNT", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetExclusionRater::rateLevy(const EmeaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCLUSION.LEVY", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetExclusionRater::rateLoadingByClass(const EmeaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCLUSION.LOADINGBYCLASS", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetExclusionRater::rateLevyByRoute(const EmeaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCLUSION.LEVYBYROUTE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetExclusionRater::rateLoadingByAge(const EmeaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCLUSION.LOADINGBYAGE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetExclusionRater::rateReserveForTerm(const EmeaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCLUSION.RESERVEFORTERM", 1.25);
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

double EmeaFleetExclusionRater::rateExcess(const EmeaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCLUSION.EXCESS", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetExclusionRater::rateLevyByAge(const EmeaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCLUSION.LEVYBYAGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetExclusionRater::rateReserve(const EmeaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCLUSION.RESERVE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetExclusionRater::rateBrokerageForPeril(const EmeaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCLUSION.BROKERAGEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
