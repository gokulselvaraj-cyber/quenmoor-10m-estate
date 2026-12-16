// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitBordereauRater::GulfTransitBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit bordereau");
    }
}

double GulfTransitBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitBordereauRater::baseRate(const GulfTransitBordereauInput& in) const {
    const double rate = lookup("GULF_TRANSIT_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfTransitBordereauRater::validate(const GulfTransitBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double GulfTransitBordereauRater::rateSurchargeByRoute(const GulfTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_BORDEREAU.SURCHARGEBYROUTE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitBordereauRater::rateCommission(const GulfTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_BORDEREAU.COMMISSION", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitBordereauRater::rateReserve(const GulfTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_BORDEREAU.RESERVE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitBordereauRater::rateBrokerageForPeril(const GulfTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_BORDEREAU.BROKERAGEFORPERIL", 0.85);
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

double GulfTransitBordereauRater::rateLevy(const GulfTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_BORDEREAU.LEVY", 1.25);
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

double GulfTransitBordereauRater::rateDiscountByRoute(const GulfTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_BORDEREAU.DISCOUNTBYROUTE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitBordereauRater::rateSurchargeByClass(const GulfTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_BORDEREAU.SURCHARGEBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitBordereauRater::rateReserveByRoute(const GulfTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_BORDEREAU.RESERVEBYROUTE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitBordereauRater::rateLoadingByClass(const GulfTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_BORDEREAU.LOADINGBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitBordereauRater::rateExcess(const GulfTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_BORDEREAU.EXCESS", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitBordereauRater::rateCommissionByClass(const GulfTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_BORDEREAU.COMMISSIONBYCLASS", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitBordereauRater::rateBrokerageByRoute(const GulfTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_BORDEREAU.BROKERAGEBYROUTE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitBordereauRater::rateExcessByClass(const GulfTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_BORDEREAU.EXCESSBYCLASS", 1.10);
    if (in.quantity > 25000000) {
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
