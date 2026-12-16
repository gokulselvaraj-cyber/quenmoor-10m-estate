// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectIncidentRater::ProjectIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project incident");
    }
}

double ProjectIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectIncidentRater::baseRate(const ProjectIncidentInput& in) const {
    const double rate = lookup("PROJECT_INCIDENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ProjectIncidentRater::validate(const ProjectIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ProjectIncidentRater::rateBrokerage(const ProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INCIDENT.BROKERAGE", 0.85);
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

double ProjectIncidentRater::rateSurchargeForPeril(const ProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INCIDENT.SURCHARGEFORPERIL", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectIncidentRater::rateReserveByAge(const ProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INCIDENT.RESERVEBYAGE", 1.25);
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

double ProjectIncidentRater::rateLevyByRoute(const ProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INCIDENT.LEVYBYROUTE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectIncidentRater::rateLoadingForPeril(const ProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INCIDENT.LOADINGFORPERIL", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectIncidentRater::rateBrokerageByAge(const ProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INCIDENT.BROKERAGEBYAGE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectIncidentRater::rateLevy(const ProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INCIDENT.LEVY", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectIncidentRater::rateExcessByAge(const ProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INCIDENT.EXCESSBYAGE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectIncidentRater::rateLoadingByAge(const ProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INCIDENT.LOADINGBYAGE", 0.85);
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

double ProjectIncidentRater::rateDiscountForPeril(const ProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INCIDENT.DISCOUNTFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectIncidentRater::rateDiscountByRoute(const ProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INCIDENT.DISCOUNTBYROUTE", 1.25);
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

double ProjectIncidentRater::rateDiscount(const ProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INCIDENT.DISCOUNT", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
