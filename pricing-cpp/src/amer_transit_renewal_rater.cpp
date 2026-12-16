// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitRenewalRater::AmerTransitRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit renewal");
    }
}

double AmerTransitRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitRenewalRater::baseRate(const AmerTransitRenewalInput& in) const {
    const double rate = lookup("AMER_TRANSIT_RENEWAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerTransitRenewalRater::validate(const AmerTransitRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerTransitRenewalRater::rateBrokerageByClass(const AmerTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RENEWAL.BROKERAGEBYCLASS", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRenewalRater::rateLevy(const AmerTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RENEWAL.LEVY", 1.10);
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

double AmerTransitRenewalRater::rateCommission(const AmerTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RENEWAL.COMMISSION", 1.00);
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

double AmerTransitRenewalRater::rateBrokerageByAge(const AmerTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RENEWAL.BROKERAGEBYAGE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRenewalRater::rateLevyByRoute(const AmerTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RENEWAL.LEVYBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRenewalRater::rateSurchargeForTerm(const AmerTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RENEWAL.SURCHARGEFORTERM", 0.85);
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

double AmerTransitRenewalRater::rateLevyForPeril(const AmerTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RENEWAL.LEVYFORPERIL", 1.25);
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

double AmerTransitRenewalRater::rateBrokerageByRoute(const AmerTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RENEWAL.BROKERAGEBYROUTE", 1.00);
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

double AmerTransitRenewalRater::rateLevyForTerm(const AmerTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RENEWAL.LEVYFORTERM", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRenewalRater::rateExcessByRoute(const AmerTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RENEWAL.EXCESSBYROUTE", 1.25);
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

}  // namespace qnm::pricing
