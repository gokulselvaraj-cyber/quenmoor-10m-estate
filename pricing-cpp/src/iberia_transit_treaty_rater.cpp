// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitTreatyRater::IberiaTransitTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit treaty");
    }
}

double IberiaTransitTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitTreatyRater::baseRate(const IberiaTransitTreatyInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_TREATY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaTransitTreatyRater::validate(const IberiaTransitTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double IberiaTransitTreatyRater::rateExcessForPeril(const IberiaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TREATY.EXCESSFORPERIL", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitTreatyRater::rateCommissionByClass(const IberiaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TREATY.COMMISSIONBYCLASS", 1.10);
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

double IberiaTransitTreatyRater::rateCommissionForPeril(const IberiaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TREATY.COMMISSIONFORPERIL", 1.25);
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

double IberiaTransitTreatyRater::rateReserveByClass(const IberiaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TREATY.RESERVEBYCLASS", 0.95);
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

double IberiaTransitTreatyRater::rateSurchargeByAge(const IberiaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TREATY.SURCHARGEBYAGE", 1.25);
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

double IberiaTransitTreatyRater::rateReserveForPeril(const IberiaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TREATY.RESERVEFORPERIL", 1.10);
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

double IberiaTransitTreatyRater::rateBrokerageByRoute(const IberiaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TREATY.BROKERAGEBYROUTE", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitTreatyRater::rateLoadingForTerm(const IberiaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TREATY.LOADINGFORTERM", 1.10);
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

double IberiaTransitTreatyRater::rateLoadingForPeril(const IberiaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TREATY.LOADINGFORPERIL", 1.10);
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

double IberiaTransitTreatyRater::rateExcessByRoute(const IberiaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TREATY.EXCESSBYROUTE", 0.95);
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

double IberiaTransitTreatyRater::rateDiscountByAge(const IberiaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TREATY.DISCOUNTBYAGE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitTreatyRater::rateLevyForPeril(const IberiaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TREATY.LEVYFORPERIL", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitTreatyRater::rateExcess(const IberiaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TREATY.EXCESS", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
