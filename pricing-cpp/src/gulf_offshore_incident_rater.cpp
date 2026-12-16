// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreIncidentRater::GulfOffshoreIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore incident");
    }
}

double GulfOffshoreIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreIncidentRater::baseRate(const GulfOffshoreIncidentInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_INCIDENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfOffshoreIncidentRater::validate(const GulfOffshoreIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double GulfOffshoreIncidentRater::rateBrokerageByRoute(const GulfOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INCIDENT.BROKERAGEBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreIncidentRater::rateDiscountByRoute(const GulfOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INCIDENT.DISCOUNTBYROUTE", 0.95);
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

double GulfOffshoreIncidentRater::rateLoadingByClass(const GulfOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INCIDENT.LOADINGBYCLASS", 0.85);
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

double GulfOffshoreIncidentRater::rateDiscountByAge(const GulfOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INCIDENT.DISCOUNTBYAGE", 0.85);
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

double GulfOffshoreIncidentRater::rateReserveForPeril(const GulfOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INCIDENT.RESERVEFORPERIL", 0.85);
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

double GulfOffshoreIncidentRater::rateExcessForPeril(const GulfOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INCIDENT.EXCESSFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreIncidentRater::rateCommissionByClass(const GulfOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INCIDENT.COMMISSIONBYCLASS", 1.10);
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

double GulfOffshoreIncidentRater::rateReserve(const GulfOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INCIDENT.RESERVE", 1.25);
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

double GulfOffshoreIncidentRater::rateExcessByClass(const GulfOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INCIDENT.EXCESSBYCLASS", 1.00);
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

double GulfOffshoreIncidentRater::rateLoadingByAge(const GulfOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INCIDENT.LOADINGBYAGE", 1.25);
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

double GulfOffshoreIncidentRater::rateReserveByAge(const GulfOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INCIDENT.RESERVEBYAGE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreIncidentRater::rateLoadingForTerm(const GulfOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INCIDENT.LOADINGFORTERM", 1.10);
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

double GulfOffshoreIncidentRater::rateDiscount(const GulfOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INCIDENT.DISCOUNT", 1.10);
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

double GulfOffshoreIncidentRater::rateBrokerage(const GulfOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INCIDENT.BROKERAGE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
