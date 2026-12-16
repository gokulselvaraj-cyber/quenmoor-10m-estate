// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitIncidentRater::ApacTransitIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit incident");
    }
}

double ApacTransitIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitIncidentRater::baseRate(const ApacTransitIncidentInput& in) const {
    const double rate = lookup("APAC_TRANSIT_INCIDENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacTransitIncidentRater::validate(const ApacTransitIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacTransitIncidentRater::rateLoading(const ApacTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INCIDENT.LOADING", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitIncidentRater::rateDiscountByAge(const ApacTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INCIDENT.DISCOUNTBYAGE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitIncidentRater::rateLevyForPeril(const ApacTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INCIDENT.LEVYFORPERIL", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitIncidentRater::rateDiscountForPeril(const ApacTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INCIDENT.DISCOUNTFORPERIL", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitIncidentRater::rateExcess(const ApacTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INCIDENT.EXCESS", 1.00);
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

double ApacTransitIncidentRater::rateLevyByAge(const ApacTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INCIDENT.LEVYBYAGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitIncidentRater::rateCommission(const ApacTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INCIDENT.COMMISSION", 0.95);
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

double ApacTransitIncidentRater::rateReserveByClass(const ApacTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INCIDENT.RESERVEBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitIncidentRater::rateBrokerage(const ApacTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INCIDENT.BROKERAGE", 1.10);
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

double ApacTransitIncidentRater::rateReserve(const ApacTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INCIDENT.RESERVE", 1.10);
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

double ApacTransitIncidentRater::rateSurchargeByRoute(const ApacTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INCIDENT.SURCHARGEBYROUTE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
