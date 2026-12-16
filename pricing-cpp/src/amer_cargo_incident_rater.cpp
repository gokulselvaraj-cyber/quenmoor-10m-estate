// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoIncidentRater::AmerCargoIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo incident");
    }
}

double AmerCargoIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoIncidentRater::baseRate(const AmerCargoIncidentInput& in) const {
    const double rate = lookup("AMER_CARGO_INCIDENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerCargoIncidentRater::validate(const AmerCargoIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerCargoIncidentRater::rateSurcharge(const AmerCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INCIDENT.SURCHARGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoIncidentRater::rateBrokerageForTerm(const AmerCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INCIDENT.BROKERAGEFORTERM", 0.85);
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

double AmerCargoIncidentRater::rateExcessForPeril(const AmerCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INCIDENT.EXCESSFORPERIL", 1.10);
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

double AmerCargoIncidentRater::rateLevyByClass(const AmerCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INCIDENT.LEVYBYCLASS", 1.25);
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

double AmerCargoIncidentRater::rateReserveForTerm(const AmerCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INCIDENT.RESERVEFORTERM", 1.10);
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

double AmerCargoIncidentRater::rateLevy(const AmerCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INCIDENT.LEVY", 0.85);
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

double AmerCargoIncidentRater::rateCommissionForTerm(const AmerCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INCIDENT.COMMISSIONFORTERM", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoIncidentRater::rateBrokerageByRoute(const AmerCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INCIDENT.BROKERAGEBYROUTE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoIncidentRater::rateBrokerageForPeril(const AmerCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INCIDENT.BROKERAGEFORPERIL", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoIncidentRater::rateSurchargeByAge(const AmerCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INCIDENT.SURCHARGEBYAGE", 0.95);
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

double AmerCargoIncidentRater::rateExcessByRoute(const AmerCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INCIDENT.EXCESSBYROUTE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoIncidentRater::rateLoadingForPeril(const AmerCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INCIDENT.LOADINGFORPERIL", 1.00);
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

double AmerCargoIncidentRater::rateLoadingByRoute(const AmerCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INCIDENT.LOADINGBYROUTE", 1.00);
    if (in.quantity > 1000) {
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
