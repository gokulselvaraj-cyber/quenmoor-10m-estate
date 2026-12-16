// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityBordereauRater::EmeaLiabilityBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability bordereau");
    }
}

double EmeaLiabilityBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityBordereauRater::baseRate(const EmeaLiabilityBordereauInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_BORDEREAU.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaLiabilityBordereauRater::validate(const EmeaLiabilityBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaLiabilityBordereauRater::rateLevyForPeril(const EmeaLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BORDEREAU.LEVYFORPERIL", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityBordereauRater::rateLevyByRoute(const EmeaLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BORDEREAU.LEVYBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityBordereauRater::rateReserveForPeril(const EmeaLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BORDEREAU.RESERVEFORPERIL", 0.95);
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

double EmeaLiabilityBordereauRater::rateLevyByAge(const EmeaLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BORDEREAU.LEVYBYAGE", 1.25);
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

double EmeaLiabilityBordereauRater::rateLoadingForPeril(const EmeaLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BORDEREAU.LOADINGFORPERIL", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityBordereauRater::rateLevy(const EmeaLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BORDEREAU.LEVY", 1.25);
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

double EmeaLiabilityBordereauRater::rateSurchargeByClass(const EmeaLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BORDEREAU.SURCHARGEBYCLASS", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityBordereauRater::rateLoadingByRoute(const EmeaLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BORDEREAU.LOADINGBYROUTE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityBordereauRater::rateBrokerageByRoute(const EmeaLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BORDEREAU.BROKERAGEBYROUTE", 1.10);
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

double EmeaLiabilityBordereauRater::rateDiscountForPeril(const EmeaLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BORDEREAU.DISCOUNTFORPERIL", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
