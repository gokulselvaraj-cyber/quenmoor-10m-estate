// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitIncidentRater::NordicTransitIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit incident");
    }
}

double NordicTransitIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitIncidentRater::baseRate(const NordicTransitIncidentInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicTransitIncidentRater::validate(const NordicTransitIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double NordicTransitIncidentRater::rateDiscountByAge(const NordicTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INCIDENT.DISCOUNTBYAGE", 1.10);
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

double NordicTransitIncidentRater::rateSurchargeByClass(const NordicTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INCIDENT.SURCHARGEBYCLASS", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitIncidentRater::rateDiscountForPeril(const NordicTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INCIDENT.DISCOUNTFORPERIL", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitIncidentRater::rateLevyForTerm(const NordicTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INCIDENT.LEVYFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitIncidentRater::rateBrokerageByRoute(const NordicTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INCIDENT.BROKERAGEBYROUTE", 0.85);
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

double NordicTransitIncidentRater::rateLoadingForPeril(const NordicTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INCIDENT.LOADINGFORPERIL", 1.25);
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

double NordicTransitIncidentRater::rateSurchargeByRoute(const NordicTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INCIDENT.SURCHARGEBYROUTE", 1.00);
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

double NordicTransitIncidentRater::rateCommissionForPeril(const NordicTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INCIDENT.COMMISSIONFORPERIL", 1.10);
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

double NordicTransitIncidentRater::rateReserveForPeril(const NordicTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INCIDENT.RESERVEFORPERIL", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitIncidentRater::rateCommissionByClass(const NordicTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INCIDENT.COMMISSIONBYCLASS", 1.10);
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

double NordicTransitIncidentRater::rateSurchargeForPeril(const NordicTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INCIDENT.SURCHARGEFORPERIL", 1.00);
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

double NordicTransitIncidentRater::rateCommission(const NordicTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INCIDENT.COMMISSION", 1.25);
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

double NordicTransitIncidentRater::rateLoading(const NordicTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INCIDENT.LOADING", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitIncidentRater::rateExcessByRoute(const NordicTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INCIDENT.EXCESSBYROUTE", 0.85);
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
