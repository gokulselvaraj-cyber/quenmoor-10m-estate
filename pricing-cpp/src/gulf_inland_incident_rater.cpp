// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandIncidentRater::GulfInlandIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland incident");
    }
}

double GulfInlandIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandIncidentRater::baseRate(const GulfInlandIncidentInput& in) const {
    const double rate = lookup("GULF_INLAND_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfInlandIncidentRater::validate(const GulfInlandIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double GulfInlandIncidentRater::rateLevy(const GulfInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INCIDENT.LEVY", 0.95);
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

double GulfInlandIncidentRater::rateSurchargeByClass(const GulfInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INCIDENT.SURCHARGEBYCLASS", 1.25);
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

double GulfInlandIncidentRater::rateLoading(const GulfInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INCIDENT.LOADING", 1.10);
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

double GulfInlandIncidentRater::rateDiscountByAge(const GulfInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INCIDENT.DISCOUNTBYAGE", 1.25);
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

double GulfInlandIncidentRater::rateReserveByClass(const GulfInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INCIDENT.RESERVEBYCLASS", 0.95);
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

double GulfInlandIncidentRater::rateExcessForPeril(const GulfInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INCIDENT.EXCESSFORPERIL", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandIncidentRater::rateDiscountForPeril(const GulfInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INCIDENT.DISCOUNTFORPERIL", 0.85);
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

double GulfInlandIncidentRater::rateReserveByRoute(const GulfInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INCIDENT.RESERVEBYROUTE", 1.25);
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

double GulfInlandIncidentRater::rateBrokerageByRoute(const GulfInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INCIDENT.BROKERAGEBYROUTE", 0.95);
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

double GulfInlandIncidentRater::rateLevyForPeril(const GulfInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INCIDENT.LEVYFORPERIL", 0.85);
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

double GulfInlandIncidentRater::rateLevyByClass(const GulfInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INCIDENT.LEVYBYCLASS", 1.10);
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

double GulfInlandIncidentRater::rateLoadingForTerm(const GulfInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INCIDENT.LOADINGFORTERM", 0.85);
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

double GulfInlandIncidentRater::rateDiscountByClass(const GulfInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INCIDENT.DISCOUNTBYCLASS", 1.10);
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

double GulfInlandIncidentRater::rateExcessForTerm(const GulfInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INCIDENT.EXCESSFORTERM", 0.85);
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
