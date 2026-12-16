// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitIncidentRater::EmeaTransitIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit incident");
    }
}

double EmeaTransitIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitIncidentRater::baseRate(const EmeaTransitIncidentInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaTransitIncidentRater::validate(const EmeaTransitIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaTransitIncidentRater::rateBrokerageByAge(const EmeaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INCIDENT.BROKERAGEBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitIncidentRater::rateDiscount(const EmeaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INCIDENT.DISCOUNT", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitIncidentRater::rateReserveByClass(const EmeaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INCIDENT.RESERVEBYCLASS", 0.85);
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

double EmeaTransitIncidentRater::rateLoadingForTerm(const EmeaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INCIDENT.LOADINGFORTERM", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitIncidentRater::rateReserve(const EmeaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INCIDENT.RESERVE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitIncidentRater::rateLoadingForPeril(const EmeaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INCIDENT.LOADINGFORPERIL", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitIncidentRater::rateReserveByRoute(const EmeaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INCIDENT.RESERVEBYROUTE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitIncidentRater::rateCommissionByClass(const EmeaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INCIDENT.COMMISSIONBYCLASS", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitIncidentRater::rateExcessByClass(const EmeaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INCIDENT.EXCESSBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitIncidentRater::rateReserveForPeril(const EmeaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INCIDENT.RESERVEFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitIncidentRater::rateDiscountForTerm(const EmeaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INCIDENT.DISCOUNTFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitIncidentRater::rateLoading(const EmeaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INCIDENT.LOADING", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitIncidentRater::rateReserveByAge(const EmeaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INCIDENT.RESERVEBYAGE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitIncidentRater::rateSurchargeByAge(const EmeaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INCIDENT.SURCHARGEBYAGE", 0.85);
    if (in.net_amount > 25000000) {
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
