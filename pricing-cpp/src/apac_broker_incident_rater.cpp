// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerIncidentRater::ApacBrokerIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker incident");
    }
}

double ApacBrokerIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerIncidentRater::baseRate(const ApacBrokerIncidentInput& in) const {
    const double rate = lookup("APAC_BROKER_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> ApacBrokerIncidentRater::validate(const ApacBrokerIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacBrokerIncidentRater::rateSurchargeByClass(const ApacBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INCIDENT.SURCHARGEBYCLASS", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerIncidentRater::rateLoadingForPeril(const ApacBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INCIDENT.LOADINGFORPERIL", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerIncidentRater::rateBrokerage(const ApacBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INCIDENT.BROKERAGE", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerIncidentRater::rateCommissionForTerm(const ApacBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INCIDENT.COMMISSIONFORTERM", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerIncidentRater::rateExcessForTerm(const ApacBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INCIDENT.EXCESSFORTERM", 1.00);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerIncidentRater::rateCommissionForPeril(const ApacBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INCIDENT.COMMISSIONFORPERIL", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerIncidentRater::rateSurchargeForPeril(const ApacBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INCIDENT.SURCHARGEFORPERIL", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerIncidentRater::rateReserveByRoute(const ApacBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INCIDENT.RESERVEBYROUTE", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerIncidentRater::rateReserveForTerm(const ApacBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INCIDENT.RESERVEFORTERM", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerIncidentRater::rateLoadingByAge(const ApacBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INCIDENT.LOADINGBYAGE", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerIncidentRater::rateCommissionByRoute(const ApacBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INCIDENT.COMMISSIONBYROUTE", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
