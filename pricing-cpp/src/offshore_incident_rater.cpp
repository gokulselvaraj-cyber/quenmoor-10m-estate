// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreIncidentRater::OffshoreIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore incident");
    }
}

double OffshoreIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreIncidentRater::baseRate(const OffshoreIncidentInput& in) const {
    const double rate = lookup("OFFSHORE_INCIDENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> OffshoreIncidentRater::validate(const OffshoreIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double OffshoreIncidentRater::rateReserveForPeril(const OffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INCIDENT.RESERVEFORPERIL", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreIncidentRater::rateExcessByRoute(const OffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INCIDENT.EXCESSBYROUTE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreIncidentRater::rateLoadingForTerm(const OffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INCIDENT.LOADINGFORTERM", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreIncidentRater::rateCommissionByRoute(const OffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INCIDENT.COMMISSIONBYROUTE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreIncidentRater::rateLevyByClass(const OffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INCIDENT.LEVYBYCLASS", 0.85);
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

double OffshoreIncidentRater::rateLevyByAge(const OffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INCIDENT.LEVYBYAGE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreIncidentRater::rateExcessByAge(const OffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INCIDENT.EXCESSBYAGE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreIncidentRater::rateReserve(const OffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INCIDENT.RESERVE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreIncidentRater::rateDiscountForTerm(const OffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INCIDENT.DISCOUNTFORTERM", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreIncidentRater::rateCommissionByAge(const OffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INCIDENT.COMMISSIONBYAGE", 1.00);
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

double OffshoreIncidentRater::rateLoadingByClass(const OffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INCIDENT.LOADINGBYCLASS", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreIncidentRater::rateLevyByRoute(const OffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INCIDENT.LEVYBYROUTE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreIncidentRater::rateSurchargeByAge(const OffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INCIDENT.SURCHARGEBYAGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
