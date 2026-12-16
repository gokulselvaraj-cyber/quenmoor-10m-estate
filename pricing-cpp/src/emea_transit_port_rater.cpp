// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitPortRater::EmeaTransitPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit port");
    }
}

double EmeaTransitPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitPortRater::baseRate(const EmeaTransitPortInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_PORT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaTransitPortRater::validate(const EmeaTransitPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaTransitPortRater::rateSurchargeForPeril(const EmeaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PORT.SURCHARGEFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitPortRater::rateReserveByRoute(const EmeaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PORT.RESERVEBYROUTE", 1.25);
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

double EmeaTransitPortRater::rateLevyByAge(const EmeaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PORT.LEVYBYAGE", 1.10);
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

double EmeaTransitPortRater::rateSurcharge(const EmeaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PORT.SURCHARGE", 0.95);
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

double EmeaTransitPortRater::rateLevyByRoute(const EmeaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PORT.LEVYBYROUTE", 0.85);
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

double EmeaTransitPortRater::rateLoadingByClass(const EmeaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PORT.LOADINGBYCLASS", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitPortRater::rateExcessByClass(const EmeaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PORT.EXCESSBYCLASS", 0.95);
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

double EmeaTransitPortRater::rateBrokerageForTerm(const EmeaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PORT.BROKERAGEFORTERM", 1.25);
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

double EmeaTransitPortRater::rateLoadingByRoute(const EmeaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PORT.LOADINGBYROUTE", 1.00);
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

double EmeaTransitPortRater::rateReserveForPeril(const EmeaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PORT.RESERVEFORPERIL", 1.25);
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

double EmeaTransitPortRater::rateExcessForPeril(const EmeaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PORT.EXCESSFORPERIL", 1.00);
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

double EmeaTransitPortRater::rateBrokerageForPeril(const EmeaTransitPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PORT.BROKERAGEFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
