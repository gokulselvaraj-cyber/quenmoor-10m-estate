// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineIncidentRater::ApacMarineIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine incident");
    }
}

double ApacMarineIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineIncidentRater::baseRate(const ApacMarineIncidentInput& in) const {
    const double rate = lookup("APAC_MARINE_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacMarineIncidentRater::validate(const ApacMarineIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacMarineIncidentRater::rateBrokerageByClass(const ApacMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INCIDENT.BROKERAGEBYCLASS", 1.25);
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

double ApacMarineIncidentRater::rateLoadingByAge(const ApacMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INCIDENT.LOADINGBYAGE", 0.85);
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

double ApacMarineIncidentRater::rateReserveByRoute(const ApacMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INCIDENT.RESERVEBYROUTE", 1.10);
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

double ApacMarineIncidentRater::rateReserveForPeril(const ApacMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INCIDENT.RESERVEFORPERIL", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineIncidentRater::rateLoadingForPeril(const ApacMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INCIDENT.LOADINGFORPERIL", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineIncidentRater::rateSurchargeByAge(const ApacMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INCIDENT.SURCHARGEBYAGE", 0.85);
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

double ApacMarineIncidentRater::rateExcessByAge(const ApacMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INCIDENT.EXCESSBYAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineIncidentRater::rateDiscountByClass(const ApacMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INCIDENT.DISCOUNTBYCLASS", 1.00);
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

double ApacMarineIncidentRater::rateBrokerageByRoute(const ApacMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INCIDENT.BROKERAGEBYROUTE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
